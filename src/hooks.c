/// <summary>Вычисляет ответ через именованный hook без доступа к игровому миру.</summary>
/// <param name="request">Вход value и выход result; handled устанавливается только после вычисления.</param>
/// <remarks>Один hook имеет одного владельца. Он не подключается автоматически к произвольной игровой функции.</remarks>
void PM_ModTemplate_OnCalculate(ref request)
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
    request.result = request.value$float(0.0) * state.resourceMultiplier$float(1.0);
    request.handled = true;
}

/// <summary>Принимает Notify с пустым контекстом и увеличивает временный счётчик.</summary>
/// <param name="request">Контекст уведомления; его результат отправитель не использует.</param>
void PM_ModTemplate_OnNotice(ref request)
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
    state.notificationCount = state.notificationCount$int(0) + 1;
    request.handled = true;
}
