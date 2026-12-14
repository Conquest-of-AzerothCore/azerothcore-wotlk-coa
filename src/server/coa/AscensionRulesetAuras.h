/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_RULESET_AURAS_H
#define ASCENSION_RULESET_AURAS_H

class AuraApplication;
class Player;
class Unit;

namespace AscensionRulesetAuras
{
using HelpfulRule = bool (*)(AuraApplication const* aurApp, Unit const* caster);

void RegisterHelpfulRule(HelpfulRule rule);
void Reconcile(Player* player);
void Bump();
}

#endif
