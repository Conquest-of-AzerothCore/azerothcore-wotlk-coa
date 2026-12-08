/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef MOD_ASCENSION_PERSONAL_BANK_H
#define MOD_ASCENSION_PERSONAL_BANK_H

#include "Define.h"
#include "ObjectGuid.h"
#include <vector>

class Player;
class WorldPacket;

namespace AscensionPersonalBank
{
    enum Kind : uint8
    {
        PERSONAL = 0,
        REALM = 1
    };

    void Opened(Player* player, uint8 kind, ObjectGuid vault);

    [[nodiscard]] bool IsOpen(Player* player);

    bool HandlePacket(Player* player, WorldPacket const& packet);

    void Closed(Player* player);

    bool AddTab(Player* player, uint8 kind);

    void SendKindHint(Player* player, uint8 kind);

    void SendGuildKindHint(Player* player);

    using AccessGuard = bool (*)(Player*, uint8 kind);

    void RegisterAccessGuard(AccessGuard guard);

    [[nodiscard]] bool CanAccess(Player* player, uint8 kind);

    struct StoredItem
    {
        uint32 Entry = 0;
        bool SoulBound = false;
    };

    [[nodiscard]] std::vector<StoredItem> StoredItems(Player const* player);

    uint32 RefundStoredMoney();
}

#endif
