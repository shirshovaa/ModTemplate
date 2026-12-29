/// <summary>Объявляет управляемые подписки после загрузки реализации.</summary>
/// <returns>true, если загрузчик принял все обработчики.</returns>
bool PM_ModTemplate_RegisterEvents()
{
    return PersonalMods_RegisterEvent(PM_MOD_TEMPLATE_EVENT, "PM_ModTemplate_OnRefresh")
        && PersonalMods_RegisterEvent("EventLoadLocation", "PM_ModTemplate_OnLocationLoaded")
        && PersonalMods_RegisterEvent("Event_AfterSave", "PM_ModTemplate_OnAfterSave");
}

/// <summary>Объединяет повторные запросы обновления в один собственный отложенный вызов.</summary>
/// <remarks>Отменяется только событие с уникальным именем этого мода.</remarks>
void PM_ModTemplate_ScheduleRefresh()
{
    ClearPostEventsForEvent(PM_MOD_TEMPLATE_EVENT);
    PostEvent(PM_MOD_TEMPLATE_EVENT, PM_MOD_TEMPLATE_DELAY);
}

/// <summary>Показывает вызов hooks и использование настроек без изменения игрового мира.</summary>
void PM_ModTemplate_OnRefresh()
{
    if (!PersonalMods_IsModActive(PM_MOD_TEMPLATE_ID))
    {
        return;
    }
    aref state = PersonalMods_GetState(PM_MOD_TEMPLATE_ID);
    if (state is nullptr)
    {
        return;
    }
    object request;
    request.value = state.settings.Count$int(0) * state.settings.Gain$float(0.0) * state.settings.Scale$float(0.0);
    if (!PersonalMods_TryHandle(PM_MOD_TEMPLATE_HOOK, &request))
    {
        Trace("[ModTemplate] Calculation hook is unavailable");
        return;
    }
    PersonalMods_Notify(PM_MOD_TEMPLATE_NOTICE);
    state.refreshCount = state.refreshCount$int(0) + 1;
    state.lastResult = request.result;
    if (!state.settings.IsDiagnosticsEnabled$bool(false))
    {
        return;
    }
    if (state.settings.Mode == "Compact")
    {
        Trace("[ModTemplate] VALUE=" + request.result);
        return;
    }
    Trace("[ModTemplate] REFRESH value=" + request.result + "; caption=[" + state.settings.Caption + "]; count=" + state.refreshCount);
    if (state.settings.Mode == "Verbose")
    {
        object lifecycle;
        if (PersonalMods_ReadLifecycle(PM_MOD_TEMPLATE_ID, &lifecycle))
        {
            Trace("[ModTemplate] LIFECYCLE status=" + lifecycle.status);
        }
    }
}

/// <summary>Получает загрузку локации и планирует связанную с ней работу мода.</summary>
void PM_ModTemplate_OnLocationLoaded()
{
    if (!PersonalMods_IsModActive(PM_MOD_TEMPLATE_ID))
    {
        return;
    }
    aref state = PersonalMods_GetState(PM_MOD_TEMPLATE_ID);
    if (state is nullptr)
    {
        return;
    }
    state.locationCount = state.locationCount$int(0) + 1;
    PM_ModTemplate_ScheduleRefresh();
}

/// <summary>Планирует обновление после записи сейва и восстановления управляемых подписок.</summary>
void PM_ModTemplate_OnAfterSave()
{
    if (PersonalMods_IsModActive(PM_MOD_TEMPLATE_ID))
    {
        PM_ModTemplate_ScheduleRefresh();
    }
}
