# GravityProject

GravityProject is the **host project** used to develop and test [**GravityFields**](https://github.com/Matheus-Obando/GravityFieldsProject), an Unreal Engine 5 plugin for planetary gravity. It is not a game: it exists to build the plugin, try it out and show what it does.

**Looking for the plugin?** You do not need this project to use it. Get it from the [GravityFields repository](https://github.com/Matheus-Obando/GravityFieldsProject), which has its own installation steps and documentation.

## What is in each repository

| Repository | What it holds |
| --- | --- |
| [GravityFieldsProject](https://github.com/Matheus-Obando/GravityFieldsProject) | The plugin: its code, ready-to-place gravity fields and documentation. |
| GravityProject (this one) | The test levels, test Blueprints and walkable shapes, and a small game module with helpers for the levels. |

The plugin is included here as a Git submodule, in `Plugins/GravityFields`. It never depends on this project.

## Getting started

You need Windows, Unreal Engine **5.8** and Visual Studio with the C++ tools for Unreal.

1. Clone the project together with the plugin:

   ```
   git clone --recurse-submodules https://github.com/Matheus-Obando/GravityProject.git
   ```

   If you already cloned it without the plugin, run `git submodule update --init` in the project folder.

2. Open `GravityProject.uproject` and accept when Unreal offers to build the missing modules.
3. Open one of the levels below and press Play.

## Test levels

They are in `Content/Levels`:

| Level | What it shows |
| --- | --- |
| `L_GravityFieldsShowcase` | One area for each type of gravity field, plus overlapping fields. Start here. Press **Tab** while playing to teleport between areas. |
| `L_GravityRampRoom` | A closed room where ramps lead from the floor to the walls and the ceiling. |
| `L_GravityHollowSphere` | A hollow planet, walked on from the inside. |

## Contributing

Changes to the plugin are committed in the plugin's repository first. Then this project records the new plugin version. Test levels and test-only assets stay here. [CLAUDE.md](CLAUDE.md) has the build commands, code standards and conventions.

## Third-party content

This project started from Unreal Engine's Third Person template and includes sample content from Epic Games, such as the mannequins and the template's levels. That content is under the [Unreal Engine End User License Agreement](https://www.unrealengine.com/eula/unreal).
