/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionSunCleric.h"
#include "AscensionSunClericData.h"
#include "ObjectAccessor.h"
#include "GameTime.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
namespace
{
using namespace AscensionSunCleric;
void ResetJusticeAfterCast(Player* player)
{
    ObjectGuid const owner = player->GetGUID();
    State(player).scheduler.Schedule(0ms, [owner](TaskContext)
    {
        if (Player* caster = ObjectAccessor::FindPlayer(owner))
            Reduce(caster, 520359, INT32_MAX);
    });
}
bool Vow(uint32 id)
{
    return std::find(std::begin(SunClericVows), std::end(SunClericVows), id) != std::end(SunClericVows);
}
bool ValkyrSwing(SpellInfo const* info)
{
    return info && (info->Id == 506824 || info->Id == 506823);
}
bool AllowOverhealVow(uint32 id)
{
    return id == 803489 || id == 803491 || id == 803719 || id == 807547;
}
class aura_ascension_sun_cleric_event : public AuraScript
{
    PrepareAuraScript(aura_ascension_sun_cleric_event);
    Player* Caster()
    {
        switch (GetId())
        {
            case 680646: case 806123: case 680911: case 301005: case 680888: case 680624: case 505342:
                return Owner(GetCaster());
            default: return Owner(GetTarget());
        }
    }
    bool Check(ProcEventInfo& event)
    {
        Player* player = Caster();
        if (!player || !event.GetActor() || !event.GetActionTarget() || State(player).event)
            return false;
        uint32 id = GetId();
        auto* info = event.GetSpellInfo();
        uint32 damage = event.GetDamageInfo() ? event.GetDamageInfo()->GetDamage() : 0;
        uint32 healing = event.GetHealInfo() ?
            (AllowOverhealVow(id) ? event.GetHealInfo()->GetHeal() : event.GetHealInfo()->GetEffectiveHeal()) : 0;
        bool periodic = event.GetTypeMask() & (PROC_FLAG_DONE_PERIODIC | PROC_FLAG_TAKEN_PERIODIC);
        if (!periodic)
        {
            Spell const* proc = event.GetProcSpell();
            SpellInfo const* trigger = proc ? proc->GetTriggeredByAuraSpellInfo() : nullptr;
            if (trigger && trigger->Id != 805629 && trigger->Id != 807970 && trigger->Id != 807971 &&
                trigger->Id != 807972 && trigger->Id != 807973 && trigger->Id != 807974 && !Named(trigger, 806060) &&
                trigger->Id != 800054)
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                    if ((trigger->Effects[i].ApplyAuraName == SPELL_AURA_PERIODIC_TRIGGER_SPELL ||
                         trigger->Effects[i].ApplyAuraName == SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE) &&
                        trigger->Effects[i].TriggerSpell == proc->GetSpellInfo()->Id)
                    {
                        periodic = true;
                        break;
                    }
        }
        bool critical = event.GetHitMask() & PROC_HIT_CRITICAL;
        bool automatic = event.GetTypeMask() & (PROC_FLAG_DONE_MELEE_AUTO_ATTACK | PROC_FLAG_TAKEN_MELEE_AUTO_ATTACK);
        bool direct = info && !periodic && !automatic;
        bool melee = automatic || (info && info->DmgClass == SPELL_DAMAGE_CLASS_MELEE);
        bool avoided = event.GetHitMask() & (PROC_HIT_MISS | PROC_HIT_DODGE | PROC_HIT_PARRY);
        bool block = event.GetHitMask() & (PROC_HIT_BLOCK | PROC_HIT_FULL_BLOCK);
        bool received = event.GetActionTarget() == GetTarget();
        bool own = event.GetActor() == player;
        bool done = event.GetTypeMask() & DONE_HIT_PROC_FLAG_MASK;
        if (id == 301005)
            return received && damage && !periodic;
        if (id == 680646)
            return received && damage && GetTarget()->HealthBelowPct(35) &&
                uint64(GetTarget()->GetHealth()) + damage >= GetTarget()->CountPctFromMaxHealth(35);
        if (id == 680911)
            return event.GetActor() == GetTarget() && damage && direct &&
                (GetTarget()->GetHealthPct() < 35 || GetAura()->GetScriptValue(id));
        if (id == 806123)
            return event.GetActor() == GetTarget() && damage && direct && !Derived(info) &&
                GetAura()->GetScriptValue(id) <= uint64(GameTime::GetGameTimeMS().count());
        if (id == 680888)
            return received && (event.GetHitMask() & (PROC_HIT_DEFLECT | PROC_HIT_REFLECT));
        if (id == 505342)
            return event.GetActor() == GetTarget() && (automatic || melee) && !periodic;
        if (id == 680624)
            return own && received && damage && !Derived(info);
        if (received)
        {
            if (id == 807547)
                return !periodic && (damage || healing) && !Derived(info);
            if (id == 560095)
                return block;
            if (id == 92137 || id == 680663)
                return avoided && Chance(player, id);
            if (id == 560492)
                return avoided && Chance(player, id, 1000);
            if (id == 300355)
                return melee && critical && damage;
            if (id == 704941)
                return !own && melee && !periodic;
            if (id == 707629)
                return block && Chance(player, id);
        }
        if (!own || (Derived(info) && !(info->Id == 807994 && healing)))
            return false;
        switch (id)
        {
            case 803489: case 803491: case 803719: case 807435:
                return direct && (damage || healing) && !ValkyrSwing(info);
            case 807749: return !ValkyrSwing(info) && ((automatic && damage) || (direct && melee && damage));
            case 300369: case 804629: return damage && info && info->Id == 807058 && Chance(player, id);
            case 301239: case 560861: case 806024: return damage && info && info->Id == 807058;
            case 300943: case 704928: return (damage || healing) && critical && done;
            case 561327: return (damage || healing) && critical && (event.GetTypeMask() & DONE_HIT_PROC_FLAG_MASK);
            case 300336: return healing && done && Any(info, {800357,500143});
            case 572885: return damage && info && info->Id == 804252;
            case 806116: return damage && info && !periodic;
            case 704563: case 707077: return direct && done && event.GetHealInfo() && event.GetHealInfo()->GetHeal();
            case 681252: return damage && direct && info->SchoolMask == SPELL_SCHOOL_MASK_NORMAL;
            case 704934: return damage && melee;
            case 806699: case 802935: return damage && automatic && Chance(player, id);
            case 680641: return damage && critical && (Gavel(info) || Named(info,800654));
            case 807343: case 804632: case 547214: return damage && Named(info,500154);
            case 582832: return damage && melee && critical;
            case 805647: return damage && info && info->Id == 800691 && Chance(player,id);
            case 300349: return healing && critical && Chance(player,id,1000);
            case 806058: return damage && (Named(info,520359) || idIsJustice(info)) && Chance(player,id);
            case 301266: return damage && ((Named(info,500154) && player->HasAura(Sunrise)) ||
                (Named(info,806477) && player->HasAura(Sunset)));
            case 680643:
                return damage && automatic &&
                    !event.GetActionTarget()->HasAura(ValianceMarker, player->GetGUID());
            case 300371: return direct && damage && event.GetActionTarget()->HasAura(806697, player->GetGUID()) && Chance(player,id,1000);
            case 704920: return healing && direct && done && Any(info,{500141,500143});
            case 534267: return healing && done && (Any(info,{500143,800357,500147}) || (info && info->Id == 807994));
            case 704903: return damage && info && info->Id == 806980;
            case 704936: return healing && done && Named(info,500143);
            case 800612: return damage && (automatic || ValkyrSwing(info));
            case 300339: return healing && critical && done;
            default: return false;
        }
    }
    void Proc(ProcEventInfo& event)
    {
        if (GetId() == 680643)
            return;
        PreventDefaultAction();
        Player* player = Caster();
        if (!player)
            return;
        uint32 id = GetId();
        auto* info = event.GetSpellInfo();
        Spell* raw = const_cast<Spell*>(event.GetProcSpell());
        Spell* spell = Origin(player,raw);
        uint32 damage = event.GetDamageInfo() ? event.GetDamageInfo()->GetDamage() : 0;
        uint32 healing = event.GetHealInfo() ?
            (AllowOverhealVow(id) ? event.GetHealInfo()->GetHeal() : event.GetHealInfo()->GetEffectiveHeal()) : 0;
        Unit* target = event.GetActionTarget();
        bool old = State(player).event;
        bool oldDawn = State(player).dawnEvent;
        State(player).event = true;
        bool ownSpell = spell && spell->GetCaster() == player;
        bool takenDawn = id == 807547 && !ownSpell && player->HasAura(Dawn);
        State(player).dawnEvent = (ownSpell && spell->GetScriptValue(DawnCast)) || takenDawn;
        bool fulfillment = (ownSpell && spell->GetScriptValue(Dawn)) || takenDawn;
        if (Vow(id))
        {
            bool automatic = event.GetTypeMask() & PROC_FLAG_DONE_MELEE_AUTO_ATTACK;
            bool compatible = id != 807749 || !automatic;
            bool const sunslamTick = info && info->Id == 805639;
            SunslamWave* sunslamWave = nullptr;
            if (sunslamTick && raw)
                if (uint32 const tickNum = uint32(raw->GetScriptValue(805639)))
                    if (auto it = State(player).sunslamWaves.find({raw->GetScriptValue(805629), tickNum});
                        it != State(player).sunslamWaves.end())
                        sunslamWave = &it->second;
            Spell* tickGuard = raw && (raw->GetSpellInfo()->Id == 805639 || raw->GetSpellInfo()->Id == 807058) ?
                raw : spell;
            if (takenDawn)
                FulfillTaken(player, event.GetActor());
            else if (fulfillment && compatible && (!sunslamWave || !sunslamWave->fulfilled))
            {
                if (sunslamWave)
                    sunslamWave->fulfilled = true;
                Fulfill(player, spell, tickGuard, target);
            }
            if (!State(player).dawnEvent && (!sunslamWave || !sunslamWave->solar))
            {
                int32 gain = (id == 803489) ? 2 : (id == 803719 || (id == 807749 && !automatic)) ? 0 : 1;
                if (gain)
                {
                    if (sunslamWave)
                        sunslamWave->solar = true;
                    Resource(player, SolarPower, gain);
                }
            }
            uint32 amount = damage ? damage : healing;
            if (id == 803489)
            {
                uint32 const copied = CalculatePct(amount, Amount(id, 1) * (fulfillment ? 2 : 1));
                bool const live = copied && target && target->IsAlive();
                Copy(player, target, damage ? 803490 : 803816, copied);
                if (damage && live)
                    StackDuality(player, SPELL_SCHOOL_MASK_HOLY | SPELL_SCHOOL_MASK_FIRE);
            }
            bool const bounced = tickGuard && tickGuard->GetScriptValue(803491);
            if (id == 803491 && !bounced && !sunslamTick)
            {
                if (tickGuard)
                    tickGuard->SetScriptValue(803491, 1);
                auto nearby = damage ? Nearby(target, 10) : Allies(player, target, 10);
                nearby.remove(target);
                if (spell)
                {
                    std::list<TargetInfo> const& struck = *spell->GetUniqueTargetInfo();
                    nearby.sort([&struck](Unit* a, Unit* b)
                    {
                        auto const hit = [&struck](Unit* unit)
                        {
                            return std::any_of(struck.begin(), struck.end(),
                                [unit](TargetInfo const& info) { return info.targetGUID == unit->GetGUID(); });
                        };
                        return !hit(a) && hit(b);
                    });
                }
                nearby.remove_if([player,damage](Unit* unit) { return damage && !player->IsValidAttackTarget(unit); });
                uint32 count = uint32(Amount(803492));
                if (fulfillment)
                    count *= 2;
                for (Unit* unit : nearby)
                {
                    if (!count--)
                        break;
                    amount = CalculatePct(amount, 90);
                    Copy(player, unit, damage ? 803493 : 803816, amount);
                }
            }
            if (id == 803719)
            {
                uint32 mana = CalculatePct(player->GetMaxPower(POWER_MANA) - player->GetPower(POWER_MANA),
                    Amount(504775, 0, player)) +
                    std::max(0, Amount(504877,0,player));
                Mana(player, mana);
            }
            if (id == 807435 && target)
            {
                bool marked = target->HasAura(damage ? 505340 : 505370, player->GetGUID());
                if (damage && player->IsValidAttackTarget(target))
                    Eclipse(player, target, CalculatePct(amount, Amount(id)));
                else if (!damage && player->IsValidAssistTarget(target))
                    EclipseHeal(player, target, CalculatePct(amount, Amount(807437)));
                else
                    marked = false;
                if (fulfillment && marked)
                {
                    int32 pct = Amount(807444,1);
                    if (player->HasAura(704579))
                        pct = CalculatePct(pct, 100 + Amount(704579,1));
                    Copy(player, target, damage ? 807215 : 803816, CalculatePct(amount,pct));
                }
            }
            if (id == 807547)
            {
                auto allies = Allies(player, player, Radius(505197));
                allies.remove(player);
                Unit* ally = nullptr;
                if (!allies.empty())
                {
                    allies.sort([player](Unit* a, Unit* b) { return player->GetDistance(a) < player->GetDistance(b); });
                    ally = allies.front();
                }
                else if (player->IsAlive())
                    ally = player;
                if (ally)
                    Copy(player, ally, 505197,
                        CalculatePct(amount, Amount(807750, 0, player) * (fulfillment ? 2 : 1)));
            }
            State(player).event = old;
            State(player).dawnEvent = oldDawn;
            if (id == 807749 && fulfillment && !automatic && !tickGuard->GetScriptValue(807749) &&
                (!sunslamWave || !sunslamWave->valkyr))
            {
                if (sunslamWave)
                    sunslamWave->valkyr = true;
                tickGuard->SetScriptValue(807749, 1);
                Cast(player, target, 506821);
            }
            return;
        }
        switch (id)
        {
            case 300369: case 301266: Cast(player,target,807175); break;
            case 92137: Cast(player,player,800722); break;
            case 300943: Cast(player,player,1257670); break;
            case 301239:
                Mana(player,CalculatePct(player->GetMaxPower(POWER_MANA)-player->GetPower(POWER_MANA),Amount(302896)),
                    302896);
                Copy(player,player,707522,CalculatePct(player->GetMaxHealth()-player->GetHealth(),Amount(302896)));
                break;
            case 300336: Cast(player,target,300337); break;
            case 572885: Cast(player,target,572886); break;
            case 560861:
                if (player->HasAura(Dawn) || (spell && spell->GetScriptValue(DawnCast)))
                {
                    Reduce(player,806118,std::abs(Amount(560860)));
                    Reduce(player,301266,std::abs(Amount(560860)));
                }
                break;
            case 300355: Cast(player,player,301342); break;
            case 560492: Cast(player,event.GetActor(),560493); break;
            case 806116:
                StackDuality(player, info->SchoolMask);
                break;
            case 704563: Cast(player,target,704564); break;
            case 681252: Reduce(player,800612,std::abs(Amount(681263))); break;
            case 704934: Cast(player,player,800601); break;
            case 806699: Reduce(player,800626,INT32_MAX); break;
            case 680663: Mana(player,CalculatePct(player->GetCreateMana(),Amount(504876))); break;
            case 680641: Cast(player,player,680642); break;
            case 680646:
                if (GetTarget()->IsAlive())
                    GetTarget()->CastSpell(GetTarget(), 681383, true, nullptr, nullptr, player->GetGUID());
                break;
            case 704928:
                Cast(player,player,704926);
                Mana(player,uint32(std::max(0.0f, Amount(704926,1,player) +
                    .15f * player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_HOLY))),704926);
                break;
            case 704941:
                player->RemoveAurasDueToSpell(707843);
                if (event.GetHitMask() & PROC_HIT_PARRY)
                    Cast(player,player,707843);
                break;
            case 807343: Cast(player,player,807523); break;
            case 707629: Extend(player,804751,4000); break;
            case 582832: Cast(player,player,582837); break;
            case 805647: Cast(player,target,Highest(player,800626)); break;
            case 300349: ReduceInvocations(player,std::abs(Amount(804512))); break;
            case 804632:
            {
                uint32 count=sSpellMgr->GetSpellInfo(573449)->MaxAffectedTargets;
                auto enemies=Nearby(target,Radius(573449));
                if (std::find(enemies.begin(),enemies.end(),target)==enemies.end())
                    enemies.push_front(target);
                for (Unit* enemy:enemies)
                    if (player->IsValidAttackTarget(enemy) && count)
                    {
                        --count;
                        Cast(player,enemy,807175);
                    }
                break;
            }
            case 806024: Cast(player,target,806025); break;
            case 806058: ResetJusticeAfterCast(player); break;
            case 804629: Cast(player,player,807299); break;
            case 707077: Cast(player,target,804405); break;
            case 802935: Mana(player,CalculatePct(player->GetMaxPower(POWER_MANA),Amount(504619)),504619); break;
            case 547214: Cast(player,target,547217); break;
            case 561327:
                Reduce(player,804751,std::abs(Amount(680671)));
                Reduce(player,806479,std::abs(Amount(680671)));
                break;
            case 300371:
                for (Unit* enemy:Nearby(target,10))
                    if (enemy!=target && player->IsValidAttackTarget(enemy) && !enemy->HasAura(806697,player->GetGUID()))
                    {
                        Cast(player,enemy,806697);
                        break;
                    }
                break;
            case 704920:
                if (roll_chance_i(Named(info,500141) ? GetSpellInfo()->ProcChance : sSpellMgr->GetSpellInfo(707520)->ProcChance))
                    Cast(player,player,Named(info,500141) ? 301293 : 300354);
                break;
            case 806123:
                GetAura()->SetScriptValue(id,uint64(GameTime::GetGameTimeMS().count())+3000);
                Cast(GetTarget(),GetTarget(),502429);
                break;
            case 534267:
            {
                auto allies=Allies(player,target,Radius(801215));
                allies.remove(target);
                uint32 count=sSpellMgr->GetSpellInfo(801215)->MaxAffectedTargets;
                for (Unit* ally:allies)
                {
                    if (!count--)
                        break;
                    Copy(player,ally,801215,CalculatePct(healing,Amount(id)));
                }
                break;
            }
            case 704903:
            {
                auto enemies=Nearby(target,Radius(707774));
                if (std::find(enemies.begin(),enemies.end(),target)==enemies.end())
                    enemies.push_back(target);
                enemies.remove_if([player](Unit* unit) { return !player->IsValidAttackTarget(unit); });
                uint32 amount=CalculatePct(damage,Amount(id));
                if (enemies.size()==1)
                    AddPct(amount,50);
                for (Unit* enemy:enemies)
                    Copy(player,enemy,707774,amount);
                break;
            }
            case 704936: Copy(player,player,802598,CalculatePct(healing,Amount(id))); break;
            case 800612: Copy(player,target,807853,CalculatePct(damage,Amount(id))); break;
            case 300339: Copy(player,target,301005,CalculatePct(healing,Amount(id))); break;
            case 301005:
            {
                uint32 amount=std::max(0,GetEffect(EFFECT_0)->GetAmount());
                Unit* ally=GetTarget();
                GetAura()->Remove();
                if (amount && ally->IsAlive())
                    ally->CastCustomSpell(301004,SPELLVALUE_BASE_POINT0,int32(amount),ally,true,nullptr,nullptr,
                        player->GetGUID());
                break;
            }
            case 680911:
                GetAura()->SetScriptValue(id,1);
                Copy(player,GetTarget(),681386,CalculatePct(damage,Amount(680911,2)));
                break;
            case 680624:
                if (AuraEffect* effect=GetEffect(EFFECT_0))
                    effect->SetAmount(int32(std::min<uint64>(INT32_MAX,uint64(std::max(0,effect->GetAmount()))+damage)));
                break;
            case 560095:
                if (GetAura()->GetCharges()>1)
                {
                    GetAura()->SetCharges(GetAura()->GetCharges()-1);
                    GetAura()->SetUsingCharges(false);
                }
                else
                    GetAura()->Remove();
                break;
            case 680888: GetAura()->Remove(); break;
            case 505342: GetAura()->Remove(); break;
        }
        State(player).event = old;
        State(player).dawnEvent = oldDawn;
    }
    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_sun_cleric_event::Check);
        OnProc += AuraProcFn(aura_ascension_sun_cleric_event::Proc);
    }
};
}
void AddSC_AscensionSunClericEvents()
{
    RegisterSpellScript(aura_ascension_sun_cleric_event);
}
