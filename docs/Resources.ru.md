# Собственные ресурсы через CLML

[English](Resources.md)

Рабочий пример в src/manifest.h объявляет sampleData типа data. Файл лежит в assets/Resource/INI/personal_mods/ModTemplate/sample.json. Сборщик сохраняет виртуальный путь в dist. Register запрашивает его через PersonalMods_ResourcePath, читает LoadJsonFile и сохраняет только проверенный множитель в context.state. formatVersion должен быть 1, multiplier — больше 0 и не больше 10. Собственного парсера JSON или кеша ссылок моду не требуется.

## Все поддерживаемые типы

Для собственного ID MyMod соответствие такое:

| kind | Файл относительно репозитория | ResourcePath |
| --- | --- | --- |
| model | assets/Resource/models/object/MyMod/board.gm | object\MyMod\board, без .gm |
| model_config | assets/Resource/models/object/MyMod/board.json | Resource\models\object\MyMod\board.json |
| texture | assets/Resource/Textures/MyMod/board.dds | MyMod\board.dds |
| sound | assets/Resource/Sounds/MyMod/click.wav | MyMod\click.wav |
| data | assets/Resource/INI/personal_mods/MyMod/sample.json | Resource\INI\personal_mods\MyMod\sample.json |

Допустимые форматы: GM; JSON материала; DDS/TGA/TX; WAV/OGG/MP3/FLAC; файлы data с допустимым относительным путём. Для sound API объявляет ресурс и возвращает путь, но не предоставляет нового аудиопроигрывателя; поддержка конкретного кодека зависит от движка. Дальнейшие примеры — фрагменты интеграции **после добавления собственных файлов**, а не объявления несуществующих ресурсов текущего шаблона.

### Манифест ресурсного мода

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

DescribeResources — отдельная необязательная точка, загрузчик вызывает её сам. Допустимы только DeclareResource с тремя строковыми литералами. Условия, циклы, макросы вместо аргументов и конкатенация не поддерживаются общим упаковщиком. Нельзя объявлять эти файлы внутри обычного Describe или в Register.

### Загрузка собственной модели

```c
/// <summary>Загружает объявленную геометрию в принадлежащую вызывающему коду entity.</summary>
/// <param name="model">Живая модельная entity; её жизненным циклом управляет владелец.</param>
/// <returns>true после подтверждённой загрузки геометрии.</returns>
bool PM_MyMod_LoadBoard(ref model)
{
    return PersonalMods_LoadModel(model, "MyMod", "board");
}
```

Модельную entity можно создать через PersonalMods_CreateEntity, получить через PersonalMods_GetEntity и удалить через PersonalMods_ReleaseEntity, по примеру необязательной фабрики PM_ModTemplate_CreateModel. В основном Register она не вызывается. Добавление в слои отрисовки, размещение, масштаб и снятие из слоёв принадлежат конкретному игровому коду; одна загрузка GM ещё не делает объект видимым в мире. Не храните заимствованную entity между сессиями.

Если используется штатный dynamic object, PersonalMods_ApplyObjectModel("MyMod", "board", instance, loc, transform) получает его временную entity, загружает GM и возвращает трансформацию. Возвращаемый bool нужно проверять. Откат неудачной сборки, удаление своих dynamic objects и порядок очистки частей обеспечивает мод. Сам вызов не создаёт и не удаляет объект. Здесь не поставляется фиктивный prefab и не добавляется неизвестная геометрия в игру.

### Что делает JSON материала

model_config проверяет наличие и имя JSON, соответствующего объявленной GM. **Автоматического применения albedo_texture этот путь загрузки не гарантирует**: в парном тесте движка MSG_MODEL_LOAD_GEO сохранил обычный материал, а GM с прямой ссылкой на контрольную DDS показала её правильно. Сам LoadJsonFile работает; это отдельный вопрос применения конфигурации модели. Другие параметры и механизмы префабов требуют своей проверки.

Поэтому для предсказуемого результата внутренние ссылки GM должны вести на объявленные собственные текстуры MyMod/board.dds. Не рассчитывайте, что имя соседнего JSON автоматически перенаправит текстуры. Сборщик проверяет таблицу GM 5/6 и поля *_texture в JSON, требует объявленные собственные текстуры и соответствующую GM для model_config. Сборщик не переписывает ссылки за автора. Данные/текстуры штатной игры не включены в этот публичный проект.

## Жизненный цикл и ограничения

Объявления проверяются до загрузки module.c; отсутствующий файл блокирует мод. Объявление не загружает графику. ResourcePath разрешён в Register владельца и после успешной активации, но не в Describe, предпросмотре или после остановки. Ресурсные IDs локальны для владельца; ID и путь не дублируются внутри пакета. Используйте ASCII-имена и относительные пути без пустых сегментов, . и ..; для вида строк Storm нужен одиночный обратный слеш.

Overlay не является закрытой песочницей. Движок объединяет Program/Resource всех подключений в общее виртуальное дерево. Другой пакет с тем же путём может создать файловый конфликт ещё до скриптов CLML. Отключение мода не удаляет файлы overlay. Загрузчик не управляет отдельным кешем GPU или звука и не обещает горячей выгрузки сегментов.

Локализация не объявляется как runtime data: словари должны читаться уже в главном меню. Их общий механизм — localization/<language>.json и PersonalMods_Text; английский fallback предоставляет CLML.

Проверки сборщика подтверждают состав файлов; корректность отображения произвольной модели и воспроизведения звука проверяется в движке. После добавления настоящих файлов и игрового поведения проверьте соответствующий путь в Caribbean Legend 2.0.
