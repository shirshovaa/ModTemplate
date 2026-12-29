// Этот отдельный учебный пакет не входит в основную сборку ModTemplate.

/// <summary>Объявляет единственный проверенный перехват штатной рассадки офицеров.</summary>
/// <remarks>Повторное объявление SetOfficersInCabin другим включённым пакетом создаёт конфликт переопределений.</remarks>
void PM_OverrideExample_Describe()
{
    PersonalMods_SetMetadata(PersonalMods_Text("OverrideExample", "DisplayName"), PersonalMods_Text("OverrideExample", "Description"), "1.0.0", 4);
    PersonalMods_DeclareOverride("SetOfficersInCabin");
}
