/// <summary>Подтверждает старт демонстрационного перехвата без создания игровых ресурсов.</summary>
/// <param name="context">Контекст загрузчика и временный владелец состояния.</param>
/// <returns>true после инициализации временного счётчика.</returns>
bool PM_OverrideExample_Register(ref context)
{
    context.state.callCount = 0;
    Trace("[OverrideExample] REGISTER_OK");
    return true;
}

/// <summary>Удаляет временные данные; резидентный override остаётся подключён до перезапуска.</summary>
/// <param name="context">Контекст завершаемого экземпляра.</param>
void PM_OverrideExample_Dispose(ref context)
{
    DeleteAttribute(context, "state");
    Trace("[OverrideExample] DISPOSE reason=" + context.reason);
}

/// <summary>Дополняет вызов штатной рассадки только диагностикой, сохраняя оригинальное поведение.</summary>
/// <remarks>super вызывается ровно один раз, в том числе при неактивном моде или отказе Register.</remarks>
override void SetOfficersInCabin()
{
    super();
    if (!PersonalMods_IsModActive("OverrideExample"))
    {
        return;
    }
    aref state = PersonalMods_GetState("OverrideExample");
    if (state is nullptr)
    {
        return;
    }
    state.callCount = state.callCount$int(0) + 1;
    Trace("[OverrideExample] SUPER_RETURN calls=" + state.callCount);
}
