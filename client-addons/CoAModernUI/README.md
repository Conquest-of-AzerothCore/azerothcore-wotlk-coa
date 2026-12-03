# CoA Modern UI

An optional, zero-dependency, flat dark RPG HUD and Edit Mode add-on for Conquest of Azeroth (3.3.5a) — no ElvUI required and no MPQ patching needed.

## Features
- **Modular Edit Mode (`/coaui edit`):** Drag any HUD frame (unit frames, cast bars, action bars 1–5, stance/pet bars, XP/reputation bars, buffs/debuffs, minimap, chat, objective tracker), scroll-wheel resize, right-click hide/show, rotate bars (horizontal/vertical), snap grid, and create/copy/reset/revert custom layouts.
- **Built-in Presets:** `Wide` (1440p+ / ultrawide default), `Compact` (standard 1080p / laptop, automatic fallback on narrower screens), and `Pad` (controller-friendly layout).
- **Clean Dark RPG Unit Frames & Bars:** Flat 1px dark slate borders, high-contrast health/power bars (`Modern default`, `Class colour`, or `Dark`), crisp cooldown counters, and CoA resource bar docking.
- **Bundled Open-Source Typography:** Static **Inter v4.1** (SIL OFL 1.1) for UI controls and labels, paired with **JetBrains Mono** (SIL OFL 1.1) for HUD numbers, counters, cooldowns, and keybinds.
- **Automatic ElvUI Coexistence:** Automatically stands down without touching any frames if ElvUI is enabled.

## Installation
1. With the client closed, copy `client-addons/CoAModernUI` into `<game>/Interface/AddOns/CoAModernUI`.
2. Enable **CoA Modern UI** in the character-selection AddOns list.
3. Type `/coaui edit` in game to open Edit Mode, `/coaui layout Wide` or `/coaui layout Compact` to switch presets, or `/coaui off` to disable for this account.

## Slash Commands
- `/coaui edit` (or `/cmui edit`) — toggle Edit Mode
- `/coaui layout <name>` — switch this character's layout (`Wide`, `Compact`, `Pad`, or custom copy)
- `/coaui default <name>` — set the account-wide default layout
- `/coaui status` — print active layout, ElvUI stand-down status, and persistence status
- `/coaui off` / `/coaui on` — disable or re-enable for this account (takes effect on reload)

## License & Third-Party Notices
See [NOTICES.txt](NOTICES.txt) for full MIT and SIL Open Font License 1.1 notices.
