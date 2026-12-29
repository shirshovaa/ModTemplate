# Оболочка общего упаковщика CLML. Не копирует сборщик и не устанавливает мод.
[CmdletBinding()]
param(
    [string]$LoaderRoot = $env:CLML_SOURCE_ROOT,
    [string]$GameRoot,
    [ValidateSet('ModTemplate', 'OverrideExample')]
    [string]$Example = 'ModTemplate'
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
if (-not $LoaderRoot) {
    throw 'Specify -LoaderRoot or CLML_SOURCE_ROOT pointing to the CLML source repository.'
}
$projectRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
if ($Example -eq 'OverrideExample') {
    $projectRoot = Join-Path $projectRoot 'examples/OverrideExample'
}
$builder = Join-Path ([IO.Path]::GetFullPath($LoaderRoot)) 'tools/BuildModOverlay.py'
if (-not (Test-Path -LiteralPath $builder -PathType Leaf)) {
    throw "CLML source tools not found: $builder"
}
$buildArguments = @($builder, '--project', $projectRoot, '--mod-id', $Example)
if ($GameRoot) {
    $buildArguments += @('--game-root', $GameRoot)
}
& python @buildArguments
if ($LASTEXITCODE -ne 0) {
    throw "Overlay build failed: $Example"
}
