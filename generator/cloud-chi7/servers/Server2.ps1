#requires -Version 5.1
$ErrorActionPreference='Stop'
& (Join-Path $PSScriptRoot 'Schedule-CHI7.ps1') -First 16384 -Last 32767 -Parallel 50

