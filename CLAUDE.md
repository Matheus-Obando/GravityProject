# CLAUDE.md

This file guides Claude Code (claude.ai/code) when working in this repository.

## Project

**GravityProject** is an Unreal Engine 5 C++ game project. Its focus is planetary gravity zones: characters walk on spheres, cubes, boxes and splines, and each zone type has its own gravity behavior. It started from the UE Third Person template and still contains the template's Combat, Platforming and SideScrolling variants.

The project is part of a PDI (individual development plan). The gravity system is built as the **GravityFields** plugin (`Plugins/GravityFields`), which lives in its own repository (included here as a git submodule). GravityProject is its host and test project. Keep the plugin generic and self-contained.

- Engine: **UE 5.8**. The commands below use the Epic Games Launcher's default install folder (`C:\Program Files\Epic Games\UE_5.8`): change it if the engine is installed elsewhere. If other engine versions are installed, do not use them.
- Modules: `GravityProject` (game, `Source/GravityProject`) and `GravityFields` (plugin runtime module).
- Plugins enabled in the `.uproject`: GravityFields (project plugin), StateTree, GameplayStateTree, ModelingToolsEditorMode (editor only).
- Platform: Windows / Visual Studio. `GravityProject.sln` is generated, so do not edit it by hand.

If you hit deprecations or API changes from the 5.7 → 5.8 migration, fix them in project code. Never edit engine source.

## Build & Run

Close the Unreal Editor before building the Editor target, or use Live Coding (Ctrl+Alt+F11) for .cpp-only changes. Header/UPROPERTY/UFUNCTION/new-class changes need a full editor restart + build.

Run these commands from the project root (the folder that holds `GravityProject.uproject`).

```powershell
# Build editor target (Development)
& "C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" GravityProjectEditor Win64 Development -Project="$PWD\GravityProject.uproject" -WaitMutex
```

```powershell
# Regenerate Visual Studio project files (after adding/removing source files)
& "C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" -projectfiles -project="$PWD\GravityProject.uproject" -game -rocket -progress
```

```powershell
# Open the editor
& "C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "$PWD\GravityProject.uproject"
```

The project has no automated tests. Verify changes by building and testing in PIE. Logs go to `Saved/Logs/GravityProject.log`.

## GravityFields plugin (`GF` prefix, git submodule)

`Plugins/GravityFields` is a **git submodule** pointing to its own repository, `Matheus-Obando/GravityFieldsProject` (branch `main`). GravityProject is the plugin's host and test project: the plugin's code and docs live in that repository, while test levels and test Blueprints stay here.

- **Read `Plugins/GravityFields/CLAUDE.md` before changing plugin code or game code that uses it.** It holds the plugin's rules and architecture (gravity subsystem, fields, CMC/PMC, physics component, player controller, character).
- Key rule: the plugin must never depend on the game module (`GravityProject`), on `/Game/` assets or on this project's config.
- Changes to the plugin are committed in the submodule (plugin repository) first. Then this repository records the new plugin commit (`git add Plugins/GravityFields`). Both steps are commits, so both need the developer's approval (see Git).
- The submodule is checked out on `main`. Make sure it is on a branch, not a detached HEAD, before plugin changes are committed.
- Clone with `git clone --recurse-submodules`, or run `git submodule update --init` after a plain clone.

## Game module (`GP` prefix)

Project-specific classes use the `GP` prefix and `GRAVITYPROJECT_API`. Template classes (`GravityProject*`, `Combat*`, `Platforming*`, `SideScrolling*`) are Epic sample code: change them only when needed.

- **`AGravityProjectCharacter`** (template character, parent of `BP_BaseCharacter`): derives from `AGFCharacter`. `DoMove` builds input with `GetGravityRelativeMovementDirections`.
- **`AGravityProjectPlayerController`** (template controller, the parent of `BP_ThirdPersonPlayerController` through the `TP_ThirdPersonPlayerController` redirect): derives from `AGFPlayerController`.
- The prototype `UGPMovementComponent`/`UGPPawnMovementComponent` were removed. Assets that used them were resaved with `GFCharacterMovementComponent`, and the `SetGravityField`/`ClearGravityField` names were kept so old Blueprint calls still compile.
- **`Showcase/`**: helpers for test levels. `AGPTeleportPoint` marks a place the player can be sent to (`DisplayName`, `MenuOrder`); teleporting there releases the character's kept gravity. `AGPTeleportMenu`, placed once in a level, opens a menu during play (Tab by default) with one button per Teleport Point. Its screen, `UGPTeleportMenuWidget`, is built in C++, with no Widget Blueprint (hence the `SlateCore` dependency).
- Includes are module-relative (the module root is in `PublicIncludePaths`). Plugin headers are included as `"Fields/GFGravityField.h"` or `"GFGravitySubsystem.h"`.

## Code standards

These rules apply to the game module, the GravityFields plugin, config files and assets.

- **No unreadable abbreviations.** Names must say what they hold: `Center`, not `C`; `DirectionalVector`, not `DV`; `ControlledPawn`, not `P`; `DeltaRotation`, not `DeltaRot`. Loop counters (`Index`) and standard math terms that read as words (`Up`, `Forward`, `Normal`) are fine. Engine identifiers keep their engine names.
- **No new namespaces without the developer's consent.** Put helpers in the class as private (or protected) member functions, and constants as `static constexpr` class members. Ask before adding a namespace.
- **English only.** Code, comments, class, function and variable names, `UPROPERTY`/`UFUNCTION` metadata (`Category`, `DisplayName`, `ToolTip`), log messages, config, asset names, Blueprint variables and node comments, and documentation are written in English.
- **Tooltips on everything a designer sees.** The project aims to be simple to use and to keep its complexity out of the editor. Every `UPROPERTY` and `UFUNCTION` exposed to the editor or to Blueprints (`EditAnywhere`, `VisibleAnywhere`, `VisibleInstanceOnly`, `BlueprintReadWrite`/`ReadOnly`, `BlueprintCallable`, `BlueprintPure`, `BlueprintNativeEvent`, `BlueprintAssignable`, `CallInEditor`), every field of a Data Asset, and every `UENUM` value and `USTRUCT` field shown in the editor gets a `/** */` comment, which becomes its tooltip. Write it for a designer: say in plain words what the setting does and when to change it, and give units (cm, cm/s², degrees, degrees per second) and what 0 or an empty value means. Keep implementation details out of the tooltip; put them in a `//` comment in the `.cpp` instead. Blueprint function parameters are described with `@param` lines, and return values with `@return`. Variables and functions in Blueprints and Data Asset assets get a Description too. The Epic template classes are exempt unless they are changed.
- **No references to third-party games.** Do not name commercial games, their studios, characters, items or franchises anywhere in the project: code, comments, docs, commit messages, asset names, asset import source paths and level names. The repositories will become public. Describe features with generic terms, such as "planetary gravity", "launcher" or "spherical worlds".

## Conventions

- Use `TObjectPtr<>` for `UPROPERTY` object pointers, and forward-declare in headers.
- Gravity strength is in UE units (cm/s²). The default comes from World Settings (980).
- New engine modules go in the relevant `*.Build.cs`. Plugins must also be enabled in the `.uproject`.
- Renaming or moving a `UCLASS` or `UPROPERTY` that assets reference needs a `[CoreRedirects]` entry in `Config/DefaultEngine.ini` (for game classes) or in the plugin's own config (for plugin classes). Keep a redirect only until the assets that use the old name are resaved, then remove it: the project keeps no legacy gravity redirects. To resave with the editor closed, use the `ResavePackages` commandlet for assets and the `WorldPartitionResaveActorsBuilder` for actors placed in World Partition levels.

## Content & assets

- `Content/` holds binary `.uasset`/`.umap` files. Do not edit them as text. The level uses World Partition / One File Per Actor (`__ExternalActors__`, `__ExternalObjects__`).
- The main map is `Content/ThirdPerson/Lvl_ThirdPerson`. The variant maps are under `Content/Variant_*`. The GravityFields showcase and test level is `Content/Levels/L_GravityFieldsShowcase`: one area per field type with a walkable shape and an explanation board, plus an area for overlapping fields (blending, priority, curved corner). It is the level the editor opens (`EditorStartupMap`; the game's default map is still `Lvl_ThirdPerson`), and it is not World Partition. Each gravity field is attached to the mesh it acts on, so moving the mesh moves its gravity. Each area has a Teleport Point, about 800 cm from the edge of its field, reached through the level's Teleport Menu. `Content/Levels/L_GravityRampRoom` tests kept gravity: a closed room inside one floor field, whose walls and ceiling are reached only through quarter pipe ramps (one in the middle of each of the room's twelve edges: floor to wall, wall to wall and wall to ceiling; each ramp's gravity fields are attached to it, so they move together), with a small `Keep` field at each ramp end (`Release` where a ramp meets the floor). The ramps use `KeepPrevious`, so leaving one by its side falls back to the last surface the character stood on. `Content/Levels/L_GravityHollowSphere` is a hollow planet walked on from the inside: one Sphere field with `bInvertGravityDirection`, a little larger than the shell (`SM_HollowSphere`, inner radius 100 cm, scaled up; its collision is the mesh itself, so the inside is walkable). Walkable shapes never have sharp edges or ends: each one is the field's core grown by a constant distance (`SM_Rounded*` in `Content/LevelPrototyping/Meshes`), because a sharp edge where gravity turns radially makes the character glitch. The ready-to-place gravity field Blueprints belong to the plugin (`/GravityFields/Blueprints/Fields`). Gravity test Blueprints stay here, in `Content/Blueprints/Actors/GravityFields` and `Content/Blueprints/Actors/Test`.
- `BP_JumpPad` (`Content/LevelPrototyping/Interactable/JumpPad`) can be placed on any slope: its effect, `NS_JumpPad`, runs in local space, so it follows the pad's rotation. The launch `Velocity` is in world space, so set it on each placed pad.
- `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/` and `.vs/` are generated and git-ignored. The plugin's `Binaries/` and `Intermediate/` are ignored by the plugin repository's own `.gitignore`.

## Git

- `main` is the main branch (remote `origin`). Feature work happens on branches.
- **Never create a commit or a new branch without asking the developer first**, and wait for an explicit yes. This applies to this repository and to the plugin submodule, including commits and branches made as part of a larger task. Pushing follows the same rule. The developer may prefer to run the commit themselves.
