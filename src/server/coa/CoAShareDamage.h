#ifndef COA_SHARE_DAMAGE_H
#define COA_SHARE_DAMAGE_H

#include "CoADungeonSpellDamage.h"
#include "EventProcessor.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"
#include <algorithm>
#include <chrono>
#include <cmath>

namespace CoADamage
{
    constexpr float BaselineHealth = 5000.0f;
    constexpr uint32 SpreadTicks = 3;

    inline float BaselineShare(float damage)
    {
        return std::max(5.0f, std::round(damage / BaselineHealth * 20.0f) * 5.0f);
    }

    inline uint32 SpreadDebuff(uint32 spellId)
    {
        switch (spellId)
        {
            case 9985028:
                return 9985450;
            case 9985125:
                return 9985451;
            case 9985010:
                return 9985452;
            case 9985054:
                return 9985453;
            case 9985235:
                return 9985454;
            case 9985317:
                return 9985455;
            case 2102677:
                return 9985456;
            default:
                return 0;
        }
    }

    inline void Land(Unit* source, Unit* target, SpellInfo const* info, SpellNonMeleeDamage& damage)
    {
        Unit::DealDamageMods(target, damage.damage, &damage.absorb);
        source->SendSpellNonMeleeDamageLog(&damage);
        source->DealSpellDamage(&damage, true);
        DamageInfo taken(damage, SPELL_DIRECT_DAMAGE, BASE_ATTACK, SPELL_MISS_NONE);
        Unit::ProcSkillsAndAuras(source, target, PROC_FLAG_NONE, PROC_FLAG_TAKEN_DAMAGE, taken.GetHitMask(),
            damage.damage, BASE_ATTACK, info, nullptr, -1, nullptr, &taken);
    }

    inline void Mitigate(SpellNonMeleeDamage& damage)
    {
        DamageInfo mitigated(damage, SPELL_DIRECT_DAMAGE, BASE_ATTACK, SPELL_MISS_NONE);
        Unit::CalcAbsorbResist(mitigated);
        damage.damage = mitigated.GetDamage();
        damage.absorb = mitigated.GetAbsorb();
        damage.resist = mitigated.GetResist();
    }

    enum class FixedDamage
    {
        TakenBonus,
        NoTakenBonus,
        Raw
    };

    inline void Deal(Unit* source, Unit* target, SpellInfo const* info, uint32 amount, SpellSchoolMask school,
        FixedDamage kind)
    {
        SpellNonMeleeDamage damage(source, target, info, school);
        if (kind == FixedDamage::Raw)
        {
            damage.damage = amount;
            Mitigate(damage);
        }
        else
        {
            if (kind == FixedDamage::TakenBonus)
                amount = target->SpellDamageBonusTaken(source, info, amount, SPELL_DIRECT_DAMAGE);
            source->CalculateSpellDamageTaken(&damage, int32(amount), info);
        }
        Land(source, target, info, damage);
    }

    inline void Fixed(Unit* source, Unit* target, uint32 spellId, uint32 amount,
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE, FixedDamage kind = FixedDamage::TakenBonus)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !source || !target || !target->IsAlive())
            return;
        if (school == SPELL_SCHOOL_MASK_NONE)
            school = info->GetSchoolMask();
        if (!target->IsImmunedToDamageOrSchool(school))
            Deal(source, target, info, amount, school, kind);
    }

    inline void Share(Unit* source, Unit* target, uint32 spellId, float percent,
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE, bool grows = true)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !source || !target || !target->IsAlive())
            return;
        if (school == SPELL_SCHOOL_MASK_NONE)
            school = info->GetSchoolMask();
        if (target->IsImmunedToDamageOrSchool(school))
            return;

        float share = float(target->GetMaxHealth()) * percent / 100.0f;
        if (grows)
            share = DungeonSpellDamage::GrowWithKeystone(source, target, share);
        SpellNonMeleeDamage damage(source, target, info, school);
        damage.damage = target->SpellDamageBonusTaken(source, info, uint32(share), SPELL_DIRECT_DAMAGE);
        Mitigate(damage);
        Land(source, target, info, damage);
    }

    inline void Spread(Unit* source, Unit* target, uint32 spellId, uint32 total,
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE, bool raw = false)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !source || !target || !target->IsAlive())
            return;
        if (school == SPELL_SCHOOL_MASK_NONE)
            school = info->GetSchoolMask();

        if (uint32 const debuff = SpreadDebuff(spellId))
            source->AddAura(debuff, target);
        if (raw)
            total = uint32(DungeonSpellDamage::GrowWithKeystone(source, target,
                float(total) * DungeonSpellDamage::HealthFactor(target, source)));

        ObjectGuid const sourceGuid = source->GetGUID();
        uint32 const instance = target->GetInstanceId();
        for (uint32 tick = 1; tick <= SpreadTicks; ++tick)
        {
            uint32 const amount = total / SpreadTicks + (tick == SpreadTicks ? total % SpreadTicks : 0);
            target->m_Events.AddEventAtOffset([target, sourceGuid, spellId, instance, amount, school, raw]
            {
                SpellInfo const* spell = sSpellMgr->GetSpellInfo(spellId);
                if (!spell || !target->IsAlive() || !target->IsInWorld() || target->GetInstanceId() != instance)
                    return;
                Unit* caster = ObjectAccessor::GetUnit(*target, sourceGuid);
                if (!caster || !caster->IsAlive() || !caster->IsInCombat()
                    || target->IsImmunedToDamageOrSchool(school))
                    return;
                Deal(caster, target, spell, amount, school, raw ? FixedDamage::Raw : FixedDamage::TakenBonus);
            }, std::chrono::seconds(tick));
        }
    }
}

#endif
