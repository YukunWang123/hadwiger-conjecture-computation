#requires -Version 5.1
$ErrorActionPreference='Stop'
& (Join-Path $PSScriptRoot 'Schedule-CHI7.ps1') -First 0 -Last 16383 -Parallel 50

