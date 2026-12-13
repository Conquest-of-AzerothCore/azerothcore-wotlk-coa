// The announcement half of the book.
//
// A purchase learns the spell server side either way; whether the client *shows* anything is
// its own decision, and it decides from the row its SpellCustomAttr table holds for the spell.
// This pushes that row with the bit its learn handler tests, so a purchase always gets the
// "New Spell Learned" toast and its sound, whatever the table said before.
#ifndef SPELLBOOK_NOTIFY_H
#define SPELLBOOK_NOTIFY_H

#include <cstdint>
#include <vector>

class Player;

namespace SpellbookNotify
{
    /// Whether the push is switched on (Spellbook.Notify.Enable).
    bool Enabled();

    /// Marks one spell worth announcing, for as long as the client is running. Idempotent, and
    /// silent about spells a book does not offer (there is no row to push for those).
    void Push(Player *player, std::uint32_t spellId);

    /// The same for a list, in order. The bulk "learn everything" action uses it per spell, so
    /// each learn arrives announced exactly as a single purchase is.
    void Push(Player *player, std::vector<std::uint32_t> const &spellIds);

    /// Takes the notable bit off one spell's row when the client holds it notable, and remembers that the
    /// swap-in spell is muted for this session until forgotten or explicitly Unmuted. The row is the book's,
    /// else the client table's own.
    void Mute(Player *player, std::uint32_t spellId);

    /// Sends back the row Mute changed, notable bit included, and clears its session mute.
    void Unmute(Player *player, std::uint32_t spellId);

    /// Restores the notable row when a session-muted spell is forgotten so a later genuine learn still toasts.
    void OnForgotSpell(Player *player, std::uint32_t spellId);

    /// Clears per-character SpellCustomAttr session tracking on logout.
    void OnLogout(Player *player);

    /// Sends one spell's row with the client's quiet-learn bit (and no-placement bit up to level 10) set
    /// and the notable bit cleared, so the next SMSG_LEARNED_SPELL prints no chat line, shows no toast and
    /// places no button. A spell with no row in the book data or the client's table borrows one spare row id.
    void Quiet(Player *player, std::uint32_t spellId);

    /// Reads Spellbook.Notify.Enable; called once at startup and on every config reload.
    void LoadConfig();

    /// Puts back the row Quiet replaced, so a later genuine learn of the spell is announced as usual.
    void Unquiet(Player *player, std::uint32_t spellId);
}

#endif
