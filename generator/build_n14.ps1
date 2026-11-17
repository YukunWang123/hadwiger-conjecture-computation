param([switch]$Activate)
& (Join-Path $PSScriptRoot 'build.ps1') -Profile n14 -Activate:$Activate
