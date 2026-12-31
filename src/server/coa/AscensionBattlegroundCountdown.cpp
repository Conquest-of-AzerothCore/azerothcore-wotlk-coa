/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCountdown.h"
#include "AllBattlegroundScript.h"
#include "ArenaScript.h"
#include "Battleground.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"

namespace
{
constexpr uint16 SMSG_BATTLEGROUND_COUNTDOWN_UPDATE = 0x0588;
constexpr uint32 BATTLEGROUND_STARTED = 0;

WorldPacket CountdownUpdate(uint32 millisecondsLeft)
{
    WorldPacket packet(SMSG_BATTLEGROUND_COUNTDOWN_UPDATE, sizeof(millisecondsLeft));
    packet << millisecondsLeft;
    return packet;
}

bool CountsDown(Battleground const* bg)
{
    return bg->GetStatus() == STATUS_WAIT_JOIN && bg->GetStartDelayTime() > 0;
}

void SendStarted(Battleground* bg)
{
    WorldPacket const packet = CountdownUpdate(BATTLEGROUND_STARTED);
    bg->SendPacketToAll(&packet);
}

class AscensionBattlegroundCountdown : public AllBattlegroundScript
{
public:
    AscensionBattlegroundCountdown() : AllBattlegroundScript("AscensionBattlegroundCountdown",
        { ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_SETUP, ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_ADD_PLAYER,
          ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_START }) { }

    void OnBattlegroundSetup(Battleground* bg) override
    {
        SendAscensionBattlegroundCountdown(bg);
    }

    void OnBattlegroundAddPlayer(Battleground* bg, Player* player) override
    {
        if (!CountsDown(bg))
            return;

        WorldPacket const packet = CountdownUpdate(bg->GetStartDelayTime());
        player->SendDirectMessage(&packet);
    }

    void OnBattlegroundStart(Battleground* bg) override
    {
        SendStarted(bg);
    }
};

class AscensionArenaCountdown : public ArenaScript
{
public:
    AscensionArenaCountdown() : ArenaScript("AscensionArenaCountdown", { ARENAHOOK_ON_ARENA_START }) { }

    void OnArenaStart(Battleground* bg) override
    {
        SendStarted(bg);
    }
};
}

void SendAscensionBattlegroundCountdown(Battleground* bg)
{
    if (!CountsDown(bg))
        return;

    WorldPacket const packet = CountdownUpdate(bg->GetStartDelayTime());
    bg->SendPacketToAll(&packet);
}

void AddSC_AscensionBattlegroundCountdown()
{
    new AscensionBattlegroundCountdown();
    new AscensionArenaCountdown();
}
