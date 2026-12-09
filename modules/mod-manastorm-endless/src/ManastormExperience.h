#ifndef MANASTORM_EXPERIENCE_H
#define MANASTORM_EXPERIENCE_H

#include "DatabaseEnv.h"
#include "ObjectGuid.h"
#include <mutex>
#include <string>
#include <unordered_set>

class ManastormRun;
class Player;
struct ManastormStageReads;

class ManastormExperience
{
public:
    static ManastormExperience& Instance();
    bool Load();
    bool PrepareCompletion(ManastormRun const& run, ManastormStageReads const& reads,
        CharacterDatabaseTransaction const& transaction, std::string& error) const;
    bool ShouldSettleAfterCompletion(ManastormRun const& run) const;
    void Settle(Player* player);
    void OnMapEntry(Player* player);

private:
    void OnSettleCommitted(ObjectGuid::LowType guid, bool success);

    bool _loaded = false;
    bool _enabled = false;
    uint32 _dungeonId = 258;
    double _multiplier = 1.0;
    std::mutex _claimsMutex;
    std::unordered_set<ObjectGuid::LowType> _failedClaims;
    std::unordered_set<ObjectGuid::LowType> _deferredClaims;
    std::unordered_set<ObjectGuid::LowType> _inFlightClaims;
};

#endif
