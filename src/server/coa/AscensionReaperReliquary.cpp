/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <iterator>

namespace
{
constexpr uint32 SPELL_ATTACK_BOLTS[] = {500618, 500619, 500620};
constexpr uint32 SPELL_VISUAL_BOLTS[] = {500621, 500622, 500623};
constexpr uint32 SPELL_PROJECTILES[] = {500635, 500636, 500637};
constexpr uint32 SPELL_REAPED_SOUL = 500363;
constexpr uint32 SPELL_BEYOND_DEATH = 301193;
constexpr uint32 SPELL_SOUL_BOLT = 500627;
constexpr uint32 SPELL_SHATTERED_BLOOD = 525304;
constexpr uint32 SPELL_RELIQUARY_OF_THE_LOST = 500631;
constexpr uint32 SOUL_BOLT_RUNIC_POWER = 100;
constexpr uint32 FIRST_BOLT_MS = 1500;
constexpr uint32 BOLT_INTERVAL_MS = 1750;

class ReliquaryBolts : public BasicEvent
{
public:
    ReliquaryBolts(Unit* caster, uint32 index, uint32 count) : _caster(caster), _index(index), _count(count) { }

    bool Execute(uint64, uint32) override
    {
        if (!_caster->IsAlive())
            return true;

        if (_caster->CanReceivePowerFromSpell(POWER_RUNIC_POWER))
            _caster->EnergizeBySpell(_caster, SPELL_RELIQUARY_OF_THE_LOST, SOUL_BOLT_RUNIC_POWER, POWER_RUNIC_POWER);
        _caster->CastSpell(_caster, SPELL_PROJECTILES[_index], true);
        _caster->RemoveAurasDueToSpell(SPELL_VISUAL_BOLTS[_index], _caster->GetGUID());
        _caster->CastSpell(_caster, SPELL_ATTACK_BOLTS[_index], true);

        if (++_index < _count)
            _caster->m_Events.AddEventAtOffset(new ReliquaryBolts(_caster, _index, _count),
                Milliseconds(BOLT_INTERVAL_MS));
        return true;
    }

private:
    Unit* _caster;
    uint32 _index;
    uint32 _count;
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
        if (bolts)
            caster->m_Events.AddEventAtOffset(new ReliquaryBolts(caster, 0, bolts), Milliseconds(FIRST_BOLT_MS));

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
