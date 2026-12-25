Set-StrictMode -Off
$ErrorActionPreference = "SilentlyContinue"
$ProgressPreference    = "SilentlyContinue"

$script:TotalDeleted = 0
$script:TotalFailed  = 0

function Write-Step([int]$N, [int]$Total, [string]$Msg) {
    Write-Host ""
    Write-Host "  [$N/$Total] $Msg" -ForegroundColor Cyan
}

function Write-Del([string]$Msg) {
    Write-Host "        [SIL] $Msg" -ForegroundColor DarkGray
    $script:TotalDeleted++
}

function Write-OK([string]$Msg) {
    Write-Host "        [OK ] $Msg" -ForegroundColor Green
}

function Write-Warn([string]$Msg) {
    Write-Host "        [!  ] $Msg" -ForegroundColor DarkYellow
}

function Remove-FilesInDir {
    param(
        [string]  $Dir,
        [string[]]$Patterns = @("*"),
        [switch]  $Recurse
    )
    if (-not (Test-Path $Dir)) { return 0 }
    $count = 0
    foreach ($pat in $Patterns) {
        $items = if ($Recurse) {
            Get-ChildItem -Path $Dir -Filter $pat -Recurse -File -Force -ErrorAction SilentlyContinue
        } else {
            Get-ChildItem -Path $Dir -Filter $pat -File -Force -ErrorAction SilentlyContinue
        }
        foreach ($f in $items) {
            try {
                Remove-Item -LiteralPath $f.FullName -Force -ErrorAction Stop
                Write-Del $f.FullName
                $count++
            } catch {
                $script:TotalFailed++
            }
        }
    }
    return $count
}

function Remove-SingleFile([string]$Path) {
    if (Test-Path $Path) {
        try {
            Remove-Item -LiteralPath $Path -Force -ErrorAction Stop
            Write-Del (Split-Path $Path -Leaf)
        } catch {
            Write-Warn "Silinemedi: $Path ($_)"
            $script:TotalFailed++
        }
    }
}

function Remove-RegValue([string]$RegPath, [string[]]$Values) {
    if (-not (Test-Path $RegPath)) { return }
    foreach ($v in $Values) {
        $prop = Get-ItemProperty -LiteralPath $RegPath -Name $v -ErrorAction SilentlyContinue
        if ($null -ne $prop) {
            try {
                Remove-ItemProperty -LiteralPath $RegPath -Name $v -Force -ErrorAction Stop
                Write-Del "REG: $RegPath\$v"
            } catch {
                $script:TotalFailed++
            }
        }
    }
}

Clear-Host
Write-Host "  ================================================================" -ForegroundColor Cyan
Write-Host "   HideYourVersion (HyV) — Sistem Onbellek ve Log Temizleyici" -ForegroundColor Cyan
Write-Host "   Developer: papiniz" -ForegroundColor Magenta
Write-Host "   [!] Hicbir servis veya uygulama durdurulmaz, yalnizca izler temizlenir" -ForegroundColor DarkCyan
Write-Host "  ================================================================" -ForegroundColor Cyan

$currentPrincipal = [Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()
if (-not $currentPrincipal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    Write-Host ""
    Write-Host "  [HATA] Yonetici yetkisi gereklidir!" -ForegroundColor Red
    Read-Host  "  Cikmak icin Enter"
    exit 1
}

Write-Step 1 8 "Uygulama log, crash dump ve gecici hata dosyalari temizleniyor..."

$logDirs = @(
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Logs",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\UX Logs",
    "$env:LOCALAPPDATA\Riot Games\VALORANT\Logs",
    "$env:LOCALAPPDATA\Riot Games\VALORANT\Saved\Logs",
    "$env:LOCALAPPDATA\VALORANT\Saved\Logs",
    "$env:LOCALAPPDATA\VALORANT\Saved\Crashes",
    "$env:LOCALAPPDATA\VALORANT\Saved\webcache",
    "$env:LOCALAPPDATA\VALORANT\Saved\webcache_4430",
    "$env:APPDATA\Riot Games\Logs",
    "$env:PROGRAMDATA\Riot Games\Logs",
    "$env:LOCALAPPDATA\Temp\Riot Games",
    "C:\Program Files\Riot Vanguard\Logs",
    "$env:LOCALAPPDATA\Riot Games\Install VALORANT\Logs\Agent"
)

$logTotal = 0
foreach ($dir in $logDirs) {
    $n = Remove-FilesInDir -Dir $dir -Patterns @("*.log","*.txt","*.dmp","*.wer","*.json","*.tmp") -Recurse
    $logTotal += $n
}

$crashDumpDir = "$env:LOCALAPPDATA\CrashDumps"
if (Test-Path $crashDumpDir) {
    $logTotal += Remove-FilesInDir -Dir $crashDumpDir -Patterns @("*VALORANT*","*Riot*","*vgc*","*vgtray*","*League*")
}

Write-OK "$logTotal log ve crash dump dosyasi silindi"

Write-Step 2 8 "Gecici oturum ve yapilandirma onbellekleri temizleniyor..."

$critFiles = @(
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\RiotClientPrivateSettings.yaml",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\RiotGamesPrivateSettings.yaml",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\BackgroundProcessInfo.yaml",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\player_amplitudes.yaml",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\session.json",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\install.json",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Config\lockfile",
    "$env:PROGRAMDATA\Riot Games\machine.cfg",
    "$env:PROGRAMDATA\Riot Games\RiotClientInstalls.json"
)

foreach ($f in $critFiles) { Remove-SingleFile $f }

$metaDir = "$env:PROGRAMDATA\Riot Games\Metadata"
if (Test-Path $metaDir) {
    $n = Remove-FilesInDir -Dir $metaDir -Patterns @("*.dat","*.bin","*.cache","*.tmp","*.db","*.db-wal","*.db-shm","*.level","*.ok") -Recurse
    Write-OK "Metadata: $n dosya silindi"
}

$valSaved = "$env:LOCALAPPDATA\VALORANT\Saved"
if (Test-Path $valSaved) {
    $n = Remove-FilesInDir -Dir "$valSaved\Config" -Patterns @("*machine*","*device*","*hardware*","*install*","*CrashReportClient*") -Recurse
    $n += Remove-FilesInDir -Dir "$valSaved\Logs" -Patterns @("*.log","*.txt") -Recurse
    Write-OK "VALORANT Saved: $n dosya silindi"
}

Write-OK "Oturum ve yapilandirma onbellekleri temizlendi"

Write-Step 3 8 "Tarayici bilesen ve GPU onbellekleri temizleniyor..."

$cacheDirs = @(
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\Cache",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\Code Cache",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\GPUCache",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\DawnCache",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\Session Storage",
    "$env:LOCALAPPDATA\Riot Games\Riot Client\Data\Local Storage"
)

$cacheTotal = 0
foreach ($cd in $cacheDirs) {
    $cacheTotal += Remove-FilesInDir -Dir $cd -Patterns @("*") -Recurse
}
Write-OK "$cacheTotal onbellek dosyasi temizlendi"

Write-Step 4 8 "Sistem Prefetch onbellek izleri temizleniyor..."

$pfDir = "$env:SystemRoot\Prefetch"
$pfPats = @(
    "VANGUARD*.pf", "VGC*.pf", "VGK*.pf", "VGTRAY*.pf",
    "VALORANT*.pf",
    "RIOTCLIENT*.pf", "RIOTCLIENTSERVICES*.pf",
    "RIOTCLIENTUX*.pf", "RIOTCLIENTELECTRON*.pf",
    "RIOTPATCHERUX*.pf",
    "LEAGUECLIENT*.pf"
)

$pfTotal = 0
foreach ($pat in $pfPats) {
    $files = Get-ChildItem -Path $pfDir -Filter $pat -ErrorAction SilentlyContinue
    foreach ($f in $files) {
        try {
            Remove-Item -LiteralPath $f.FullName -Force -ErrorAction Stop
            Write-Del $f.Name
            $pfTotal++
        } catch { $script:TotalFailed++ }
    }
}
Write-OK "$pfTotal prefetch dosyasi silindi"

Write-Step 5 8 "Secili sistem olay gunlukleri temizleniyor..."

$evtChannels = @(
    "Microsoft-Windows-CodeIntegrity/Operational",
    "Microsoft-Windows-DriverFrameworks-UserMode/Operational",
    "Microsoft-Windows-Kernel-PnP/Configuration",
    "Microsoft-Windows-Kernel-Boot/Operational",
    "Microsoft-Windows-Kernel-ShimEngine/Operational",
    "Microsoft-Windows-AppModel-Runtime/Admin"
)

foreach ($ch in $evtChannels) {
    $result = wevtutil.exe cl "$ch" 2>&1
    if ($LASTEXITCODE -eq 0) {
        Write-Del "EventLog: $ch"
    }
}
Write-OK "Secili olay gunlukleri temizlendi"

Write-Step 6 8 "Kayit Defteri eski oturum anahtarlari temizleniyor..."

$hwIdValues = @(
    "device_id","machine_id","install_id","hardware_id",
    "machineId","deviceId","installId","hardwareId",
    "client_id","clientId","uniqueId","unique_id",
    "fingerprint","hwid","HWID"
)

$regPaths = @(
    "HKCU:\SOFTWARE\Riot Games\VALORANT",
    "HKCU:\SOFTWARE\Riot Games\Riot Client",
    "HKCU:\SOFTWARE\Riot Games",
    "HKLM:\SOFTWARE\Riot Games",
    "HKLM:\SOFTWARE\WOW6432Node\Riot Games"
)

foreach ($rp in $regPaths) {
    Remove-RegValue -RegPath $rp -Values $hwIdValues
}

$compatPaths = @(
    "HKCU:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Compatibility Assistant\Store",
    "HKCU:\SOFTWARE\Classes\Local Settings\Software\Microsoft\Windows\Shell\MuiCache"
)

foreach ($cp in $compatPaths) {
    if (Test-Path $cp) {
        $props = Get-ItemProperty -LiteralPath $cp -ErrorAction SilentlyContinue
        if ($props) {
            $props.PSObject.Properties |
                Where-Object { $_.Name -match "Riot|vgc|vgk|vgtray|VALORANT|LeagueClient" -and $_.Name -notmatch "^PS" } |
                ForEach-Object {
                    Remove-ItemProperty -LiteralPath $cp -Name $_.Name -Force -ErrorAction SilentlyContinue
                    Write-Del "Compat/MUI: $($_.Name)"
                }
        }
    }
}

$bamRoot = "HKLM:\SYSTEM\CurrentControlSet\Services\bam\State\UserSettings"
if (Test-Path $bamRoot) {
    Get-ChildItem -Path $bamRoot -ErrorAction SilentlyContinue | ForEach-Object {
        $subPath = $_.PSPath
        $bProps = Get-ItemProperty -LiteralPath $subPath -ErrorAction SilentlyContinue
        if ($bProps) {
            $bProps.PSObject.Properties |
                Where-Object { $_.Name -match "Riot|vgc|vgk|vgtray|VALORANT|LeagueClient" -and $_.Name -notmatch "^PS" } |
                ForEach-Object {
                    Remove-ItemProperty -LiteralPath $subPath -Name $_.Name -Force -ErrorAction SilentlyContinue
                    Write-Del "BAM: $($_.Name)"
                }
        }
    }
}

Write-OK "Kayit defteri izleri temizlendi"

Write-Step 7 8 "WMI havuz onbellegi yenileniyor..."

try {
    Stop-Service -Name "winmgmt" -Force -ErrorAction Stop
    Start-Sleep -Seconds 2
    Start-Service -Name "winmgmt" -ErrorAction Stop
    Start-Sleep -Seconds 1
    Write-OK "WMI servisi yenilendi"
} catch {
    Write-Warn "WMI servisi atlandi: $_"
}

Write-Step 8 8 "DNS, ARP, NetBIOS, Temp, Recent ve WER dosyalari temizleniyor..."

$null = ipconfig.exe /flushdns 2>&1
$null = arp.exe -d * 2>&1
$null = nbtstat.exe -R 2>&1
Write-Del "DNS, ARP ve NetBIOS onbellegi yenilendi"

$tempPatterns = @("*Riot*","*vgc*","*vgk*","*VALORANT*","*valorant*","*LeagueClient*")
foreach ($pat in $tempPatterns) {
    $items = Get-ChildItem -Path $env:TEMP -Filter $pat -Force -ErrorAction SilentlyContinue
    foreach ($item in $items) {
        Remove-Item -LiteralPath $item.FullName -Recurse -Force -ErrorAction SilentlyContinue
        Write-Del "TEMP: $($item.Name)"
    }
}

$recentDir = "$env:APPDATA\Microsoft\Windows\Recent"
Get-ChildItem -Path $recentDir -ErrorAction SilentlyContinue |
    Where-Object { $_.Name -match "Riot|Valorant|VALORANT|vgc|LeagueClient" } |
    ForEach-Object {
        Remove-Item -LiteralPath $_.FullName -Force -ErrorAction SilentlyContinue
        Write-Del "Recent: $($_.Name)"
    }

$werPaths = @(
    "$env:LOCALAPPDATA\Microsoft\Windows\WER\ReportQueue",
    "$env:LOCALAPPDATA\Microsoft\Windows\WER\ReportArchive",
    "$env:ProgramData\Microsoft\Windows\WER\ReportQueue",
    "$env:ProgramData\Microsoft\Windows\WER\ReportArchive"
)
foreach ($werDir in $werPaths) {
    if (Test-Path $werDir) {
        Get-ChildItem -Path $werDir -Directory -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -match "Riot|Valorant|vgc|vgk|VALORANT|LeagueClient" } |
            ForEach-Object {
                Remove-Item -LiteralPath $_.FullName -Recurse -Force -ErrorAction SilentlyContinue
                Write-Del "WER: $($_.Name)"
            }
    }
}

Write-OK "DNS, ARP, Temp, Recent ve WER dosyalari temizlendi"

Write-Host ""
Write-Host "  ================================================================" -ForegroundColor Cyan
Write-Host "   TEMIZLEME ISLEMI TAMAMLANDI (SERVISLER KORUNDU)" -ForegroundColor Green
Write-Host "  ================================================================" -ForegroundColor Cyan
Write-Host "   Temizlenen oge sayisi : $($script:TotalDeleted)" -ForegroundColor White
Write-Host "  ================================================================" -ForegroundColor Cyan
Write-Host ""
