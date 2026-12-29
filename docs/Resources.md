# Owned resources through CLML

[Русский](Resources.ru.md)

The working manifest declares sampleData as data. Its file is assets/Resource/INI/personal_mods/ModTemplate/sample.json. The common builder preserves the virtual path. Register obtains it with PersonalMods_ResourcePath, reads it with LoadJsonFile and copies only a validated multiplier into context.state. formatVersion must be 1; multiplier must be greater than 0 and no greater than 10. The mod needs neither a custom JSON parser nor a cache of native references.

## All supported resource kinds

For a custom package named MyMod:

| kind | Source path relative to the repository | ResourcePath result |
| --- | --- | --- |
| model | assets/Resource/models/object/MyMod/board.gm | object\MyMod\board, without .gm |
| model_config | assets/Resource/models/object/MyMod/board.json | Resource\models\object\MyMod\board.json |
| texture | assets/Resource/Textures/MyMod/board.dds | MyMod\board.dds |
| sound | assets/Resource/Sounds/MyMod/click.wav | MyMod\click.wav |
| data | assets/Resource/INI/personal_mods/MyMod/sample.json | Resource\INI\personal_mods\MyMod\sample.json |

Accepted formats are GM; model JSON; DDS/TGA/TX; WAV/OGG/MP3/FLAC; and data files with valid relative paths. For sound, CLML declares and resolves a file, not a new audio player; actual codec support belongs to the engine. The following snippets apply **after providing your own files**. They do not declare missing resources in the runnable template.

### Resource manifest

```c
/// <summary>Объявляет собственные экспортированные файлы без загрузки в память.</summary>
void PM_MyMod_DescribeResources()
{
    PersonalMods_DeclareResource("board", "model", "board.gm");
    PersonalMods_DeclareResource("boardMaterial", "model_config", "board.json");
    PersonalMods_DeclareResource("boardTexture", "texture", "board.dds");
    PersonalMods_DeclareResource("click", "sound", "click.wav");
    PersonalMods_DeclareResource("sampleData", "data", "sample.json");
}
```

DescribeResources is an optional separate callback invoked by CLML. It may contain only DeclareResource calls with three string literals. Conditions, loops, macros as arguments and concatenation are not supported by the common packager. Do not put these declarations in the regular Describe or Register callbacks.

### Load an owned model

```c
/// <summary>Загружает объявленную геометрию в принадлежащую вызывающему коду entity.</summary>
/// <param name="model">Живая модельная entity; её жизненным циклом управляет владелец.</param>
/// <returns>true после подтверждённой загрузки геометрии.</returns>
bool PM_MyMod_LoadBoard(ref model)
{
    return PersonalMods_LoadModel(model, "MyMod", "board");
}
```

Use PersonalMods_CreateEntity, PersonalMods_GetEntity and PersonalMods_ReleaseEntity to own a model entity, as shown by the optional PM_ModTemplate_CreateModel factory. The main Register does not call it. Render layers, positioning, scaling and removal from layers belong to your gameplay code; loading GM alone does not display an object in the world. Do not retain borrowed entity references across sessions.

For a native dynamic object, PersonalMods_ApplyObjectModel("MyMod", "board", instance, loc, transform) obtains its temporary entity, loads GM and reapplies the transform. Check the returned bool. The mod owns rollback, removal of its dynamic objects and the order in which assembly parts are removed. This API does not create or delete the object itself. This repository does not ship a pretend prefab or inject unknown geometry into the game.

### What model JSON does

model_config validates a JSON file corresponding to a declared GM. **Automatic application of albedo_texture is not guaranteed by this loading path**: an engine comparison test kept the usual material through MSG_MODEL_LOAD_GEO, while a GM directly referencing the diagnostic DDS displayed it correctly. LoadJsonFile itself works; applying model configuration is a separate issue. Other fields and prefab paths need their own checks.

For predictable results, GM internal references should point directly to declared owned textures such as MyMod/board.dds. Do not assume a neighboring JSON file redirects textures automatically. The builder checks GM 5/6 texture tables and JSON *_texture fields, requires declared owned textures, and requires a matching GM for model_config. It does not rewrite links for you. This public project includes no stock game models or textures.

## Lifecycle and limitations

Declarations are validated before module.c is loaded; a missing file blocks the mod. Declaring a file does not load graphics. ResourcePath is available during the owner's Register and after successful activation, not during Describe, preview or after shutdown. Resource IDs are owner-local; IDs and paths cannot be duplicated within a package. Use ASCII identifiers and relative paths without empty segments, . or ..; Storm path strings use a single backslash.

An overlay is not a private sandbox. The engine merges all Program/Resource trees into a shared virtual filesystem. Another package exposing the same path can cause an engine-level conflict before CLML scripts run. Disabling a mod does not remove overlay files. CLML provides no separate GPU/audio cache or promise of hot code unloading.

Localization is not runtime data: dictionaries must be readable from the main menu. Use localization/<language>.json and PersonalMods_Text; CLML supplies the English fallback.

Builder checks do not verify rendering, arbitrary native model formats or sound playback. Test each real asset and the gameplay path that uses it in Caribbean Legend 2.0.
