# AutoTarget

AutoTarget is an optional CoA client add-on. When you press an attack key, it can select the
enemy you aim at before casting. AutoTarget is off until you enable it in its settings.

## Installation

1. With the client closed, copy the entire `AutoTarget` directory to `Interface/AddOns`.
2. Open the client and enable **AutoTarget** in the character-selection AddOns list.
3. In game, open **Esc > Interface > AddOns > AutoTarget** and enable automatic targeting,
   or type `/autotarget on`.

## Targeting and markers

- A moved pointer over a living enemy takes priority. Otherwise, AutoTarget uses visible enemy
  nameplates near the aiming point. A current target in the aim circle is kept unless another
  enemy is sufficiently closer to the center. When no enemy is in aim, the add-on can fall
  back to the game's nearest-enemy action.
- Disable **Switch to the enemy I look at** to keep any living hostile target before checking
  the pointer, visible nameplates, and the optional nearest-enemy fallback.
- By default, a soft bar-hugging glow and chevron mark the next enemy (warm white/amber) or a
  kept target (light blue), and green marks the next ally when directed healing is enabled.
  **Dim other enemy nameplates** gently dims non-targeted attackable enemy nameplates while you
  have an active target (never dimming your own nameplate or friendly plates) and restores full
  opacity immediately when your target clears or the option is unchecked. **Classic corner
  marker** (and **Thin corners**) remain available as opt-in alternatives, along with lock glyph,
  size, and opacity controls.
- **Heals go to the ally I look at** is off by default. When enabled, eligible helpful actions
  can cast on the ally under the pointer or a friendly nameplate in aim without changing your
  target. Friendly target and optional self-cast serve as fallbacks.
- Under **Healing and lock**, set an ability to **Never pick** to retain manual targeting for it
  or **Always the one I look at** to choose by aim without the usual switching margin.
  Bind **Keep my target** under **Esc > Key Bindings > AutoTarget**. The lock defaults to hold
  and can be changed to tap-to-toggle.
- **Prefer enemies that are fighting me** is off by default and requires working
  `nameplateNtarget` unit tokens.

Use `/autotarget aim who` out of combat to see the next pick and its reason. Use
`/autotarget check` to list the keys the add-on handles.

## Compatibility

- Supports keys bound to the default action bars or ElvUI 7.27 action bars. It leaves macros
  and non-harmful items alone. Clicking an action bar button with the mouse uses normal
  client behavior.
- Nameplate aiming requires visible plates and client support for `nameplateN` unit tokens.
  Without those tokens, basic targeting still works.
- Nameplates can be visible beyond spell range or through obstacles. The secure chooser has
  no range or line-of-sight test. A refusal observed in combat can be applied after combat if
  the refused unit is still the target.
- The secure chooser cannot directly identify a manual target change in combat. It uses the
  aim rule and can retarget a remembered plate that remains in aim.
- Optional directed healing casts through the add-on's secure button, so those keys lack the
  normal action bar press animation and hold-to-cast repeat.

Other add-ons can list bindings to leave alone in `AutoTarget.reservedKeys`. A controller
add-on using the pointer-aimed buttons can set `AutoTarget.pointerAimActive` to a function that
returns whether pointer aiming is active.

## Tests

`client/test_autotarget.py` covers action filtering, secure targeting, switching, healing,
locking, and preview chooser agreement using the Lua 5.1 runtime from
`client/requirements-test.txt`.

## License

GPL v2, under the terms of the repository's [LICENSE](../../LICENSE).
