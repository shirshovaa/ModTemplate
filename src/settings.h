// Ключи и ID режимов — стабильные данные; переводятся только подписи.
// Значения default и ограничения чисел задаются строками с десятичной точкой.

/// <summary>Объявляет все шесть поддерживаемых типов настроек и их ограничения.</summary>
void PM_ModTemplate_DescribeSettings()
{
    string group = PersonalMods_Text("ModTemplate", "GroupDiagnostics");
    PersonalMods_DeclareSetting("IsDiagnosticsEnabled", "bool", PersonalMods_Text("ModTemplate", "DiagnosticsTitle"), PersonalMods_Text("ModTemplate", "DiagnosticsHelp"), "1");
    PersonalMods_SetSettingPresentation("IsDiagnosticsEnabled", group, 256);

    PersonalMods_DeclareSetting("Mode", "enum", PersonalMods_Text("ModTemplate", "ModeTitle"), PersonalMods_Text("ModTemplate", "ModeHelp"), "Normal");
    PersonalMods_DeclareSettingChoice("Mode", "Normal", PersonalMods_Text("ModTemplate", "ModeNormal"));
    PersonalMods_DeclareSettingChoice("Mode", "Verbose", PersonalMods_Text("ModTemplate", "ModeVerbose"));
    PersonalMods_DeclareSettingChoice("Mode", "Compact", PersonalMods_Text("ModTemplate", "ModeCompact"));
    PersonalMods_SetSettingPresentation("Mode", group, 256);

    group = PersonalMods_Text("ModTemplate", "GroupValues");
    PersonalMods_DeclareSetting("Caption", "text", PersonalMods_Text("ModTemplate", "CaptionTitle"), PersonalMods_Text("ModTemplate", "CaptionHelp"), "");
    PersonalMods_SetSettingPresentation("Caption", group, 80);

    PersonalMods_DeclareSetting("Count", "int", PersonalMods_Text("ModTemplate", "CountTitle"), PersonalMods_Text("ModTemplate", "CountHelp"), "3");
    PersonalMods_SetSettingLimits("Count", "1", "10", "1");
    PersonalMods_SetSettingPresentation("Count", group, 256);

    PersonalMods_DeclareSetting("Gain", "float", PersonalMods_Text("ModTemplate", "GainTitle"), PersonalMods_Text("ModTemplate", "GainHelp"), "1.5");
    PersonalMods_SetSettingLimits("Gain", "-5", "5", "0.1");
    PersonalMods_SetSettingPresentation("Gain", group, 256);

    PersonalMods_DeclareSetting("Scale", "range", PersonalMods_Text("ModTemplate", "ScaleTitle"), PersonalMods_Text("ModTemplate", "ScaleHelp"), "0.75");
    PersonalMods_SetSettingLimits("Scale", "0.25", "1.25", "0.05");
    PersonalMods_SetSettingPresentation("Scale", group, 256);
}
