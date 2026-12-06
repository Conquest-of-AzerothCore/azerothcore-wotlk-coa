#include "ManastormModuleConfig.h"
#include "ManastormMgr.h"

#include "Creature.h"
#include "DungeonMode.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SmartAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

namespace
{
    constexpr uint32 NPC_ARCHMAGE_ARUGAL = 4275;

    void SetArugalEvadeSuppressed(Unit* caster, Unit* target, bool suppress)
    {
        Creature* boss = caster ? caster->ToCreature() : nullptr;
        if (!boss || boss->GetEntry() != NPC_ARCHMAGE_ARUGAL)
            return;

        Map* map = boss->GetMap();
        if (!map || !map->IsScriptedPrivateInstance() || !ManastormModuleConfig::Enabled())
            return;

        Player* player = target ? target->ToPlayer() : nullptr;
        if (!player)
            return;

        ManastormRun const* run = ManastormMgr::Instance().GetRunFor(player);
        if (!run || run->GetInstanceId() != map->GetInstanceId())
            return;

        if (SmartAI* smartAI = CAST_AI(SmartAI, boss->AI()))
            smartAI->SetSuppressEvade(suppress);
    }

    class spell_manastorm_arugals_curse : public AuraScript
    {
        PrepareAuraScript(spell_manastorm_arugals_curse);

        void Apply(AuraEffect const*, AuraEffectHandleModes)
        {
            SetArugalEvadeSuppressed(GetCaster(), GetTarget(), true);
        }

        void Remove(AuraEffect const*, AuraEffectHandleModes)
        {
            SetArugalEvadeSuppressed(GetCaster(), GetTarget(), false);
        }

        void Register() override
        {
            AfterEffectApply += AuraEffectApplyFn(spell_manastorm_arugals_curse::Apply, EFFECT_0,
                SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(spell_manastorm_arugals_curse::Remove, EFFECT_0,
                SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
        }
    };

    class manastorm_arugal_stays_at_his_desk : public UnitScript
    {
    public:
        manastorm_arugal_stays_at_his_desk()
            : UnitScript("manastorm_arugal_stays_at_his_desk", true, {UNITHOOK_ON_UNIT_ENTER_COMBAT})
        {
        }

        void OnUnitEnterCombat(Unit* unit, Unit* /*victim*/) override
        {
            Creature* boss = unit->ToCreature();
            if (!boss || boss->GetEntry() != NPC_ARCHMAGE_ARUGAL || !ManastormModuleConfig::Enabled())
                return;

            if (DungeonMode::Of(boss->GetMap()) != DungeonMode::Manastorm)
                return;

            if (SmartAI* smartAI = CAST_AI(SmartAI, boss->AI()))
                smartAI->SetCombatMovement(false, true);
        }
    };
}

void AddSC_manastorm_shadowfang_keep_compat()
{
    RegisterSpellScript(spell_manastorm_arugals_curse);
    new manastorm_arugal_stays_at_his_desk();
}
