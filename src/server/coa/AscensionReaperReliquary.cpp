/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <iterator>

namespace
{
constexpr uint32 SPELL_ATTACK_BOLTS[] = {500618, 500619, 500620};
constexpr uint32 SPELL_VISUAL_BOLTS[] = {500621, 500622, 500623};
constexpr uint32 SPELL_PROJECTILES[] = {500635, 500636, 500637};
constexpr uint8 LAUNCH_ORDER[] = {1, 0, 2};
constexpr uint32 SPELL_REAPED_SOUL = 500363;
constexpr uint32 SPELL_BEYOND_DEATH = 301193;
constexpr uint32 SPELL_SOUL_BOLT = 500627;
constexpr uint32 SPELL_SHATTERED_BLOOD = 525304;
constexpr uint32 FIRST_BOLT_MS = 1500;
constexpr uint32 BOLT_INTERVAL_MS = 1750;

using LaunchSequence = std::array<uint8, std::size(LAUNCH_ORDER)>;

class ReliquaryBolts : public BasicEvent
{
public:
    ReliquaryBolts(Unit* caster, LaunchSequence const& orbs, uint32 count, uint32 position)
        : _caster(caster), _orbs(orbs), _count(count), _position(position) { }

    bool Execute(uint64, uint32) override
    {
        if (!_caster->IsAlive())
            return true;

        uint8 const orb = _orbs[_position];
        _caster->CastSpell(_caster, SPELL_PROJECTILES[orb], true);
        _caster->RemoveAurasDueToSpell(SPELL_VISUAL_BOLTS[orb], _caster->GetGUID());
        _caster->CastSpell(_caster, SPELL_ATTACK_BOLTS[_position], true);

        if (_position + 1 < _count)
            _caster->m_Events.AddEventAtOffset(new ReliquaryBolts(_caster, _orbs, _count, _position + 1),
                Milliseconds(BOLT_INTERVAL_MS));
        return true;
    }

private:
    Unit* _caster;
    LaunchSequence _orbs;
    uint32 _count;
    uint32 _position;
};

class spell_reaper_reliquary_of_the_lost : public SpellScript
{
    PrepareSpellScript(spell_reaper_reliquary_of_the_lost);

    uint8 _souls = 0;

    void RememberSouls()
    {
        Unit* caster = GetCaster();
        Aura const* souls = caster->GetAura(SPELL_REAPED_SOUL, caster->GetGUID());
        _souls = souls ? souls->GetStackAmount() : 0;
    }

    void Launch()
    {
        Unit* caster = GetCaster();
        uint32 const bolts = std::min<uint32>(_souls, std::size(SPELL_ATTACK_BOLTS));
        LaunchSequence orbs{};
        uint32 count = 0;
        for (uint8 orb : LAUNCH_ORDER)
            if (orb < bolts)
                orbs[count++] = orb;
        if (count)
            caster->m_Events.AddEventAtOffset(new ReliquaryBolts(caster, orbs, count, 0),
                Milliseconds(FIRST_BOLT_MS));

        for (uint8 index = 0; index < std::size(SPELL_VISUAL_BOLTS) && index < _souls; ++index)
            caster->CastSpell(caster, SPELL_VISUAL_BOLTS[index], true);
    }

    void ConsumeShatteredBlood()
    {
        Unit* caster = GetCaster();
        caster->RemoveAurasDueToSpell(SPELL_SHATTERED_BLOOD, caster->GetGUID());
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::RememberSouls);
        AfterCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::Launch);
        AfterCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::ConsumeShatteredBlood);
    }
};

class spell_reaper_beyond_death_bolt : public SpellScript
{
    PrepareSpellScript(spell_reaper_beyond_death_bolt);

    void Launch(SpellEffIndex index)
    {
        SpellInfo const* source = GetSpell()->GetTriggeredByAuraSpellInfo();
        if (!source || source->Id != SPELL_BEYOND_DEATH)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        AuraEffect const* talent = caster->GetAuraEffect(SPELL_BEYOND_DEATH, EFFECT_0, caster->GetGUID());
        if (!target || !talent)
            return;

        PreventHitDefaultEffect(index);
        caster->CastSpell(target, SPELL_SOUL_BOLT, true, nullptr, talent);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_reaper_beyond_death_bolt::Launch, EFFECT_0,
            SPELL_EFFECT_TRIGGER_MISSILE);
    }
};
}

void AddSC_AscensionReaperReliquary()
{
    RegisterSpellScript(spell_reaper_reliquary_of_the_lost);
    RegisterSpellScript(spell_reaper_beyond_death_bolt);
}
