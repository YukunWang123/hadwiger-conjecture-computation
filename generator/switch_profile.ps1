param([ValidateSet('n14')][string]$Profile='n14')
$ErrorActionPreference='Stop'
$source=Join-Path $PSScriptRoot "bin\$Profile\Hadwiger_Gencrit_$Profile.exe"
if(-not (Test-Path -LiteralPath $source)){
    & (Join-Path $PSScriptRoot 'build.ps1') -Profile $Profile
}
$cfg=Get-Content -LiteralPath (Join-Path $PSScriptRoot "profiles\$Profile.json") -Raw | ConvertFrom-Json
$help=(& $source --help) -join "`n"
if($LASTEXITCODE -ne 0 -or $help -notmatch "edge-$($cfg.target_chi)-critical" -or $help -notmatch "independent $($cfg.independent_limit)-sets"){
    throw 'Executable does not match profile. Rebuild this profile before switching.'
}
$target=Join-Path $PSScriptRoot 'bin\x64\Release\Hadwiger_Gencrit.exe'
New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
Copy-Item -LiteralPath $source -Destination $target -Force
$record=[ordered]@{profile=$Profile;target_chi=$cfg.target_chi;independent_limit=$cfg.independent_limit;executable=$target;sha256=(Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash;activated_at=(Get-Date -Format o)}
$record | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $PSScriptRoot 'active-profile.json') -Encoding UTF8
Write-Host "Active profile: $Profile (chi=$($cfg.target_chi), Independent$($cfg.independent_limit))"
Write-Host $target
