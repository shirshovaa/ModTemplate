# Mod template for Caribbean Legends Mod Loader 2.0 (CLML 2.0)

[Документация на русском](README.ru.md)

CLML 2.0 provides a common integration layer for script mods for **Caribbean Legend 2.0**. It discovers compatible packages, presents them to the player, stores the enabled selection, supplies settings and localization, checks declared overlaps and manages mod startup and cleanup. This repository explains how to connect your own project.

## Why move a mod to CLML?

**The main benefit is delivering your gameplay logic in its own files instead of shipping an entire modified stock script.** One shared loader supplies the integration infrastructure; each author maintains their own mod.

With regular Workshop overlays, overlapping virtual file paths cause the engine to reject the conflicting packages. This behavior is documented in the [official Blackmark Studio guide](https://github.com/Blackmark-Studio/stormworkshoptool/wiki/Создание-модов-к-Caribbean-Legend#конфликты).

For example, two independent authors change different functions in Program/quests/Sharlie/SharlieFinal.c and both ship the complete file. Their packages overlap even if the edits touch different parts. Moving the implementations into separate module.c files with distinct declared overrides removes that file overlap. If both mods override the same function, CLML identifies the specific overlap and prevents applying that selection. Authors still need to establish gameplay compatibility between different functions.

| Author/player task | An approach based on copied game scripts | What CLML adds |
| --- | --- | --- |
| Connect custom code | Each package maintains its own stock-file insertions | The loader provides common entry points; the mod lives in its own directory |
| Coexist with other changes | A complete file also contains all unchanged functions | Separate scripts reduce unnecessary path overlaps |
| Understand override conflicts | A filename does not identify the functions changed by each mod | The manager identifies declared functions and their owners |
| Choose a script-mod selection | Subscriptions alone do not provide a common logical enable/disable interface | One in-game window stores the selection; disabled implementations do not activate in a fresh process |
| Add settings | The author builds a menu and persistence mechanism | A declarative schema drives shared UI controls |
| Add translations | Each project establishes its own conventions | Common game-language selection, English fallback and separate language overlays |
| Own handlers and temporary objects | Each mod establishes its own startup/cleanup discipline | Explicit Register/Dispose, managed events and an owner-tracked entity pool |
| Maintain game entry-point changes | Bootstrap insertions are duplicated across packages | Shared integration is maintained in the loader; authors maintain their own game dependencies |

This comparison concerns the implementation pattern of shipping complete script copies, not every item in the Workshop. An existing Workshop mod may already be well isolated. A pure texture replacement may not need the manager. CLML is most useful for script mods needing shared configuration, localization, events and managed activation.

## Steam, overlays and the manager

Steam delivers files and updates. The engine exposes them through the shared virtual Program/Resource tree. CLML works above that tree and manages the lifecycle of **script packages that implement its contract**.

```text
Steam Workshop items or local overlays
                 |
   Engine's virtual Program and Resource
                 |
      CLML: descriptions and mod plan
                 |
  Allowed packages -> Register -> events -> Dispose
```

A dependent mod remains a separate Workshop item, outside the loader's physical directory. List CLML 2.0 as a requirement; players need both items. Downloaded items reside separately under `steamapps/workshop/content/2230980/<WorkshopItemId>`, while script paths remain shared virtual paths.

**Disabling a mod in CLML and unmounting its overlay are different operations.** CLML prevents the disabled implementation from activating and denies access through its resource API. The package's files remain mounted by the engine. Consequently, a logically disabled mod can still participate in a file conflict if it ships the same path as another package.

## The complete loading sequence

1. **Game startup.** The loader's standard overlay connects the shared infrastructure through its integration entry points. A dependent mod does not need its own copies of seadogs.c, mainmenu.c or other bootstrap files.
2. **Discovery.** CLML enumerates the virtual Program/personal_mods directories. Each directory name is the package ID: an ASCII identifier using letters, digits and underscores with a valid identifier-start character. Executable packages require manifest.h and module.c.
3. **Main-menu preview.** CLML loads manifest.h and calls `PM_<ID>_Describe`. If a settings schema is declared, its header is loaded separately and `PM_<ID>_DescribeSettings` is called. Disabled mods can also provide descriptions. Their module.c is not activated during preview.
4. **Description validation.** Required metadata, the exact supported API contract, resource declarations and settings schema are checked. Defaults are combined with validated saved values. A resource declaration checks a file; it does not load a model or sound.
5. **Player selection.** The UI displays names, descriptions, settings and declared override overlaps. Apply saves the chosen configuration; it does not hot-load scripts. Fully restart after changing enabled mods or settings. New package IDs are enabled by default when they have no saved selection.
6. **Session preparation.** New-game activation occurs before InitGame; save-game activation occurs after LoadEngineState. CLML builds the active selection and resolves conflicts before loading implementations. Register must not assume that all location objects already exist.
7. **Implementation loading.** Only an allowed package has `personal_mods/<ID>/module.c` loaded through LoadSegment. The entry file can #include related owned scripts. CLML then looks up the required Register and Dispose functions.
8. **Registration.** `PM_<ID>_Register` receives an instance context and settings snapshot. A true result with an empty context.error means successful preparation. CLML marks the mod active and attaches events declared through its API. Named hooks become dispatchable after the loader finishes loading and enters its ready phase.
9. **Startup failure.** false, context.error or a registration error rejects startup. If Register began, CLML invokes Dispose for partial cleanup, records the reason and does not attach deferred managed subscriptions. Resident code is not unloaded, so retrying requires a restart. A failed instance does not make an already installed override automatically safe.
10. **Execution and shutdown.** Mods work through events and explicit integration points. On save replacement, a new game, return to the main menu or normal exit, CLML stops live instances in reverse activation order. Managed registrations are removed before Dispose; the integrated game shutdown paths delete ordinary world entities afterwards.

Writing a save does not end the session: CLML temporarily detaches managed subscriptions and restores them after saving. It does not call Register/Dispose solely to write a save. Direct engine subscriptions and a mod's own PostEvent calls remain the author's responsibility.

## Minimum contract for your own mod

An installed MyMod package needs this structure:

```text
Program/
  personal_mods/
    MyMod/
      manifest.h
      module.c
```

manifest.h must provide PM_MyMod_Describe:

```c
/// <summary>Объявляет метаданные мода без изменения игрового состояния.</summary>
void PM_MyMod_Describe()
{
    PersonalMods_SetMetadata("My mod", "Description of my mod", "1.0.0", 4);
}
```

module.c must provide bool PM_MyMod_Register(ref context) and void PM_MyMod_Dispose(ref context). This minimal example adds only a temporary event counter:

```c
/// <summary>Подготавливает временное состояние и объявляет обработчик локации.</summary>
/// <param name="context">Контекст экземпляра и получатель причины отказа.</param>
/// <returns>true после успешной подготовки.</returns>
bool PM_MyMod_Register(ref context)
{
    context.state.locationCount = 0;
    if (!PersonalMods_RegisterEvent("EventLoadLocation", "PM_MyMod_OnLocationLoaded"))
    {
        context.error = "Cannot register the location handler";
        return false;
    }
    return true;
}

/// <summary>Выполняет собственную логику после события загрузки локации.</summary>
void PM_MyMod_OnLocationLoaded()
{
    if (!PersonalMods_IsModActive("MyMod"))
    {
        return;
    }
    aref state = PersonalMods_GetState("MyMod");
    if (state is nullptr)
    {
        return;
    }
    state.locationCount = state.locationCount$int(0) + 1;
    // Здесь располагается логика мода, подходящая этому событию.
}

/// <summary>Освобождает временное состояние, в том числе после частичного старта.</summary>
/// <param name="context">Контекст с причиной завершения.</param>
void PM_MyMod_Dispose(ref context)
{
    DeleteAttribute(context, "state");
}
```

These files supply both metadata and the executable contract. Do not call Register yourself, #include your mod from game files, or edit a loader module list: discovery uses the package directory. A manifest without the required module.c is not a complete executable package.

The metadata value 4 is the required API contract, not the game version or the mod's own version. The current loader accepts its supported contract only. Declare it explicitly; dynamically using PersonalMods_ApiVersion would hide incompatibility with a future API change.

## Settings, localization and resources

**Settings.** Describe calls PersonalMods_DeclareSettings("settings.h"). A separate PM_MyMod_DescribeSettings declares parameters. The supported types are bool, enum, text, int, float and range, with choice labels, groups, text lengths, numeric bounds and steps. The schema ships with the mod; CLML creates user settings.values beside the installed manifest.h and settings.h. Neither that user file nor enabled.txt belongs in an author's package. For Workshop this is the downloaded mod directory; CLML does not guarantee that Steam updates preserve additional files there.

Register already receives context.settings. PersonalMods_ReadSettings("MyMod", &values) returns an independent copy of the accessible snapshot. For frequent access, copy the needed configuration once into context.state.settings, as this template does. There is no need to read a file for every event or create a separate global settings store. UI changes do not mutate a running instance's snapshot.

The enabled selection is stored separately in SAVE/personal_mods_options. A stale record for a removed package cannot load nonexistent files: without a discovered directory the mod does not activate. Reinstalling the same ID can restore the previous selection.

**Localization.** PersonalMods_Text("MyMod", "Key") reads the current game-language dictionary and falls back to English when a file or key is missing. An empty string is a valid translation. The builder places localization/english.json and russian.json at `Resource/INI/texts/<language>/MyMod.json`. The common builder requires an English dictionary for a localized package. Setting keys and enum IDs remain stable; their display labels are translated.

An additional language can be supplied as a separate resource overlay with a new `Resource/INI/texts/<language>/MyMod.json`. It requires no executable module.c. See examples/LanguagePack/payload. This does not register a language for the entire game or add a language selector. Do not duplicate a dictionary already supplied at that virtual path by another overlay.

**Resources.** A separate PM_MyMod_DescribeResources uses PersonalMods_DeclareResource with literal resource IDs, kinds and relative paths. Supported kinds are model, model_config, texture, sound and data. Package-owned directories reduce accidental overlaps. ResourcePath resolves resources during the owner's Register and after activation, not during preview. File availability is not proof that a material setting is applied or an arbitrary format is supported by the engine. See [resource examples and API](docs/Resources.md).

## Memory ownership and cleanup

| Item | Owner and lifetime |
| --- | --- |
| Instance context | CLML, from the beginning of Register until Dispose completes |
| context.settings | CLML's independent snapshot for this activation |
| context.state | The mod defines its schema; the container belongs to the instance and is removed when it ends |
| ref/aref from GetState and GetEntity | Borrowed references; do not retain after instance shutdown or loading another save |
| RegisterEvent subscriptions and named hooks | CLML tracks the owner and removes registrations at shutdown |
| Entities created through CreateEntity | CLML tracks them in a shared pool; authors can release explicitly and the loader removes leftovers |
| Direct subscriptions, PostEvent, unmanaged entities and dynamic objects | The author cancels actions, removes owned objects and restores changed state |
| Persistent quest progress | The author defines saved fields and restoration independently of temporary state |

The context exposes modName, reason, settings, state and error; cleanup also receives isPartialStart and can report cleanupError. Dispose must tolerate an incomplete Register. Releasing an absent owned resource should be valid. Never clear a shared game event together with other mods' handlers.

Storm uses dynamic attribute trees rather than CLR objects. Native saves can contain temporary CLML service records; on restoration the loader clears those records and creates a fresh instance. This does not automatically persist arbitrary references, function values or quest progress. A loaded segment and a live instance are also different: Dispose releases state and resources, not resident code.

## Events, named hooks and overrides

For ordinary events, use PersonalMods_RegisterEvent during Register. The handler must exist and use the `PM_<ID>_` prefix. CLML attaches the subscription only after successful startup and removes it when the instance ends.

A named hook needs an explicit caller. PersonalMods_RegisterHook declares a handler taking ref context; PersonalMods_TryHandle calls it and returns context.handled; PersonalMods_Notify sends an empty context and ignores its result. A hook does not intercept a game function merely because its name matches. One owner is allowed per hook; registration conflicts are reported during startup.

When no suitable event or established integration point exists, use a Storm override/super path verified for the target function. Declare every overridden function through PersonalMods_DeclareOverride in Describe. The examples/OverrideExample package overrides SetOfficersInCabin, calls the original exactly once and only adds logging. CLML reports an override conflict if another enabled package declares the same function.

An override becomes resident when the segment is loaded, before Register finishes. Its own logic must therefore check PersonalMods_IsModActive and preserve the original behavior through super when inactive. Dispose does not undo the override. The loader does not automatically chain multiple overrides of the same function.

## What this template contains

| File | Purpose |
| --- | --- |
| src/manifest.h | Metadata, settings-header declaration and sampleData declaration |
| src/settings.h | Examples of all six parameter types |
| src/module.c | Register/Dispose, constants and implementation includes |
| src/events.c | Location/save event handling and an owned delayed update |
| src/hooks.c | Calculation through TryHandle and notification through Notify |
| src/resources.c | Read declared JSON and optionally create an owned model entity |
| localization | Metadata, setting-label and choice translations |
| assets | Only the owned sample.json with formatVersion=1 and multiplier=2 |
| examples/OverrideExample | A separate executable package with one override |
| examples/LanguagePack | A separate resource translation without scripts |
| tools/BuildOverlay.ps1 | A wrapper over the shared CLML packager |

The template changes no quests or locations, creates no model during registration and triggers no intentional startup failures. After a relevant event its example calculates Count × Gain × Scale × multiplier and optionally logs the value. Normal includes a caption and counter, Compact keeps only the value, and Verbose adds lifecycle diagnostics. CreateModel is a callable author-code example, not an automatic allocation. Remove unused examples together with their declarations.

Every owned function has Russian XML-style comments. They are ordinary Storm comments. Sources use UTF-8 without BOM, LF and four-space indentation. JSON does not support comments.

## Move an existing mod to CLML

1. Extract your own changes from complete game files. Identify the events and functions you actually need instead of moving the whole stock script tree into a new directory.
2. Choose a unique ID. Move the code into src, add Describe/Register/Dispose, and replace bootstrap insertions with the manager's public APIs.
3. Subscribe to suitable events. For real overrides, declare exact function names and preserve original behavior when inactive. Investigate missing integration points separately; a manifest cannot create a nonexistent interception mechanism.
4. Put settings in a schema, text in dictionaries and resources under your package ID. Replace duplicated menus and storage with the shared mechanisms where appropriate.
5. Separate persistent progress from temporary objects. Dispose must cancel only owned delayed actions and clean up even after partial startup.
6. Remove old full game files and bootstrap insertions from the **distributed package** once their contract-based replacements exist. Adding manifest.h beside the old file copies does not eliminate their overlaps.
7. Build an independent package, declare CLML 2.0 as a requirement and explain the upgrade from the previous release to players. Preserve your saved quest-data contract or explicitly provide a conversion when required.

## Build and install

The shared packager requires Python 3, PowerShell 7 and CLML sources containing tools/BuildModOverlay.py. Development tools are not shipped in the Workshop runtime package. From this project's directory:

```powershell
& ./tools/BuildOverlay.ps1 -LoaderRoot 'C:\Sources\CLML' -GameRoot 'C:\Games\Caribbean Legend'
```

Replace these example paths. Alternatively set CLML_SOURCE_ROOT and CARIBBEAN_LEGEND_GAME_ROOT. The result is dist/ModTemplate with Program and Resource directly inside it. Building changes neither the game nor Workshop. The packager helps validate composition; execution itself only requires the installed package structure described above.

For MyMod, consistently replace ModTemplate in paths, builder package IDs, function/event names, dictionary calls and resource directories. Replace the PM_MOD_TEMPLATE_ constant prefix too. Renaming only the source project directory does not change the runtime package ID.

The main mod, optional override and language overlay are not combined automatically. Use -Example OverrideExample to build the override at examples/OverrideExample/dist/OverrideExample. The language item's ready directory is examples/LanguagePack/payload.

For Workshop Contents folder select the built package directory containing Program/Resource directly. Do not distribute Git, development tools, IDE data, saves or a user's settings.values. Local installation with the game closed uses a separate `overlay_<ID>` folder and its line in overlays.txt; do not mount a second Workshop copy of the same mod simultaneously.

## Boundaries

CLML reduces file overlaps and standardizes mod management. It does not merge identical files, detect every semantic quest conflict or guarantee compatibility with each game update. Authors remain responsible for the game functions and data their mods depend on.

The manager provides no general inter-mod dependency graph, hot recompilation or safe removal of resident overrides. Matching API metadata validates a contract, not gameplay correctness. Explicit startup refusals are handled; arbitrary Storm runtime errors are not isolated with try/catch. Crashes and forced termination do not guarantee Dispose.

For script mods this provides shared infrastructure, leaving authors to maintain their own gameplay behavior and players to choose a compatible selection in one interface. Distribution through Steam continues to use the standard mod delivery mechanism.
