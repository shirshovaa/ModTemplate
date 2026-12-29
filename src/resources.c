/// <summary>Читает объявленный JSON и копирует нужное число в состояние текущего экземпляра.</summary>
/// <param name="context">Контекст запуска и получатель причины отказа.</param>
/// <returns>true при поддерживаемом формате и допустимом множителе.</returns>
/// <remarks>Ссылка native JSON не хранится между вызовами и загрузками сохранений.</remarks>
bool PM_ModTemplate_LoadData(ref context)
{
    string path = PersonalMods_ResourcePath(PM_MOD_TEMPLATE_ID, "sampleData", "data");
    if (path == "")
    {
        context.error = "The sampleData resource is unavailable";
        return false;
    }
    ref configuration = LoadJsonFile(path);
    if (configuration is nullptr)
    {
        context.error = "Cannot parse sampleData JSON";
        return false;
    }
    float multiplier = configuration.multiplier$float(0.0);
    if (configuration.formatVersion$int(0) != 1 || multiplier <= 0.0 || multiplier > 10.0)
    {
        context.error = "Unsupported sampleData format or multiplier";
        return false;
    }
    context.state.resourceMultiplier = multiplier;
    return true;
}

/// <summary>Показывает создание принадлежащей экземпляру модельной entity по запросу игрового кода.</summary>
/// <returns>true, если модель уже существует либо успешно создана.</returns>
/// <remarks>Шаблон сам эту функцию не вызывает. Геометрию, слои и позицию добавляет автор мода.</remarks>
bool PM_ModTemplate_CreateModel()
{
    if (PersonalMods_HasEntity(PM_MOD_TEMPLATE_ID, PM_MOD_TEMPLATE_MODEL))
    {
        return true;
    }
    return PersonalMods_CreateEntity(PM_MOD_TEMPLATE_ID, PM_MOD_TEMPLATE_MODEL, "MODELR");
}
