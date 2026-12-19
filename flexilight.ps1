# FlexiLight release helper for Windows PowerShell
$ErrorActionPreference = 'Stop'
$EnvironmentName = 'seeed_xiao_esp32s3'
$MonitorBaud = 115200

function Find-PlatformIo {
    $command = Get-Command pio -ErrorAction SilentlyContinue
    if ($command) { return $command.Source }

    $command = Get-Command platformio -ErrorAction SilentlyContinue
    if ($command) { return $command.Source }

    $candidates = @(
        (Join-Path $env:USERPROFILE '.platformio\penv\Scripts\pio.exe'),
        (Join-Path $env:USERPROFILE '.platformio\penv\Scripts\platformio.exe')
    )
    foreach ($candidate in $candidates) {
        if (Test-Path -LiteralPath $candidate) { return $candidate }
    }
    throw 'PlatformIO CLI not found. Install PlatformIO or add pio to PATH.'
}

function Get-AvailablePorts {
    $ports = @()
    try {
        $ports = @(Get-CimInstance Win32_SerialPort -ErrorAction Stop | ForEach-Object {
            [pscustomobject]@{ Port = $_.DeviceID; Detail = $_.Name }
        })
    } catch {
        $ports = @()
    }
    if (-not $ports.Count) {
        $ports = @([System.IO.Ports.SerialPort]::GetPortNames() | ForEach-Object {
            [pscustomobject]@{ Port = $_; Detail = 'Serial port (description unavailable)' }
        })
    }
    return @($ports | Sort-Object Port -Unique)
}

function Select-Port {
    $ports = @(Get-AvailablePorts)
    if (-not $ports.Count) {
        Write-Warning 'No serial ports detected.'
        return $null
    }
    Write-Host ''
    Write-Host 'Available serial ports:'
    for ($i = 0; $i -lt $ports.Count; $i++) {
        Write-Host ('  [{0}] {1}  {2}' -f ($i + 1), $ports[$i].Port, $ports[$i].Detail)
    }
    $choice = Read-Host 'Select port number or COM name (Enter to cancel)'
    if ([string]::IsNullOrWhiteSpace($choice)) { return $null }
    $namedPort = @($ports | Where-Object { $_.Port -ieq $choice })
    if ($namedPort.Count -eq 1) { return $namedPort[0].Port }
    $number = 0
    if (-not [int]::TryParse($choice, [ref]$number) -or $number -lt 1 -or $number -gt $ports.Count) {
        Write-Warning 'Invalid port selection.'
        return $null
    }
    return $ports[$number - 1].Port
}

function Invoke-Pio {
    param([string[]]$Arguments)
    Push-Location $PSScriptRoot
    try {
        & $script:PioCommand @Arguments
        if ($LASTEXITCODE -ne 0) { throw "PlatformIO exited with code $LASTEXITCODE." }
    } finally {
        Pop-Location
    }
}

function Invoke-Build {
    Invoke-Pio @('run', '-e', $script:EnvironmentName)
}

function Invoke-Upload {
    param([string]$Port)
    Invoke-Pio @('run', '-e', $script:EnvironmentName, '-t', 'upload', '--upload-port', $Port)
}

function Invoke-Monitor {
    param([string]$Port)
    Push-Location $PSScriptRoot
    try {
        & $script:PioCommand 'device' 'monitor' '--port' $Port '--baud' "$script:MonitorBaud"
        if ($LASTEXITCODE -ne 0) { Write-Warning "Monitor exited with code $LASTEXITCODE." }
    } finally {
        Pop-Location
    }
}

function Invoke-FullErase {
    param([string]$Port)
    Write-Host ''
    Write-Host "Identifying chip on $Port (non-destructive)..."
    Push-Location $PSScriptRoot
    try {
        $probeLines = @(& $script:PioCommand 'pkg' 'exec' '-p' 'tool-esptoolpy' '--' 'esptool.py' '--port' $Port 'chip_id' 2>&1)
        $probeExit = $LASTEXITCODE
    } finally {
        Pop-Location
    }
    $probeText = ($probeLines | ForEach-Object { $_.ToString() }) -join [Environment]::NewLine
    Write-Host $probeText
    if ($probeExit -ne 0 -or $probeText -notmatch 'ESP32-S3') {
        throw 'ESP32-S3 identification failed; flash was not erased.'
    }

    Write-Warning 'Full erase deletes WiFi credentials and all saved FlexiLight settings.'
    Write-Host "Target: $Port / ESP32-S3"
    $confirmation = Read-Host 'Type ERASE exactly to erase the complete flash'
    if ($confirmation -cne 'ERASE') {
        Write-Host 'Erase cancelled.'
        return
    }

    Push-Location $PSScriptRoot
    try {
        & $script:PioCommand 'pkg' 'exec' '-p' 'tool-esptoolpy' '--' 'esptool.py' '--port' $Port 'erase_flash'
        if ($LASTEXITCODE -ne 0) { throw "esptool exited with code $LASTEXITCODE." }
    } finally {
        Pop-Location
    }
}

try {
    $script:PioCommand = Find-PlatformIo
} catch {
    Write-Error $_
    exit 1
}

while ($true) {
    Write-Host ''
    Write-Host '----------------------------------------'
    Write-Host 'FlexiLight - Seeed Studio XIAO ESP32-S3'
    Write-Host "PlatformIO: $script:PioCommand"
    Write-Host ''
    Write-Host '1. Build firmware'
    Write-Host '2. Flash existing build'
    Write-Host '3. Build and flash'
    Write-Host "4. Serial monitor ($script:MonitorBaud baud)"
    Write-Host '5. Full flash erase / factory reset'
    Write-Host '6. Exit'
    $action = Read-Host 'Select action'
    try {
        switch ($action) {
            '1' { Invoke-Build }
            '2' {
                $port = Select-Port
                if ($port) { Invoke-Upload $port }
            }
            '3' {
                Invoke-Build
                $port = Select-Port
                if ($port) { Invoke-Upload $port }
            }
            '4' {
                $port = Select-Port
                if ($port) { Invoke-Monitor $port }
            }
            '5' {
                $port = Select-Port
                if ($port) { Invoke-FullErase $port }
            }
            '6' { return }
            default { Write-Warning 'Choose a menu item from 1 to 6.' }
        }
    } catch {
        Write-Host ("Error: {0}" -f $_) -ForegroundColor Red
    }
    if ($action -ne '6') { [void](Read-Host 'Press Enter to return to the menu') }
}
