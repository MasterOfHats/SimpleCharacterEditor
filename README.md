# SimpleCharacterEditor

An Unreal Engine 5 plugin that provides a data-driven asset editor for configuring characters with a real-time 3D preview viewport.

## Overview

SimpleCharacterEditor lets you define character data in reusable `USimpleCharacterDefinition` assets, edit them in a custom editor with a live 3D preview, and drag them into levels to spawn pre-configured actors. It is designed as a base framework — you extend the definition and preview actor classes to add your game-specific properties.

## Modules

| Module | Type | Purpose |
|---|---|---|
| `SimpleCharacterEditor` | Runtime | Core data assets, interface, and settings |
| `SimpleCharacterEditorEd` | Editor | Custom asset editor, viewport, factories, and detail customization |

## Setup

1. **Create a derived definition class** — Subclass `USimpleCharacterDefinition` (Blueprint or C++) and add your character properties (mesh, animations, etc.).

2. **Create a preview actor** — Create an Actor (Blueprint or C++) that implements `ISimpleCharacterDefinitionInterface`. In `SetCharacterDefinition()`, apply the definition's properties to the actor's components.

3. **Configure plugin settings** — In Project Settings > Simple Character Editor:
   - Set **Default Definition Class** to your derived definition class.
   - Set **Preview Actor** to your preview actor class.

4. **Create assets** — Right-click in Content Browser > Miscellaneous > Simple Character Definition. Double-click to open the editor with a live 3D preview.

5. **Use in levels** — Drag a definition asset from the Content Browser into a level to spawn a configured actor instance.
