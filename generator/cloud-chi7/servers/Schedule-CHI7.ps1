#requires -Version 5.1
[CmdletBinding()]
param(
    [int]$First=0, [int]$Last=16383, [int]$Parallel=50,
    [int]$PollSeconds=2, [int]$RetrySeconds=30,
    [string]$ExePath='', [string]$RunDirectory='',
    [switch]$Worker, [int]$Shard=-1
)
$ErrorActionPreference='Stop'
if (-not $RunDirectory) { $RunDirectory=(Get-Location).Path }
$Root=[IO.Path]::GetFullPath($RunDirectory)
if (-not $ExePath) { $ExePath=Join-Path $Root 'Hadwiger_Gencrit_CHI7.exe' }
$Exe=(Resolve-Path -LiteralPath $ExePath).Path
$Script=$PSCommandPath
$StateDir=Join-Path $Root '.chi7-state'
New-Item -ItemType Directory -Path $StateDir -Force | Out-Null
function Paths([int]$Number) {
    $stem='G14_CHI7_{0:D5}-of-32768' -f $Number
    return @{
        Graph=(Join-Path $Root "$stem.g6"); Log=(Join-Path $Root "$stem.log")
        Stdout=(Join-Path $Root "$stem.stdout.txt")
        Runner=(Join-Path $Root "$stem.runner.log"); Error=(Join-Path $Root "$stem.runner-error.log")
        Worker=(Join-Path $StateDir "$Number.worker.json")
        Child=(Join-Path $StateDir "$Number.child.json")
        Result=(Join-Path $StateDir "$Number.result.json")
    }
}
function Write-Json($Value,[string]$Path) {
    $temp="$Path.$([guid]::NewGuid().ToString('N')).tmp"
    [IO.File]::WriteAllText($temp,($Value|ConvertTo-Json -Depth 8),(New-Object Text.UTF8Encoding($true)))
    if ([IO.File]::Exists($Path)) { [IO.File]::Replace($temp,$Path,"$Path.bak") }
    else { [IO.File]::Move($temp,$Path) }
}
function Read-Json([string]$Path) {
    if (-not [IO.File]::Exists($Path)) { return $null }
    try { return Get-Content -LiteralPath $Path -Raw | ConvertFrom-Json } catch { return $null }
}
function Process-Record($Process) {
    return @{ PID=$Process.Id; StartTicks=$Process.StartTime.ToUniversalTime().Ticks.ToString() }
}
function Is-Alive($Record) {
    if (-not $Record) { return $false }
    try {
        $process=Get-Process -Id ([int]$Record.PID) -ErrorAction Stop
        return $process.StartTime.ToUniversalTime().Ticks.ToString() -eq [string]$Record.StartTicks
    } catch { return $false }
}
function Graph-Count([int]$Number) {
    $p=Paths $Number
    if (-not [IO.File]::Exists($p.Log) -or -not [IO.File]::Exists($p.Graph)) { return $null }
    $tail=Get-Content -LiteralPath $p.Log -Tail 40
    $match=[regex]::Match(($tail -join "`n"),'(?m)^>Z\s+(\d+)\s+graphs generated')
    if (-not $match.Success) { return $null }
    [long]$count=$match.Groups[1].Value
    [long]$length=(Get-Item -LiteralPath $p.Graph).Length
    if ($count -eq 0) { if ($length -eq 0) { return $count }; return $null }
    if ($length -ne 18*$count -and $length -ne 19*$count) { return $null }
    $stream=[IO.File]::Open($p.Graph,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::ReadWrite)
    try { [void]$stream.Seek(-1,[IO.SeekOrigin]::End); if ($stream.ReadByte() -ne 10) { return $null } }
    finally { $stream.Dispose() }
    return $count
}
if ($Worker) {
    if ($Shard -lt 0 -or $Shard -ge 32768) { throw 'Invalid shard.' }
    $p=Paths $Shard
    Write-Json (Process-Record (Get-Process -Id $PID)) $p.Worker
    $started=(Get-Date).ToString('o'); $exitCode=-1; $message=''
    try {
        $arguments='--crit -k -c -d2 -D6 14 36:40 {0}/32768 "{1}"' -f $Shard,$p.Graph
        $child=Start-Process -FilePath $Exe -ArgumentList $arguments -WorkingDirectory $Root -WindowStyle Hidden -RedirectStandardError $p.Log -RedirectStandardOutput $p.Stdout -PassThru
        # Hold the native handle so ExitCode remains available after exit.
        $null=$child.Handle
        Write-Json (Process-Record $child) $p.Child
        $child.WaitForExit(); $child.Refresh(); $exitCode=$child.ExitCode
        if ($null -eq $exitCode) { throw 'Child exit code unavailable.' }
    } catch { $exitCode=-1; $message=$_.Exception.Message }
    Write-Json @{Shard=$Shard;Started=$started;Finished=(Get-Date).ToString('o');ExitCode=$exitCode;Error=$message} $p.Result
    exit
}
if ($First -lt 0 -or $Last -ge 32768 -or $First -gt $Last) { throw 'Invalid shard range.' }
if ($Parallel -lt 1 -or $PollSeconds -lt 1 -or $RetrySeconds -lt 1) { throw 'Invalid concurrency or interval.' }
try {
    $lock=[IO.File]::Open((Join-Path $StateDir 'scheduler.lock'),[IO.FileMode]::OpenOrCreate,[IO.FileAccess]::ReadWrite,[IO.FileShare]::None)
} catch { throw 'Another scheduler is using this directory.' }
try {
    $help=(& $Exe --help 2>&1 | Out-String)
    if ($LASTEXITCODE -ne 0 -or $help -notmatch '--crit' -or $help -notmatch 'edge-7-critical') { throw 'EXE help does not identify edge-7-critical --crit.' }
    $hashStream=[IO.File]::OpenRead($Exe); $hasher=[Security.Cryptography.SHA256]::Create()
    try { $sha=[BitConverter]::ToString($hasher.ComputeHash($hashStream)).Replace('-','') } finally { $hashStream.Dispose(); $hasher.Dispose() }
    $profilePath=Join-Path $StateDir 'profile.json'; $oldProfile=Read-Json $profilePath
    if ([IO.File]::Exists($profilePath) -and -not $oldProfile) { throw 'Unreadable profile.json.' }
    if ($oldProfile) {
        if ($oldProfile.SHA256 -ne $sha -or [int]$oldProfile.First -ne $First -or [int]$oldProfile.Last -ne $Last -or [int]$oldProfile.Modulus -ne 32768) { throw 'EXE or range differs from saved profile.' }
    } else {
        Write-Json @{SHA256=$sha;Exe=$Exe;First=$First;Last=$Last;Modulus=32768;Arguments='--crit -k -c -d2 -D6 14 36:40'} $profilePath
    }
    $pending=New-Object 'System.Collections.Generic.SortedSet[int]'
    $active=@{}; $readyAfter=@{}; $completed=0
    $powerShellExe=Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
    # Recover a worker whose parent died between Start-Process and registration.
    $commandWorkers=@(Get-CimInstance Win32_Process -Filter "Name='powershell.exe'" | Where-Object {
        $_.CommandLine -and $_.CommandLine -match '(?i)-Worker(?:\s|$)' -and $_.CommandLine.Contains('"'+$Script+'"') -and $_.CommandLine.Contains('"'+$Root+'"')
    })
    foreach ($number in $First..$Last) {
        $p=Paths $number; $w=Read-Json $p.Worker; $c=Read-Json $p.Child
        foreach ($candidate in $commandWorkers) {
            $m=[regex]::Match($candidate.CommandLine,'(?i)-Shard\s+(\d+)(?:\s|$)')
            if ($m.Success -and [int]$m.Groups[1].Value -eq $number) {
                $proc=Get-Process -Id $candidate.ProcessId -ErrorAction SilentlyContinue
                if ($proc) { $w=Process-Record $proc }
            }
        }
        if ((Is-Alive $w) -or (Is-Alive $c)) { $active[$number]=@{Worker=$w;Child=$c}; continue }
        $result=Read-Json $p.Result; $count=Graph-Count $number
        if ($result -and [int]$result.ExitCode -eq 0 -and $null -ne $count) { $completed++ }
        else {
            [void]$pending.Add($number)
            if ([IO.File]::Exists($p.Log) -or [IO.File]::Exists($p.Worker) -or [IO.File]::Exists($p.Result)) { Write-Host "Recovered unfinished/failed shard: $number/32768" }
        }
    }
    function Show-Running {
        $rows=foreach ($number in @($active.Keys|Sort-Object)) {
            $p=Paths $number; $c=Read-Json $p.Child; $w=$active[$number].Worker
            [pscustomobject]@{Shard="$number/32768";EXE_PID=$(if(Is-Alive $c){$c.PID}else{'Starting/finishing'});Worker_PID=$(if(Is-Alive $w){$w.PID}else{'-'});Output=[IO.Path]::GetFileName($p.Graph)}
        }
        Write-Host ("`n[{0}] Running={1}; Pending={2}; Completed={3}" -f (Get-Date -Format 'yyyy-MM-dd HH:mm:ss'),$active.Count,$pending.Count,$completed)
        $rows|Format-Table -AutoSize|Out-Host
    }
    function Archive-Attempt([int]$Number) {
        $p=Paths $Number; $existing=@($p.Values|Where-Object {[IO.File]::Exists($_)})
        if ($existing.Count -eq 0) { return }
        $folder=Join-Path $Root ('.attempts\{0}\{1}-{2}' -f $Number,(Get-Date -Format 'yyyyMMdd-HHmmss'),[guid]::NewGuid().ToString('N').Substring(0,8))
        New-Item -ItemType Directory -Path $folder -Force|Out-Null
        foreach ($file in $existing) { Move-Item -LiteralPath $file -Destination $folder }
    }
    Write-Host "Range: $First..$Last / 32768; concurrency: $Parallel"; Show-Running
    while ($pending.Count -gt 0 -or $active.Count -gt 0) {
        foreach ($number in @($active.Keys)) {
            $p=Paths $number; $w=Read-Json $p.Worker; $c=Read-Json $p.Child
            if (-not $w) { $w=$active[$number].Worker }; if (-not $c) { $c=$active[$number].Child }
            if ((Is-Alive $w) -or (Is-Alive $c)) { $active[$number]=@{Worker=$w;Child=$c}; continue }
            $active.Remove($number); $result=Read-Json $p.Result; $count=Graph-Count $number
            if ($result -and [int]$result.ExitCode -eq 0 -and $null -ne $count) { $completed++; Write-Host "Completed $number/32768; graphs=$count" }
            else { [void]$pending.Add($number);$readyAfter[$number]=(Get-Date).AddSeconds($RetrySeconds);Write-Warning "Failed/interrupted $number/32768; retry queued." }
        }
        while ($active.Count -lt $Parallel -and $pending.Count -gt 0) {
            $next=$null
            foreach ($number in $pending) { if(-not $readyAfter.ContainsKey($number) -or (Get-Date) -ge $readyAfter[$number]){$next=$number;break} }
            if ($null -eq $next) { break }
            Archive-Attempt $next; $p=Paths $next; $proc=$null
            $arguments=('-NoProfile -ExecutionPolicy Bypass -File "{0}" -Worker -Shard {1} -RunDirectory "{2}" -ExePath "{3}"' -f $Script,$next,$Root,$Exe)
            try {
                $proc=Start-Process -FilePath $powerShellExe -ArgumentList $arguments -WorkingDirectory $Root -WindowStyle Hidden -RedirectStandardOutput $p.Runner -RedirectStandardError $p.Error -PassThru
                # Worker alone owns worker.json; concurrent parent writes are avoided.
                $record=Process-Record $proc
                $active[$next]=@{Worker=$record;Child=$null};[void]$pending.Remove($next);$readyAfter.Remove($next)
                Write-Host "Started $next/32768";Show-Running
            } catch {
                if ($proc -and -not $proc.HasExited) { $active[$next]=@{Worker=(Process-Record $proc);Child=$null};[void]$pending.Remove($next);throw }
                $readyAfter[$next]=(Get-Date).AddSeconds($RetrySeconds);Write-Warning "Launch failed for $next : $_"
            }
        }
        Write-Json @{Updated=(Get-Date).ToString('o');First=$First;Last=$Last;Running=$active.Count;Pending=$pending.Count;Completed=$completed;ActiveShards=@($active.Keys|Sort-Object)} (Join-Path $StateDir 'status.json')
        if ($pending.Count -gt 0 -or $active.Count -gt 0) { Start-Sleep -Seconds $PollSeconds }
    }
    Write-Host "All $completed assigned shards completed."
} finally { $lock.Dispose() }



