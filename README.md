# Scrollworks

A terminal text adventure engine (Zork-style), written in C++17 + Qt 6 Core (no Widgets).
Games (worlds) are described in JSON files and loaded at runtime.

## Build and run

```sh
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
build/scrollworks examples/forgotten-manor.json
```

A world file is required: running the binary without one prints an error
and usage instructions.

## Example games

The `examples/` directory holds the games shipped with the repository:

| File | Description |
|------|-------------|
| `examples/forgotten-manor.json` | A short demo: darkness, light sources, a locked door and a dialogue. |

## Architecture

```
src/
├── core/        World model (knows nothing about the terminal)
│   ├── Entity           base: id, name, description, aliases, articles, onItemUsed()
│   ├── Item             + takeable, scenery, use(), emitsLight()
│   │   ├── KeyItem      opens doors whose keyId matches
│   │   └── LightSource  torch/candle/candelabra: lights, goes out, lights up rooms
│   ├── Door             open/locked, shared by both sides
│   ├── Room             graph vertex: exits, items, NPCs, darkness
│   ├── Exit             edge: direction -> room (+ optional door)
│   ├── Npc              character with a dialogue and an inventory
│   ├── Player           position + inventory
│   ├── ItemContainer    owns items (unique_ptr); moving = transferring ownership
│   └── World            owner of rooms, doors, NPCs and dialogues
├── dialogue/    DialogueTree (graph of lines) and DialogueRunner (conversation in the terminal)
├── commands/    Command pattern: one object per verb + parser + registry
├── engine/      Game (main loop), GameContext, Scope (name resolution), RoomPresenter
├── loader/      WorldLoader (JSON -> World, with validation) and ItemFactory (item types)
├── io/          IConsole (interface) and TerminalConsole (UTF-8 stdin/stdout)
└── util/        text normalization (lowercase, no accents)
```

### Principles

- **Model independent from the UI**: domain actions return an `ActionResult`; commands do the printing.
- **Explicit ownership**: `World` owns rooms/doors/NPCs; `ItemContainer` owns items. Everything else uses non-owning pointers.
- **Open for extension**:
  - new verb → a `Command` subclass registered in `registerBuiltinCommands()`;
  - new item type → an `Item` subclass + `ItemFactory::registerType()`;
  - new "use X on Y" interaction → override `Entity::onItemUsed()` on the target.

## World format (summary)

See `examples/forgotten-manor.json` for a complete example. Main fields:

| Object   | Fields |
|----------|--------|
| root     | `title`, `intro`, `startRoom`, `rooms`, `doors`, `npcs`, `dialogues` |
| room     | `id`, `name`, `description`, `dark`, `darkDescription`, `exits`, `items`, `npcs` |
| exit     | `direction`, `to`, `door` (optional) |
| item     | `id`, `type` (`item`/`key`/`light`), `name`, `description`, `takeable`, `scenery`, `aliases`, `article` |
| key      | + `keyId` |
| light    | + `lit`, `needsIgniter` |
| door     | `id`, `name`, `description`, `locked`, `open`, `keyId` |
| npc      | `id`, `name`, `description`, `dialogue`, `items` |
| dialogue | `id`, `start`, `nodes[{id, text, choices[{text, next}]}]` (an empty `next` ends the conversation) |

`article` is optional and overrides the automatic "a"/"an" (e.g. `"some"` for "some water").
