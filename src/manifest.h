// Этот сегмент читается в главном меню, даже когда мод выключен.
// Здесь разрешены только описания. Игровые события и ресурсы создаются в Register.

/// <summary>Объявляет локализованные метаданные и отдельный файл схемы настроек.</summary>
/// <remarks>4 — версия контракта CLML, а 1.0.0 — независимая версия этого примера.</remarks>
void PM_ModTemplate_Describe()
{
    string displayName = PersonalMods_Text("ModTemplate", "DisplayName");
    string description = PersonalMods_Text("ModTemplate", "Description");
    PersonalMods_SetMetadata(displayName, description, "1.0.0", 4);
    PersonalMods_DeclareSettings("settings.h");
}

/// <summary>Объявляет собственный JSON-файл без чтения содержимого и создания entity.</summary>
/// <remarks>Здесь нужны литералы: общий сборщик читает этот же список ресурсов.</remarks>
void PM_ModTemplate_DescribeResources()
{
    PersonalMods_DeclareResource("sampleData", "data", "sample.json");
}
