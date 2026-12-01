/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "DBCStores.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"

namespace
{
enum PulverizeSpells : uint32
{
    TotemicSmash = 800178,
    Pulverize = 301087,
    SmashArea = 500945,
    EightYardRadius = 14
};

bool IsTotemicSmash(uint32 id)
{
    return id == TotemicSmash || id == 803914 || (id >= 802553 && id <= 802557);
}

class primalist_pulverize_metadata : public GlobalScript
{
public:
    primalist_pulverize_metadata() : GlobalScript("primalist_pulverize_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id == SmashArea && info->SpellFamilyName == 37)
        {
            info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
            info->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
        }
        if (IsTotemicSmash(info->Id) && info->SpellFamilyName == 37 &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
            info->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EightYardRadius);
    }
};

class primalist_pulverize : public AllSpellScript
{
public:
    primalist_pulverize() : AllSpellScript("primalist_pulverize", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool critical) override
    {
        Unit* caster = spell->GetCaster();
        SpellInfo const* info = spell->GetSpellInfo();
        if (!caster->IsPlayer() || caster->getClass() != CLASS_WILDWALKER || !caster->IsAlive() ||
            info->SpellFamilyName != 37 || sSpellMgr->GetFirstSpellInChain(info->Id) != TotemicSmash ||
            miss != SPELL_MISS_NONE || !damage || !critical || !target ||
            target != spell->m_targets.GetUnitTarget() || !caster->HasAura(Pulverize, caster->GetGUID()) ||
            spell->GetScriptValue(Pulverize))
            return;

        spell->SetScriptValue(Pulverize, 1);
        int32 base = spell->CalculateSpellDamage(EFFECT_1, target);
        CustomSpellValues values;
        values.AddSpellMod(SPELLVALUE_BASE_POINT0, base);
        SpellCastTargets targets;
        targets.SetDst(target->GetPosition());
        caster->CastSpell(targets, sSpellMgr->GetSpellInfo(SmashArea), &values, TRIGGERED_FULL_MASK);
    }
};

class spell_ascension_totemic_smash : public SpellScript
{
    PrepareSpellScript(spell_ascension_totemic_smash);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SmashArea});
    }

    void LimitVictims(std::list<WorldObject*>& targets)
    {
        std::size_t const limit = sSpellMgr->AssertSpellInfo(SmashArea)->MaxAffectedTargets;
        if (!limit)
            return;
        Unit* primary = GetExplTargetUnit();
        std::size_t const before = targets.size();
        if (primary)
            targets.remove(primary);
        bool const primaryVictim = targets.size() != before;
        WorldObject const* centre = primary ? static_cast<WorldObject const*>(primary) : GetCaster();
        targets.sort(Acore::ObjectDistanceOrderPred(centre));
        if (targets.size() > limit - primaryVictim)
            targets.resize(limit - primaryVictim);
        if (primaryVictim)
            targets.push_front(primary);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_totemic_smash::LimitVictims,
            EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};
}

void AddSC_AscensionPrimalistPulverize()
{
    new primalist_pulverize_metadata();
    new primalist_pulverize();
    RegisterSpellScript(spell_ascension_totemic_smash);
}
