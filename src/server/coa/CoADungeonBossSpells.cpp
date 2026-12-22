/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonTuning.h"
#include "Creature.h"
#include "Map.h"
#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include <cmath>
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "WaypointMgr.h"
#include "Opcodes.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Log.h"
#include "GameTime.h"
#include "SpellAuras.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "DungeonMode.h"
#include "DungeonSpellReach.h"
#include "SpellMgr.h"
#include "Player.h"
#include "AllSpellScript.h"
#include "UnitScript.h"
#include <array>
#include <algorithm>
#include <limits>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_map>

namespace
{
    constexpr uint32 TorrentPath = 4200001;
    constexpr float TorrentDummySpeed = 7.0f;
    constexpr uint32 TorrentLaps = 3;
    constexpr uint32 SpellKrastinovGhoulishPotion = 92624;
    constexpr uint32 SpellNoxxionToxicVolley = 2100914;
    constexpr uint32 NoxxionToxicVolleyStacks = 3;
    constexpr uint32 SpellMassiveFireNovaFirst = 2102516;
    constexpr uint32 SpellMassiveFireNovaLast = 2102519;

    constexpr uint32 SpellTorrent = 2102687;

    G3D::Vector3 TorrentGround(Unit* dummy, WaypointNode const& node)
    {
        float const ground = dummy->GetMapHeight(node.X, node.Y, node.Z + 2.0f);
        return { node.X, node.Y, ground > INVALID_HEIGHT ? ground : node.Z };
    }

    size_t TorrentFacedNode(Unit* boss, std::vector<WaypointNode> const& nodes)
    {
        float const facing = boss->GetVictim() ? boss->GetAngle(boss->GetVictim()) : boss->GetOrientation();
        size_t best = 0;
        float bestOffset = 2.0f * float(M_PI);
        for (size_t i = 0; i < nodes.size(); ++i)
        {
            float offset = Position::NormalizeOrientation(boss->GetAngle(nodes[i].X, nodes[i].Y) - facing);
            offset = std::min(offset, 2.0f * float(M_PI) - offset);
            if (offset < bestOffset)
            {
                bestOffset = offset;
                best = i;
            }
        }
        return best;
    }

    size_t TorrentNearestNode(Unit* dummy, std::vector<WaypointNode> const& nodes)
    {
        size_t best = 0;
        float bestDist = std::numeric_limits<float>::max();
        for (size_t i = 0; i < nodes.size(); ++i)
        {
            float const dist = dummy->GetExactDist2dSq(nodes[i].X, nodes[i].Y);
            if (dist < bestDist)
            {
                bestDist = dist;
                best = i;
            }
        }
        return best;
    }

    class spell_coa_torrent_spin : public AuraScript
    {
        PrepareAuraScript(spell_coa_torrent_spin);

        ReactStates _react = REACT_AGGRESSIVE;

        static void WalkPath(Creature* dummy)
        {
            WaypointPath const* path = sWaypointMgr->GetPath(TorrentPath);
            if (!path || path->Nodes.size() < 2)
                return;
            std::vector<WaypointNode> const& nodes = path->Nodes;
            size_t const first = TorrentNearestNode(dummy, nodes);
            G3D::Vector3 const start = TorrentGround(dummy, nodes[first]);
            if (dummy->GetExactDist(start.x, start.y, start.z) >= 0.5f)
                dummy->NearTeleportTo(start.x, start.y, start.z, dummy->GetOrientation());
            Movement::PointsArray points;
            points.push_back(start);
            for (size_t step = 1; step <= nodes.size() * TorrentLaps; ++step)
            {
                G3D::Vector3 const next = TorrentGround(dummy, nodes[(first + step) % nodes.size()]);
                if ((next - points.back()).length() >= 0.5f)
                    points.push_back(next);
            }
            Movement::MoveSplineInit init(dummy);
            init.MovebyPath(points);
            init.SetVelocity(TorrentDummySpeed);
            init.Launch();
        }

        Creature* Boss() const
        {
            Unit* caster = GetCaster();
            return caster && caster != GetTarget() ? caster->ToCreature() : nullptr;
        }

        void Start(AuraEffect const*, AuraEffectHandleModes)
        {
            Creature* boss = Boss();
            Creature* dummy = GetTarget()->ToCreature();
            if (!boss || !dummy)
                return;
            WalkPath(dummy);
            _react = boss->GetReactState();
            boss->SetReactState(REACT_PASSIVE);
            boss->AttackStop();
            boss->SetUnitFlag(UNIT_FLAG_PACIFIED);
            boss->GetMotionMaster()->Clear();
            boss->StopMoving();
            boss->RemoveUnitMovementFlag(MOVEMENTFLAG_MASK_MOVING);
            boss->SetFacingToObject(dummy);
        }

        void Stop(AuraEffect const*, AuraEffectHandleModes)
        {
            if (Creature* dummy = GetTarget()->ToCreature())
                dummy->StopMoving();
            Creature* boss = Boss();
            if (!boss || !boss->IsAlive())
                return;
            boss->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
            boss->SetReactState(_react);
            boss->GetMotionMaster()->Clear();
            if (Unit* victim = boss->SelectVictim())
                boss->AI()->AttackStart(victim);
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_coa_torrent_spin::Start, EFFECT_1,
                SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(spell_coa_torrent_spin::Stop, EFFECT_1,
                SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        }
    };

    class CoATorrentAim final : public AllSpellScript
    {
    public:
        CoATorrentAim() : AllSpellScript("CoATorrentAim", {ALLSPELLHOOK_ON_PREPARE}) { }

        void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id != SpellTorrent || !caster->IsCreature())
                return;
            Unit* target = spell->m_targets.GetUnitTarget();
            Creature* dummy = target ? target->ToCreature() : nullptr;
            if (!dummy || dummy == caster)
                return;
            WaypointPath const* path = sWaypointMgr->GetPath(TorrentPath);
            if (!path || path->Nodes.size() < 2)
                return;
            G3D::Vector3 const start = TorrentGround(dummy, path->Nodes[TorrentFacedNode(caster, path->Nodes)]);
            dummy->StopMoving();
            dummy->NearTeleportTo(start.x, start.y, start.z, dummy->GetOrientation());
            caster->SetFacingTo(caster->GetAngle(start.x, start.y));
        }
    };

    class spell_coa_torrent_knockback : public SpellScript
    {
        PrepareSpellScript(spell_coa_torrent_knockback);

        static constexpr float SpeedXY = 10.0f;
        static constexpr float SpeedZ = 5.0f;
        static constexpr Milliseconds Shield = 500ms;

        static bool Shielded(ObjectGuid guid)
        {
            static std::mutex lock;
            static std::unordered_map<ObjectGuid, Milliseconds> last;
            Milliseconds const now = GameTime::GetGameTimeMS();
            std::lock_guard<std::mutex> guard(lock);
            auto [it, fresh] = last.try_emplace(guid, now);
            if (!fresh && now - it->second < Shield)
                return true;
            it->second = now;
            return false;
        }

        void Knock(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            Unit* caster = GetCaster();
            Unit* target = GetHitUnit();
            if (!caster || !target || !target->IsPlayer() || target->HasUnitState(UNIT_STATE_ROOT)
                || Shielded(target->GetGUID()))
                return;
            if (target->IsNonMeleeSpellCast(true))
                target->InterruptNonMeleeSpells(true);
            target->KnockbackFrom(caster->GetPositionX(), caster->GetPositionY(), SpeedXY, SpeedZ);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_coa_torrent_knockback::Knock, EFFECT_1, SPELL_EFFECT_KNOCK_BACK);
        }
    };

    class spell_coa_bouncing_saw_blade : public SpellScript
    {
        PrepareSpellScript(spell_coa_bouncing_saw_blade);

        void Limit(std::list<WorldObject*>& targets)
        {
            size_t const count = GetCaster()->GetMap()->GetDifficulty() >= DUNGEON_DIFFICULTY_EPIC ? 3 : 1;
            if (targets.size() > count)
                targets.resize(count);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_coa_bouncing_saw_blade::Limit, EFFECT_ALL,
                TARGET_UNIT_TARGET_ENEMY);
        }
    };

    class spell_coa_massive_fire_nova : public SpellScript
    {
        PrepareSpellScript(spell_coa_massive_fire_nova);

        static constexpr uint32 EarthPillar = 663030;
        static constexpr uint32 NovaLanded = 1;

        void Cover(std::list<WorldObject*>& targets)
        {
            Unit* boss = GetCaster();
            std::list<Creature*> pillars;
            boss->GetCreatureListWithEntryInGrid(pillars, EarthPillar, 80.0f);
            pillars.remove_if([](Creature* pillar) { return !pillar->IsAlive(); });
            if (pillars.empty())
                return;
            targets.remove_if([boss, &pillars](WorldObject* target)
            {
                float const dx = target->GetPositionX() - boss->GetPositionX();
                float const dy = target->GetPositionY() - boss->GetPositionY();
                float const length = std::sqrt(dx * dx + dy * dy);
                if (length < 0.1f)
                    return false;
                for (Creature* pillar : pillars)
                {
                    float const px = pillar->GetPositionX() - boss->GetPositionX();
                    float const py = pillar->GetPositionY() - boss->GetPositionY();
                    float const along = (px * dx + py * dy) / length;
                    if (along <= 0.0f || along >= length)
                        continue;
                    if (std::abs(px * dy - py * dx) / length <= 2.5f)
                        return true;
                }
                return false;
            });
        }

        void Crumble()
        {
            std::list<Creature*> pillars;
            GetCaster()->GetCreatureListWithEntryInGrid(pillars, EarthPillar, 80.0f);
            for (Creature* pillar : pillars)
                if (pillar->IsAlive() && pillar->IsAIEnabled)
                    pillar->AI()->SetData(NovaLanded, NovaLanded);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_coa_massive_fire_nova::Cover, EFFECT_0,
                TARGET_UNIT_SRC_AREA_ENEMY);
            AfterCast += SpellCastFn(spell_coa_massive_fire_nova::Crumble);
        }
    };

    class spell_coa_fixed_facing_channel : public AuraScript
    {
        PrepareAuraScript(spell_coa_fixed_facing_channel);

        ReactStates _react = REACT_AGGRESSIVE;

        void Start(AuraEffect const*, AuraEffectHandleModes)
        {
            Creature* boss = GetTarget()->ToCreature();
            if (!boss)
                return;
            _react = boss->GetReactState();
            boss->SetReactState(REACT_PASSIVE);
            boss->AttackStop();
            boss->SetTarget();
            boss->SetUnitFlag(UNIT_FLAG_PACIFIED);
            boss->GetMotionMaster()->Clear();
            boss->StopMoving();
            boss->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
        }

        void Stop(AuraEffect const*, AuraEffectHandleModes)
        {
            Creature* boss = GetTarget()->ToCreature();
            if (!boss || !boss->IsAlive())
                return;
            boss->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
            boss->SetReactState(_react);
            boss->GetMotionMaster()->Clear();
            if (Unit* victim = boss->SelectVictim())
                boss->AI()->AttackStart(victim);
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_coa_fixed_facing_channel::Start, EFFECT_0,
                SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(spell_coa_fixed_facing_channel::Stop, EFFECT_0,
                SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        }
    };

    class OverrunTrampleEvent : public BasicEvent
    {
    public:
        OverrunTrampleEvent(Creature* owner, std::shared_ptr<GuidSet> hit) : _owner(owner), _hit(std::move(hit)) { }

        static constexpr uint32 SpellOverrunTrample = 2102625;
        static constexpr uint32 SpellDustTrail = 2132349;

        bool Execute(uint64, uint32) override
        {
            if (!_owner->IsAlive())
                return true;
            std::list<Player*> players;
            _owner->CastSpell(_owner, SpellDustTrail, true);
            Acore::AnyPlayerInObjectRangeCheck check(_owner, 4.0f, true, true);
            Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(_owner, players, check);
            Cell::VisitObjects(_owner, searcher, 4.0f);
            Map const* map = _owner->GetMap();
            uint32 const damage = map->GetDifficulty() == DUNGEON_DIFFICULTY_NORMAL ? 400
                : map->GetDifficulty() == DUNGEON_DIFFICULTY_HEROIC ? 1350 : 1750;
            for (Player* player : players)
            {
                if (!player->IsAlive() || player->IsGameMaster() || !_hit->insert(player->GetGUID()).second)
                    continue;
                SpellNonMeleeDamage log(_owner, player, sSpellMgr->GetSpellInfo(SpellOverrunTrample), SPELL_SCHOOL_MASK_NORMAL);
                log.damage = DungeonTuning::HealCheckDamage(_owner, player, log.spellInfo, log.schoolMask, damage);
                Unit::DealDamageMods(player, log.damage, &log.absorb);
                _owner->SendSpellNonMeleeDamageLog(&log);
                _owner->DealSpellDamage(&log, true);
                player->KnockbackFrom(_owner->GetPositionX(), _owner->GetPositionY(), 12.0f, 7.0f);
                LOG_INFO("coa.bossprobe", "spelldmg map={} entry={} name=\"{}\" spell={} value={} target={}", map->GetId(),
                    _owner->GetEntry(), _owner->GetName(), SpellOverrunTrample, log.damage, player->GetName());
            }
            return true;
        }

    private:
        Creature* _owner;
        std::shared_ptr<GuidSet> _hit;
    };

    class spell_coa_skum_overrun : public SpellScript
    {
        PrepareSpellScript(spell_coa_skum_overrun);

        void Run()
        {
            Creature* skum = GetCaster()->ToCreature();
            if (!skum)
                return;
            skum->SetControlled(false, UNIT_STATE_ROOT);
            Position dest = skum->GetPosition();
            skum->MovePositionToFirstCollision(dest, 25.0f, 0.0f);
            skum->GetMotionMaster()->MoveCharge(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), 22.0f);
            auto hit = std::make_shared<GuidSet>();
            for (uint32 i = 0; i < 12; ++i)
                skum->m_Events.AddEventAtOffset(new OverrunTrampleEvent(skum, hit), Milliseconds(100 + i * 150));
            skum->m_Events.AddEventAtOffset([skum]()
            {
                if (!skum->IsAlive())
                    return;
                skum->SetReactState(REACT_AGGRESSIVE);
                if (Unit* victim = skum->SelectVictim())
                    skum->AI()->AttackStart(victim);
            }, 2s);
        }

        void Register() override
        {
            AfterCast += SpellCastFn(spell_coa_skum_overrun::Run);
        }
    };

    class spell_coa_divine_retribution : public AuraScript
    {
        PrepareAuraScript(spell_coa_divine_retribution);

        static constexpr uint32 SpellRelease = 570147;

        void Release(AuraEffect const* aurEff, AuraEffectHandleModes)
        {
            AuraRemoveMode mode = GetTargetApplication()->GetRemoveMode();
            if (mode != AURA_REMOVE_BY_EXPIRE && mode != AURA_REMOVE_BY_ENEMY_SPELL)
                return;
            Unit* caster = GetCaster();
            Unit* target = GetTarget();
            int32 stored = aurEff->GetAmount();
            if (!caster || !target || stored <= 0 || !caster->IsCreature() || caster->IsControlledByPlayer())
                return;
            CustomSpellValues values;
            values.AddSpellMod(SPELLVALUE_BASE_POINT0, stored);
            caster->CastCustomSpell(sSpellMgr->GetSpellInfo(SpellRelease), values, target, TRIGGERED_FULL_MASK);
        }

        void Register() override
        {
            AfterEffectRemove += AuraEffectRemoveFn(spell_coa_divine_retribution::Release, EFFECT_2, SPELL_AURA_DUMMY,
                AURA_EFFECT_HANDLE_REAL);
        }
    };

    class CoADivineRetributionStore final : public UnitScript
    {
    public:
        CoADivineRetributionStore() : UnitScript("CoADivineRetributionStore", true, { UNITHOOK_ON_DAMAGE }) { }

        static constexpr uint32 SpellDivineRetribution = 680624;

        void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
        {
            if (!attacker || !victim || !damage || !attacker->IsCreature() || attacker->IsControlledByPlayer()
                || !victim->HasAura(SpellDivineRetribution))
                return;
            if (Aura* aura = victim->GetAura(SpellDivineRetribution, attacker->GetGUID()))
                if (AuraEffect* store = aura->GetEffect(EFFECT_2))
                    store->ChangeAmount(store->GetAmount() + int32(damage / 4), false);
        }
    };

    class CoARattlegoreBoneCrush final : public UnitScript
    {
    public:
        CoARattlegoreBoneCrush() : UnitScript("CoARattlegoreBoneCrush", true, { UNITHOOK_MODIFY_MELEE_DAMAGE }) { }

        static constexpr uint32 Rattlegore = 11622;
        static constexpr uint32 SpellBoneCrush = 40412;

        void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
        {
            if (!attacker || !target || !damage || attacker->GetEntry() != Rattlegore || !attacker->IsCreature())
                return;
            Map const* map = attacker->GetMap();
            if (!map || !map->IsNonRaidDungeon() || map->GetDifficulty() == DUNGEON_DIFFICULTY_NORMAL)
                return;
            if (Aura* aura = attacker->AddAura(SpellBoneCrush, target))
            {
                aura->SetMaxDuration(5000);
                aura->SetDuration(5000);
            }
        }
    };

    class CoATargorrBerserkerLeapMarker final : public AllSpellScript
    {
    public:
        CoATargorrBerserkerLeapMarker()
            : AllSpellScript("CoATargorrBerserkerLeapMarker", { ALLSPELLHOOK_ON_PREPARE }) { }

        static constexpr uint32 SpellBerserkerLeap = 2102736;
        static constexpr uint32 SpellBerserkerLeapDestArea = 2102735;

        void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* info) override
        {
            if (info->Id != SpellBerserkerLeap || spell->IsTriggered() || spell->getState() != SPELL_STATE_PREPARING
                || !spell->m_targets.HasDst())
                return;
            Position const* landing = spell->m_targets.GetDstPos();
            caster->CastSpell(landing->GetPositionX(), landing->GetPositionY(), landing->GetPositionZ(),
                SpellBerserkerLeapDestArea, true);
        }
    };

    enum MothersMilk
    {
        SPELL_MOTHERS_MILK_DEBUFF = 2102217,
        SPELL_MOTHERS_MILK_BLOODSTREAM = 2102216,
        SPELL_WEBPLOSION = 2102218,
    };

    class spell_coa_mothers_milk_spray : public SpellScript
    {
        PrepareSpellScript(spell_coa_mothers_milk_spray);

        void Apply()
        {
            if (Unit* target = GetHitUnit())
                GetCaster()->CastSpell(target, SPELL_MOTHERS_MILK_DEBUFF, true);
        }

        void Register() override
        {
            AfterHit += SpellHitFn(spell_coa_mothers_milk_spray::Apply);
        }
    };

    class spell_coa_mothers_milk_debuff : public AuraScript
    {
        PrepareAuraScript(spell_coa_mothers_milk_debuff);

        void Webplosion(AuraEffect const* aurEff)
        {
            if (Unit* target = GetTarget())
                target->CastSpell(target, SPELL_WEBPLOSION, true, nullptr, aurEff, GetCasterGUID());
        }

        void Expired(AuraEffect const*, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                GetTarget()->CastSpell(GetTarget(), SPELL_MOTHERS_MILK_BLOODSTREAM, true);
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_coa_mothers_milk_debuff::Webplosion, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            AfterEffectRemove += AuraEffectRemoveFn(spell_coa_mothers_milk_debuff::Expired, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY,
                AURA_EFFECT_HANDLE_REAL);
        }
    };
}

class CoADungeonBossSpellReach final : public GlobalScript
{
public:
    CoADungeonBossSpellReach() : GlobalScript("CoADungeonBossSpellReach", { GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR }) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info)
            return;
        if (!_loaded)
            Load();
        if (info->Id == SpellKrastinovGhoulishPotion)
            info->Effects[EFFECT_1].DieSides = 0;
        if (info->Id == SpellNoxxionToxicVolley)
            info->StackAmount = NoxxionToxicVolleyStacks;
        if (info->Id >= SpellMassiveFireNovaFirst && info->Id <= SpellMassiveFireNovaLast)
            info->PreventionType = SPELL_PREVENTION_TYPE_NONE;
        if (auto const radius = _radius.find(info->Id); radius != _radius.end())
            if (SpellRadiusEntry const* entry = sSpellRadiusStore.LookupEntry(radius->second))
                for (SpellEffectInfo& effect : info->Effects)
                    if (effect.RadiusEntry)
                        effect.RadiusEntry = entry;
        auto const itr = _reach.find(info->Id);
        if (itr == _reach.end())
            return;

        Reach const& reach = itr->second;
        SpellRangeEntry const* range = reach.rangeIndex ? sSpellRangeStore.LookupEntry(reach.rangeIndex) : nullptr;
        if (DungeonMode::CoversAll(reach.modes))
        {
            if (range)
                info->RangeEntry = range;
            if (reach.lineOfSight)
                info->AttributesEx2 &= ~SPELL_ATTR2_IGNORE_LINE_OF_SIGHT;
            return;
        }

        DungeonSpellReach::Limit limit;
        if (range && !info->RangeEntry)
            LOG_ERROR("sql.sql", "coa_dungeon_spell_reach spell {} has no range of its own to keep outside modes {}, "
                "skipping its range", info->Id, reach.modes);
        else if (range && range != info->RangeEntry)
        {
            limit.originalRange = info->RangeEntry;
            limit.modeRange = range;
            limit.rangeModes = reach.modes;
        }
        if (reach.lineOfSight && info->HasAttribute(SPELL_ATTR2_IGNORE_LINE_OF_SIGHT))
            limit.sightModes = reach.modes;
        if (limit.modeRange || limit.sightModes)
            if (SpellRangeEntry const* aiRange = DungeonSpellReach::Set(info->Id, limit))
                info->RangeEntry = aiRange;
    }

private:
    struct Reach
    {
        uint32 rangeIndex = 0;
        bool lineOfSight = false;
        uint8 modes = DungeonMode::All;
    };

    void Load()
    {
        _loaded = true;
        if (PreparedQueryResult result = WorldDatabase.Query(WorldDatabase.GetPreparedStatement(WORLD_SEL_COA_DUNGEON_SPELL_REACH)))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const spellId = fields[0].Get<uint32>();
                uint8 modes = fields[3].Get<uint8>();
                if (!DungeonMode::IsValid(modes))
                {
                    LOG_ERROR("sql.sql", "coa_dungeon_spell_reach spell {} has invalid modes {}, using all modes",
                        spellId, modes);
                    modes = DungeonMode::All;
                }
                _reach[spellId] = { fields[1].Get<uint32>(), fields[2].Get<uint8>() != 0, modes };
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon spell reach corrections", _reach.size());
        if (QueryResult result = WorldDatabase.Query("SELECT spell_id, radius_index FROM coa_dungeon_spell_radius"))
        {
            do
            {
                Field* fields = result->Fetch();
                _radius[fields[0].Get<uint32>()] = fields[1].Get<uint32>();
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon spell radius corrections", _radius.size());
    }

    bool _loaded = false;
    std::unordered_map<uint32, Reach> _reach;
    std::unordered_map<uint32, uint32> _radius;
};

class spell_coa_krastinov_ghoulish_potion : public SpellScript
{
    PrepareSpellScript(spell_coa_krastinov_ghoulish_potion);

    static bool HasOtherFighter(Unit* caster, WorldObject const* chosen)
    {
        for (ThreatReference const* ref : caster->GetThreatMgr().GetUnsortedThreatList())
        {
            Unit const* unit = ref->GetVictim();
            if (!ref->IsOffline() && unit != chosen && unit->IsPlayer() && unit->IsAlive() && !unit->IsCharmed())
                return true;
        }
        return false;
    }

    void FilterCharm(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!caster)
        {
            targets.clear();
            return;
        }
        Unit const* victim = caster->GetVictim();
        targets.remove_if([victim](WorldObject* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player == victim || !player->IsAlive() || player->IsCharmed();
        });
        if (targets.empty())
            return;
        WorldObject* chosen = targets.front();
        if (WorldLocation const* dest = GetExplTargetDest())
            for (WorldObject* target : targets)
                if (target->GetExactDist2d(dest) < chosen->GetExactDist2d(dest))
                    chosen = target;
        targets.clear();
        if (HasOtherFighter(caster, chosen))
            targets.push_back(chosen);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_coa_krastinov_ghoulish_potion::FilterCharm,
            EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class spell_coa_summon_hearty_heart : public SpellScript
{
    PrepareSpellScript(spell_coa_summon_hearty_heart);

    void SnapToGround()
    {
        WorldLocation const* dest = GetExplTargetDest();
        Unit* caster = GetCaster();
        if (!dest || !caster)
            return;

        float const ground = caster->GetMap()->GetHeight(caster->GetPhaseMask(), dest->GetPositionX(),
            dest->GetPositionY(), dest->GetPositionZ() + 2.0f);
        if (ground <= INVALID_HEIGHT)
            return;

        WorldLocation grounded(dest->GetMapId(), dest->GetPositionX(), dest->GetPositionY(), ground,
            dest->GetOrientation());
        SetExplTargetDest(grounded);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_coa_summon_hearty_heart::SnapToGround);
    }
};

class ConeCastPoseRelease : public BasicEvent
{
public:
    explicit ConeCastPoseRelease(Creature* caster) : _caster(caster) { }

    bool Execute(uint64, uint32) override
    {
        _caster->ClearUnitState(UNIT_STATE_ROTATING);
        if (!_caster->IsAlive())
            return true;

        _caster->SetControlled(false, UNIT_STATE_ROOT);
        if (Unit* victim = _caster->GetVictim())
        {
            _caster->SetGuidValue(UNIT_FIELD_TARGET, victim->GetGUID());
            _caster->SetInFront(victim);
        }
        return true;
    }

private:
    Creature* _caster;
};

class spell_coa_cone_locked_at_cast_start : public SpellScript
{
    PrepareSpellScript(spell_coa_cone_locked_at_cast_start);

public:
    explicit spell_coa_cone_locked_at_cast_start(uint32 holdAfterCastMs) : _holdAfterCastMs(holdAfterCastMs) { }

private:
    uint32 _holdAfterCastMs;
    float _facing = 0.0f;
    bool _locked = false;

    SpellCastResult LockFacing()
    {
        if (!_locked)
            if (Unit* caster = GetCaster())
            {
                _facing = caster->GetOrientation();
                _locked = true;
                if (Creature* creature = caster->ToCreature())
                    creature->FocusTarget(GetSpell(), creature);
            }
        return SPELL_CAST_OK;
    }

    void FilterCone(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        if (!_locked || !caster)
            return;

        SpellCone const* cone = sSpellMgr->GetSpellCone(GetSpellInfo()->Id);
        float const coneDegrees = cone ? static_cast<float>(cone->cone_degrees) : 24.0f;
        float const halfAngle = float(M_PI) * coneDegrees / 360.0f;
        float const facing = _facing;
        targets.remove_if([caster, facing, halfAngle](WorldObject* target)
        {
            float offset = Position::NormalizeOrientation(caster->GetAngle(target) - facing);
            if (offset > float(M_PI))
                offset -= 2.0f * float(M_PI);
            return std::fabs(offset) > halfAngle;
        });
    }

    void HoldPose()
    {
        Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (!_holdAfterCastMs || !caster || !caster->IsAlive())
            return;

        caster->SetGuidValue(UNIT_FIELD_TARGET, ObjectGuid::Empty);
        caster->AddUnitState(UNIT_STATE_ROTATING);
        caster->SetControlled(true, UNIT_STATE_ROOT);
        caster->m_Events.AddEventAtOffset(new ConeCastPoseRelease(caster), Milliseconds(_holdAfterCastMs));
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_coa_cone_locked_at_cast_start::LockFacing);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_coa_cone_locked_at_cast_start::FilterCone,
            EFFECT_ALL, TARGET_UNIT_CONE_ENEMY_24);
        AfterCast += SpellCastFn(spell_coa_cone_locked_at_cast_start::HoldPose);
    }
};

class CoAUninterruptibleBossCasts final : public GlobalScript
{
public:
    CoAUninterruptibleBossCasts()
        : GlobalScript("CoAUninterruptibleBossCasts", { GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR }) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->PreventionType != SPELL_PREVENTION_TYPE_SILENCE)
            return;
        if (std::find(Spells.begin(), Spells.end(), info->Id) != Spells.end())
            info->PreventionType = SPELL_PREVENTION_TYPE_NONE;
    }

private:
    static constexpr std::array<uint32, 26> Spells = { 3131, 6422, 15037, 17366, 17616, 20294, 22478, 22662, 29473,
        92573, 256811, 256825, 257029, 257100, 257112, 376819, 377384, 2100205, 2100372, 2102192, 2102214, 2102506,
        2102527, 2102745, 2102771, 2102830 };
};

class CoAInterruptibleBossCasts final : public GlobalScript
{
public:
    CoAInterruptibleBossCasts()
        : GlobalScript("CoAInterruptibleBossCasts", { GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR }) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || std::find(Spells.begin(), Spells.end(), info->Id) == Spells.end())
            return;
        info->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT | SPELL_INTERRUPT_FLAG_PUSH_BACK
            | SPELL_INTERRUPT_FLAG_UNK3 | SPELL_INTERRUPT_FLAG_INTERRUPT;
        info->PreventionType = SPELL_PREVENTION_TYPE_SILENCE;
    }

private:
    static constexpr std::array<uint32, 4> Spells = { 27286, 376526, 380440, 2102832 };
};

void AddSC_CoADungeonBossSpells()
{
    RegisterSpellScriptWithArgs(spell_coa_cone_locked_at_cast_start, "spell_coa_petrifying_gaze", 1200u);
    RegisterSpellScriptWithArgs(spell_coa_cone_locked_at_cast_start, "spell_coa_elydna_wind", 1200u);
    RegisterSpellScriptWithArgs(spell_coa_cone_locked_at_cast_start, "spell_coa_polkelt_corrosive_acid", 2000u);
    RegisterSpellScript(spell_coa_summon_hearty_heart);
    RegisterSpellScript(spell_coa_krastinov_ghoulish_potion);
    RegisterSpellScript(spell_coa_massive_fire_nova);
    RegisterSpellScript(spell_coa_torrent_spin);
    RegisterSpellScript(spell_coa_torrent_knockback);
    new CoATorrentAim();
    RegisterSpellScript(spell_coa_bouncing_saw_blade);
    RegisterSpellScript(spell_coa_skum_overrun);
    RegisterSpellScript(spell_coa_divine_retribution);
    new CoADivineRetributionStore();
    RegisterSpellScript(spell_coa_fixed_facing_channel);
    new CoARattlegoreBoneCrush();
    new CoATargorrBerserkerLeapMarker();
    RegisterSpellScript(spell_coa_mothers_milk_spray);
    RegisterSpellScript(spell_coa_mothers_milk_debuff);
    new CoADungeonBossSpellReach();
    new CoAUninterruptibleBossCasts();
    new CoAInterruptibleBossCasts();
}
