#ifndef MOD_COA_COMBATLOG_COLLECTOR_H
#define MOD_COA_COMBATLOG_COLLECTOR_H

#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"

#include <functional>
#include <memory>
#include <string>

namespace CoaCombatLog
{
    // Creates the sink of a newly eligible instance; meta is its first event, already pushed by the collector.
    // Returning nullptr leaves the instance unlogged. No collector lock is held during the call, but it can run
    // under the MapInstanced::Lock and MapMgr locks (map creation): the factory must not block, must not do
    // synchronous I/O and must not call back into MapMgr or MapInstanced.
    using SinkFactory = std::function<std::unique_ptr<ICombatLogSink>(MetaEvent const& meta, Config const& cfg)>;

    // Without a factory no instance is activated, so the core hooks stay disabled on every map.
    void SetSinkFactory(SinkFactory factory);

    std::shared_ptr<Config const> CurrentConfig();

    std::string const& BootId();
}

void AddCoaCombatLogScripts();

#endif
