#ifndef MOD_COA_COMBATLOG_COLLECTOR_H
#define MOD_COA_COMBATLOG_COLLECTOR_H

#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"

#include <functional>
#include <memory>
#include <string>

namespace CoaCombatLog
{
    // TryActivate, Rotate, and StartOpenWorldEncounter call the factory with meta so it can configure the sink.
    // a sink, the collector pushes meta as its first event.
    // Returning nullptr leaves the instance unlogged. No collector lock is held during the call, but it can run
    // under the MapInstanced::Lock and MapMgr locks (map creation): the factory must not block, must not do
    // synchronous I/O and must not call back into MapMgr or MapInstanced.
    using SinkFactory = std::function<std::unique_ptr<ICombatLogSink>(MetaEvent const& meta, Config const& cfg)>;

    // Without a factory no instance is activated, so the core hooks stay disabled on every map.
    void SetSinkFactory(SinkFactory factory);

    void ApplyConfig(Config cfg);

    int32 PendingMapUpdates();

    std::shared_ptr<Config const> CurrentConfig();

    std::string const& BootId();
}

void AddCoaCombatLogScripts();

#endif
