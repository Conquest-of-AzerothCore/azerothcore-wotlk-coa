/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "ClientDBC.h"
#include "DBCStores.h"
#include "Log.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include <unordered_map>

namespace
{
enum SpellCustomAttrColumn : uint32
{
    COLUMN_SPELL = 1,
    COLUMN_UNCAPPED_GLOBAL_COOLDOWN = 5,
    COLUMN_HASTED_GLOBAL_COOLDOWN = 6,
    COLUMN_COUNT = 11
};

constexpr uint32 UNCAPPED_GLOBAL_COOLDOWN = 0x800000;
constexpr uint32 HASTED_GLOBAL_COOLDOWN = 0x10;

struct GlobalCooldownFlags
{
    bool Hasted;
    bool Uncapped;
};

std::unordered_map<uint32, GlobalCooldownFlags> const& ClientGlobalCooldownFlags()
{
    static std::unordered_map<uint32, GlobalCooldownFlags> const flags = []
    {
        std::unordered_map<uint32, GlobalCooldownFlags> result;
        ClientDBC table;
        if (!table.Load(GetClientDBCPath("SpellCustomAttr.dbc"), COLUMN_COUNT))
        {
            LOG_ERROR("coa", "SpellCustomAttr.dbc is missing or invalid: only stock caster spells get a hasted "
                "global cooldown");
            return result;
        }

        for (uint32 row = 0; row < table.GetRecordCount(); ++row)
        {
            ClientDBC::Record const record = table.GetRecord(row);
            GlobalCooldownFlags const found = {
                (record.GetUInt32(COLUMN_HASTED_GLOBAL_COOLDOWN) & HASTED_GLOBAL_COOLDOWN) != 0,
                (record.GetUInt32(COLUMN_UNCAPPED_GLOBAL_COOLDOWN) & UNCAPPED_GLOBAL_COOLDOWN) != 0
            };
            if (found.Hasted || found.Uncapped)
                result[record.GetUInt32(COLUMN_SPELL)] = found;
        }

        LOG_INFO("coa", "Loaded {} client global cooldown haste records", result.size());
        return result;
    }();
    return flags;
}

class spell_haste_flags : public GlobalScript
{
public:
    spell_haste_flags() : GlobalScript("spell_haste_flags", {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        auto const found = ClientGlobalCooldownFlags().find(info->Id);
        if (found == ClientGlobalCooldownFlags().end())
            return;

        info->AscensionHastedGlobalCooldown = found->second.Hasted;
        info->AscensionUncappedGlobalCooldown = found->second.Uncapped;
    }
};
}

void AddSC_AscensionSpellHasteFlags()
{
    new spell_haste_flags();
}
