# Resource-only language overlay / Ресурсный языковой overlay

This example adds Spanish metadata for ModTemplate through a separate overlay. Missing keys fall back to the main mod's English dictionary. It does not change the game language; the active game's language must be spanish. The overlay contains no manifest.h/module.c and is not a runnable CLML mod.

Contents folder for this separate Workshop item is **payload**: it contains Resource directly. For a local test with the game closed, copy payload/Resource into overlay_ModTemplateSpanish under the game root and add overlay_ModTemplateSpanish to overlays.txt. Keep ModTemplate and CLML installed. Do not use this example to replace a dictionary already supplied by another overlay at the same virtual path. Restart after mounting a new overlay. The main ModTemplate builder excludes this example.

Пример добавляет испанские метаданные ModTemplate отдельным overlay. Отсутствующие ключи берутся из английского словаря основного мода. Язык игры он не меняет: текущим должен быть spanish. Скриптов manifest.h/module.c нет, это не исполняемый мод CLML.

Contents folder отдельного предмета Workshop — **payload**, непосредственно содержащий Resource. Для локальной проверки при закрытой игре скопируйте payload/Resource в overlay_ModTemplateSpanish в корне игры и добавьте overlay_ModTemplateSpanish в overlays.txt. ModTemplate и CLML должны оставаться установленными. Не дублируйте словарь, уже поставляемый другим overlay по тому же виртуальному пути. После подключения нужен перезапуск. Основной сборщик ModTemplate этот пример не включает.
