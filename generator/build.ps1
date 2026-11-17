param(
    [ValidateSet('n14')][string]$Profile='n14',
    [ValidateSet('Debug','Release')][string]$Configuration='Release',
    [switch]$Activate
)
$ErrorActionPreference='Stop'
$locator=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$installation=& $locator -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if(-not $installation){throw 'Visual Studio 2022 C++ tools are required.'}
$builder=Join-Path $installation 'MSBuild\Current\Bin\MSBuild.exe'
& $builder (Join-Path $PSScriptRoot 'Hadwiger_Gencrit.vcxproj') /m /t:Rebuild /nologo /v:minimal "/p:Configuration=$Configuration" /p:Platform=x64 "/p:BuildProfile=$Profile"
if($LASTEXITCODE -ne 0){throw "Build failed: $LASTEXITCODE"}
if($Activate){
    if($Configuration -ne 'Release'){throw 'Only Release builds can be activated.'}
    & (Join-Path $PSScriptRoot 'switch_profile.ps1') -Profile $Profile
}
