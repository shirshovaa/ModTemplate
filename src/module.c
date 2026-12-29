// Эти константы принадлежат только сегменту реализации.
#define PM_MOD_TEMPLATE_ID "ModTemplate"
#define PM_MOD_TEMPLATE_MODEL "PreviewModel"
#define PM_MOD_TEMPLATE_EVENT "PM_ModTemplate_RefreshEvent"
#define PM_MOD_TEMPLATE_HOOK "ModTemplate_Calculate"
#define PM_MOD_TEMPLATE_NOTICE "ModTemplate_Notice"
#define PM_MOD_TEMPLATE_DELAY 1000

#include "personal_mods\ModTemplate\resources.c"
#include "personal_mods\ModTemplate\hooks.c"
#include "personal_mods\ModTemplate\events.c"

/// <summary>Подготавливает временное состояние и объявляет принадлежащие моду обработчики.</summary>
/// <param name="context">Контекст загрузчика, включая settings, state и получателя error.</param>
/// <returns>true после полной подготовки; false приводит к Dispose частичного старта.</returns>
/// <remarks>Не создаёт игровой мир, модели или таймер при регистрации. События подключает CLML после успеха.</remarks>
bool PM_ModTemplate_Register(ref context)
{
    ClearPostEventsForEvent(PM_MOD_TEMPLATE_EVENT);
    // context.settings уже содержит снимок; этот вызов показывает получение независимой копии API.
    object values;
    if (!PersonalMods_ReadSettings(PM_MOD_TEMPLATE_ID, &values))
    {
        context.error = "Cannot read the validated settings snapshot";
        return false;
    }
    CopyAttributes(touchattr(context.state.settings), &values);
    context.state.refreshCount = 0;
    context.state.locationCount = 0;
    context.state.notificationCount = 0;
    if (!PM_ModTemplate_LoadData(context))
    {
        return false;
    }
    PersonalMods_RegisterHook(PM_MOD_TEMPLATE_HOOK, "PM_ModTemplate_OnCalculate");
    PersonalMods_RegisterHook(PM_MOD_TEMPLATE_NOTICE, "PM_ModTemplate_OnNotice");
    if (context.error$string("") != "")
    {
        return false;
    }
    if (!PM_ModTemplate_RegisterEvents())
    {
        context.error = "Cannot declare the managed mod events";
        return false;
    }
    Trace("[ModTemplate] REGISTERED");
    return true;
}

/// <summary>Отменяет собственные отложенные действия и освобождает временные данные.</summary>
/// <param name="context">Завершаемый экземпляр с reason и isPartialStart.</param>
/// <remarks>Переносит частичный старт. Управляемые подписки и hooks снимает загрузчик.</remarks>
void PM_ModTemplate_Dispose(ref context)
{
    ClearPostEventsForEvent(PM_MOD_TEMPLATE_EVENT);
    // Основной шаблон модель не создаёт; вызов симметричен необязательному CreateModel.
    if (!PersonalMods_ReleaseEntity(PM_MOD_TEMPLATE_ID, PM_MOD_TEMPLATE_MODEL))
    {
        context.cleanupError = "Cannot release the owned model entity";
    }
    Trace("[ModTemplate] DISPOSE reason=" + context.reason);
    DeleteAttribute(context, "state");
}
