#ifndef COA_REAL_ID_FRIENDS_H
#define COA_REAL_ID_FRIENDS_H

#include <cstdint>
#include <string>
#include <vector>

class Player;

namespace RealIdFriends
{
    bool Enabled();
    void OnHello(Player* player);
    void OnLogin(Player* player);
    void OnLogout(Player* player);
    void PollPresence();
    void HandleInvite(Player* player, std::string target, std::string note);
    void ResolveInvite(std::uint32_t senderAccount, std::string senderChar, std::string note,
                       std::vector<std::uint32_t> accounts);
    void HandleRespond(Player* player, std::uint32_t inviteId, bool accept);
    void HandleRemove(Player* player, std::uint32_t presenceId);
    void HandleSetNote(Player* player, std::uint32_t presenceId, std::string note);
    void HandleWhisper(Player* player, std::uint32_t presenceId, std::string text);
    void WhisperThrottled(Player* player);
    void PurgeExpiredInvites();
}

#endif
