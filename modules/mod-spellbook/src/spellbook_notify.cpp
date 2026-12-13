/*
 * Why a purchase can be quiet, and what this does about it.
 *
 * The client announces a learned spell from its own handler for SMSG_LEARNED_SPELL, and that
 * handler asks one question first: does the row its SpellCustomAttr table holds for this spell
 * carry bit 0x400 of the third attribute dword? If it does, the client fires
 * NOTABLE_SPELL_LEARNED, which is the event ToasTNotificationSystem draws the "New Spell
 * Learned" toast and plays the sound from. If it does not, the client checks whether the spell
 * is marked hidden and otherwise fires nothing at all - which is how a purchase from a book can
 * produce the trainer's chat line and no announcement.
 *
 * That table is patchable over the wire: the client's Extensions.dll registers a handler for its
 * "SMSG_PATCH_SPELL_CUSTOM_ATTR" opcode that reads one row of 0x2C bytes - the row id, the spell
 * id, then nine attribute dwords, exactly as the table holds them - and either updates the row
 * with that id or adds a new one, then rebuilds the spell id index the announce check reads.
 * The row's other fields are copied from the table itself (see SpellbookNotifyData.h), so the
 * only thing this ever changes about a spell is that one bit.
 *
 * The table has no row at all for some of the spells the books sell; those get a row of their
 * own on an id past the table's last, followed by one unchanged copy of the table's first row,
 * because the client only rebuilds that index when a push updates a row it already holds. A
 * temporary learn of a spell neither table covers borrows one spare id past the book's rows the
 * same way.
 */

#include "Configuration/Config.h"
#include "Log.h"
#include "Player.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "SpellbookNotifyData.h"
#include "spellbook_api.h"
#include "spellbook_notify.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
    /// The wire number lives with the module's public surface (spellbook_api.h); this file is
    /// the one that sends it, and the test driver is the one that watches for it.
    using Spellbook::SMSG_PATCH_SPELL_CUSTOM_ATTR;

    constexpr char const *ENABLE_KEY = "Spellbook.Notify.Enable";

    bool g_enabled = true;

    /// The bit of the third attribute dword the client's learn handler tests before it announces.
    constexpr uint32 NOTABLE_BIT = 0x400;

    /// The bit of the fourth attribute dword that makes Extensions.dll mute the learn handler's chat lines.
    constexpr uint32 QUIET_LEARN_BIT = 0x40000;

    /// The bit of the fourth attribute dword that makes Extensions.dll skip the client's automatic placement of a
    /// newly learned spell on an empty action button (the client places one only up to level 10).
    constexpr uint32 NO_AUTOPLACE_BIT = 0x1000000;
    constexpr uint8 CLIENT_AUTOPLACE_MAX_LEVEL = 10;

    /// A row as the client's reader consumes it: eleven dwords, no length prefix, no count.
    constexpr std::size_t ROW_FIELDS = 11;
    constexpr std::size_t ROW_BYTES = ROW_FIELDS * sizeof(uint32);

    void SendRow(Player *player, SpellbookNotifyData::Row const &row)
    {
        uint32 const fields[ROW_FIELDS] = {row.RowId, row.SpellId, row.Field2, row.Field3,
                                           row.Field4, row.Field5, row.Field6, row.Field7,
                                           row.Field8, row.Field9, row.Field10};
        WorldPacket packet(SMSG_PATCH_SPELL_CUSTOM_ATTR, ROW_BYTES);
        packet.append(reinterpret_cast<uint8 const *>(fields), ROW_BYTES);
        player->SendDirectMessage(&packet);
    }

    /// A row whose id is one of ours rather than the table's: the client adds it instead of
    /// updating an existing one, and the index rebuild has to be asked for separately.
    bool AddsRow(SpellbookNotifyData::Row const &row)
    {
        return row.RowId >= SpellbookNotifyData::FIRST_FRESH_ROW_ID;
    }

    SpellbookNotifyData::Row const *FindRow(uint32 spellId)
    {
        auto const &rows = SpellbookNotifyData::Rows;
        auto const found = std::lower_bound(rows.begin(), rows.end(), spellId,
            [](SpellbookNotifyData::Row const &row, uint32 id) { return row.SpellId < id; });

        if (found == rows.end() || found->SpellId != spellId)
            return nullptr;

        return &*found;
    }

    /// The highest id the book's own rows take; the spare id below sits just past it.
    constexpr uint32 HighestBookRowId()
    {
        uint32 highest = 0;
        for (SpellbookNotifyData::Row const &row : SpellbookNotifyData::Rows)
            highest = std::max(highest, row.RowId);
        return highest;
    }

    /// The one id a spell no table covers is pushed on: just past the book's own rows, so the client's dense
    /// [min, max] row index grows by one slot once and every later push overwrites that slot in place. One shared
    /// id keeps the server stateless (Quiet, the learn packet and Unquiet go out back to back per player), and a
    /// row whose spell dword has moved on is simply no row for the earlier spell.
    constexpr uint32 SPARE_ROW_ID = HighestBookRowId() + 1;
    static_assert(SPARE_ROW_ID == SpellbookNotifyData::FIRST_FRESH_ROW_ID + SpellbookNotifyData::FRESH_ROWS,
                  "the spare row id must be one the client adds rather than updates");

    struct ClientTable
    {
        /// True only for the table the book data was generated from (SpellbookNotifyData.h): the one case in
        /// which a spare row is known not to shadow a row the client's own table holds.
        bool Complete = false;
        std::unordered_map<uint32, SpellbookNotifyData::Row> Rows;
    };

    /// Every row of the client's SpellCustomAttr table, read once from the server's copy of it, which is the
    /// same file; the book's own table only covers the spells a book sells.
    ClientTable LoadTableRows()
    {
        ClientTable table;
        std::string const path = sWorld->GetDataPath() + "dbc/SpellCustomAttr.dbc";
        std::ifstream file(path, std::ios::binary);
        std::vector<char> const data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        uint32 header[5] = {};
        if (data.size() >= sizeof(header))
            std::copy_n(data.begin(), sizeof(header), reinterpret_cast<char *>(header));
        uint32 const count = header[1];
        bool const valid = data.size() >= sizeof(header) && header[0] == 0x43424457 && header[2] == ROW_FIELDS &&
                           header[3] == ROW_BYTES && data.size() >= sizeof(header) + std::size_t(count) * ROW_BYTES;
        if (!valid)
        {
            LOG_WARN("module.spellbook", "{} is missing or not the client's SpellCustomAttr table; temporary spells "
                     "outside the books are learned with their chat line", path);
            return table;
        }
        for (uint32 index = 0; index < count; ++index)
        {
            uint32 fields[ROW_FIELDS];
            std::copy_n(data.begin() + sizeof(header) + std::size_t(index) * ROW_BYTES, ROW_BYTES,
                        reinterpret_cast<char *>(fields));
            table.Rows.emplace(fields[1], SpellbookNotifyData::Row{fields[1], fields[0], fields[2], fields[3],
                                                                   fields[4], fields[5], fields[6], fields[7],
                                                                   fields[8], fields[9], fields[10]});
        }
        table.Complete = count == SpellbookNotifyData::FIRST_FRESH_ROW_ID - 1;
        if (!table.Complete)
            LOG_WARN("module.spellbook", "{} has {} rows but the book data was built from {}; temporary spells "
                     "outside both tables are learned with their chat line", path, count,
                     SpellbookNotifyData::FIRST_FRESH_ROW_ID - 1);
        return table;
    }

    ClientTable const &Table()
    {
        static ClientTable const table = LoadTableRows();
        return table;
    }

    SpellbookNotifyData::Row const *FindTableRow(uint32 spellId)
    {
        auto const &rows = Table().Rows;
        auto const found = rows.find(spellId);
        return found == rows.end() ? nullptr : &found->second;
    }

    /// The row Mute clears the notable bit on and Unmute puts back: the book's own, else the client table's, but only
    /// when the server's copy is that very table, because the client applies a row by its id.
    SpellbookNotifyData::Row const *MutableRow(uint32 spellId)
    {
        if (SpellbookNotifyData::Row const *row = FindRow(spellId))
            return row;
        return Table().Complete ? FindTableRow(spellId) : nullptr;
    }

    /// Every spell in a session starts with the client's DBC SpellCustomAttr table (or Book rows pushed in the
    /// current client process), so tracking inserted fresh rows, active mutes, and pushed notable spells lets
    /// swaps stay silent without rebuilding the client's 58,652-row hash map on every combat proc.
    struct SessionState
    {
        std::unordered_set<uint32> FreshRows;
        std::unordered_set<uint32> MutedSpells;
        std::unordered_map<uint32, SpellbookNotifyData::Row> QuietedRestore;
    };

    std::mutex g_stateMutex;
    std::unordered_map<ObjectGuid, SessionState> g_sessions;
    std::unordered_map<uint32, std::unordered_set<uint32>> g_accountPushedNotable;

    bool AccountHasPushedLocked(uint32 accountId, uint32 spellId)
    {
        auto const found = g_accountPushedNotable.find(accountId);
        return found != g_accountPushedNotable.end() && found->second.contains(spellId);
    }

    bool IsNativeNotable(uint32 spellId)
    {
        if (SpellbookNotifyData::Row const *row = FindTableRow(spellId))
            return (row->Field4 & NOTABLE_BIT) != 0;
        return !Table().Complete && FindRow(spellId) != nullptr;
    }

    std::optional<SpellbookNotifyData::Row> QuietableRow(uint32 spellId)
    {
        if (SpellbookNotifyData::Row const *row = FindTableRow(spellId))
            return *row;
        if (SpellbookNotifyData::Row const *row = FindRow(spellId))
            return *row;
        if (!Table().Complete)
            return std::nullopt;
        return SpellbookNotifyData::Row{spellId, SPARE_ROW_ID, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    }
}

namespace SpellbookNotify
{
    bool Enabled()
    {
        return g_enabled;
    }

    void LoadConfig()
    {
        g_enabled = sConfigMgr->GetOption<bool>(ENABLE_KEY, true);
        Table();
    }

    void Push(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled())
            return;

        SpellbookNotifyData::Row const *row = FindRow(spellId);
        if (!row)
            return;

        uint32 const accountId = player->GetSession()->GetAccountId();
        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            SessionState &state = g_sessions[player->GetGUID()];
            state.MutedSpells.erase(spellId);
            state.QuietedRestore.erase(spellId);
            g_accountPushedNotable[accountId].insert(spellId);
            needsRefresh = AddsRow(*row) && state.FreshRows.insert(row->RowId).second;
        }

        SendRow(player, *row);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);

        LOG_DEBUG("module.spellbook", "Pushed the SpellCustomAttr row for {} (row {}, {}) to {}",
                  spellId, row->RowId, needsRefresh ? "added" : "updated", player->GetName());
    }

    void Push(Player *player, std::vector<uint32> const &spellIds)
    {
        if (!player || !player->GetSession() || !Enabled())
            return;

        std::vector<SpellbookNotifyData::Row const *> rows;
        rows.reserve(spellIds.size());
        for (uint32 spellId : spellIds)
            if (SpellbookNotifyData::Row const *row = FindRow(spellId))
                rows.push_back(row);

        if (rows.empty())
            return;

        uint32 const accountId = player->GetSession()->GetAccountId();
        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            SessionState &state = g_sessions[player->GetGUID()];
            std::unordered_set<uint32> &pushed = g_accountPushedNotable[accountId];
            for (SpellbookNotifyData::Row const *row : rows)
            {
                state.MutedSpells.erase(row->SpellId);
                state.QuietedRestore.erase(row->SpellId);
                pushed.insert(row->SpellId);
                if (AddsRow(*row) && state.FreshRows.insert(row->RowId).second)
                    needsRefresh = true;
            }
        }

        for (SpellbookNotifyData::Row const *row : rows)
            SendRow(player, *row);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }

    void Mute(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled())
            return;

        SpellbookNotifyData::Row const *row = MutableRow(spellId);
        if (!row || !(row->Field4 & NOTABLE_BIT))
            return;

        uint32 const accountId = player->GetSession()->GetAccountId();
        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto const existing = g_sessions.find(player->GetGUID());
            if (existing != g_sessions.end() && existing->second.MutedSpells.contains(spellId))
                return;

            if (!AccountHasPushedLocked(accountId, spellId) && !IsNativeNotable(spellId))
                return;

            SessionState &state = existing != g_sessions.end() ? existing->second : g_sessions[player->GetGUID()];
            state.MutedSpells.insert(spellId);
            needsRefresh = AddsRow(*row) && state.FreshRows.insert(row->RowId).second;
        }

        SpellbookNotifyData::Row muted = *row;
        muted.Field4 &= ~NOTABLE_BIT;
        SendRow(player, muted);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }

    void Unmute(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled())
            return;

        SpellbookNotifyData::Row const *row = MutableRow(spellId);
        if (!row || !(row->Field4 & NOTABLE_BIT))
            return;

        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            SessionState &state = g_sessions[player->GetGUID()];
            state.MutedSpells.erase(spellId);
            needsRefresh = AddsRow(*row) && state.FreshRows.insert(row->RowId).second;
        }

        SendRow(player, *row);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }

    void OnForgotSpell(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled())
            return;

        SpellbookNotifyData::Row const *row = MutableRow(spellId);
        if (!row || !(row->Field4 & NOTABLE_BIT))
            return;

        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto it = g_sessions.find(player->GetGUID());
            if (it == g_sessions.end() || !it->second.MutedSpells.erase(spellId))
                return;

            needsRefresh = AddsRow(*row) && it->second.FreshRows.insert(row->RowId).second;
        }

        SendRow(player, *row);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }

    void OnLogout(Player *player)
    {
        if (!player)
            return;

        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_sessions.erase(player->GetGUID());
    }

    void Quiet(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled() || !IsAscensionClass(player->getClass()))
            return;

        std::optional<SpellbookNotifyData::Row> const base = QuietableRow(spellId);
        if (!base)
            return;

        uint32 const requiredField5 = player->GetLevel() > CLIENT_AUTOPLACE_MAX_LEVEL
            ? QUIET_LEARN_BIT
            : (QUIET_LEARN_BIT | NO_AUTOPLACE_BIT);
        uint32 const accountId = player->GetSession()->GetAccountId();

        SpellbookNotifyData::Row quiet{};
        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            SessionState &state = g_sessions[player->GetGUID()];
            SpellbookNotifyData::Row restore = *base;
            bool const clientNotable = !state.MutedSpells.contains(spellId) &&
                (IsNativeNotable(spellId) || (AccountHasPushedLocked(accountId, spellId) && FindRow(spellId)));
            if (clientNotable)
                restore.Field4 |= NOTABLE_BIT;
            else
                restore.Field4 &= ~NOTABLE_BIT;

            if ((restore.Field5 & requiredField5) == requiredField5 && !(restore.Field4 & NOTABLE_BIT))
                return;

            quiet = restore;
            quiet.Field5 |= requiredField5;
            quiet.Field4 &= ~NOTABLE_BIT;
            state.QuietedRestore.try_emplace(spellId, restore);
            needsRefresh = AddsRow(quiet) && state.FreshRows.insert(quiet.RowId).second;
        }

        SendRow(player, quiet);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }

    void Unquiet(Player *player, uint32 spellId)
    {
        if (!player || !player->GetSession() || !Enabled() || !IsAscensionClass(player->getClass()))
            return;

        SpellbookNotifyData::Row restore{};
        bool needsRefresh = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto sessionIt = g_sessions.find(player->GetGUID());
            if (sessionIt == g_sessions.end())
                return;

            auto restoreIt = sessionIt->second.QuietedRestore.find(spellId);
            if (restoreIt == sessionIt->second.QuietedRestore.end())
                return;

            restore = restoreIt->second;
            sessionIt->second.QuietedRestore.erase(restoreIt);
            needsRefresh = AddsRow(restore) && sessionIt->second.FreshRows.insert(restore.RowId).second;
        }

        SendRow(player, restore);

        if (needsRefresh)
            SendRow(player, SpellbookNotifyData::RefreshRow);
    }
}
