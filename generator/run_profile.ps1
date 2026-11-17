param(
    [ValidateSet('n14')][string]$Profile='n14',
    [switch]$Crit,
    [string]$Shard='',
    [Parameter(Mandatory=$true)][string]$Output
)
$ErrorActionPreference='Stop'
$cfg=Get-Content -LiteralPath (Join-Path $PSScriptRoot "profiles\$Profile.json") -Raw | ConvertFrom-Json
$exe=Join-Path $PSScriptRoot "bin\$Profile\Hadwiger_Gencrit_$Profile.exe"
if(-not(Test-Path -LiteralPath $exe)){throw "Build first: .\build.ps1 -Profile $Profile"}
$help=(& $exe --help) -join "`n"
if($LASTEXITCODE -ne 0 -or $help -notmatch "edge-$($cfg.target_chi)-critical" -or $help -notmatch "independent $($cfg.independent_limit)-sets") {throw 'Executable/profile mismatch; rebuild.'}
$nativeArgs=@()
if($Crit){$nativeArgs+='--crit'}
$nativeArgs+=@($cfg.native_arguments)
if($Shard){
    if($Shard -notmatch '^(\d+)/(\d+)$' -or [long]$Matches[2] -le 0 -or [long]$Matches[1] -ge [long]$Matches[2]){throw 'Shard must be i/m with 0<=i<m.'}
    $nativeArgs+=$Shard
}
$nativeArgs+=$Output
& $exe @nativeArgs
if($LASTEXITCODE -ne 0){throw "Generation failed: $LASTEXITCODE"}
