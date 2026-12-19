/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_strings.h
 *  Description: Centralized web interface translations
 *
 *  Copyright (c) 2026 fellpower
 *
 *  Licensed under the MIT License.
 *  See LICENSE file in the project root for full license information.
 *
 *  Project:
 *  https://github.com/fellpower/FlexiLight
 *
 * ================================================================
 */

#pragma once

#include <Arduino.h>


static const char WEB_TRANSLATIONS_JS[] PROGMEM =
R"rawliteral(

const I18N = {

    en: {

        /* ========================================================
           Navigation / Dashboard
           ======================================================== */

        dashboard:
            'Dashboard',

        navigation:
            'Main navigation',

        pageTitleDashboard:
            'FlexiLight — Dashboard',

        pageTitleLed:
            'FlexiLight — LED',

        pageTitleWifi:
            'FlexiLight — WiFi',

        pageTitleSystem:
            'FlexiLight — System',

        pageTitleDiagnostics:
            'FlexiLight — Diagnostics',

        pageTitleSettings:
            'FlexiLight — Settings',

        pageTitleCooling:
            'FlexiLight — Fans',

        ledPreview:
            'LED preview',

        led:
            'LED',

        wifi:
            'WiFi',

        system:
            'System',

        diagnostics:
            'Diagnostics',

        fans:
            'Fans',

        cooling:
            'Cooling',

        coolingStatus:
            'Cooling status',

        sensorCount:
            'Configured / reachable / detected',

        configuredSensors:
            'Configured sensors',

        availableSensors:
            'Available sensors',

        scanSensors:
            'Search sensors',

        sensorName:
            'Sensor name',

        defaultSensorName:
            'DS18B20',

        addSensor:
            'Add sensor',

        removeSensor:
            'Remove',

        saveSensor:
            'Save sensor',

        noConfiguredSensors:
            'No sensors configured. Detected sensors can be added below.',

        noAvailableSensors:
            'No unconfigured sensors detected.',

        sensorUnavailable:
            'Sensor unavailable',

        sensorScanFailed:
            'Sensor search could not be started.',

        sensorScanning:
            'Searching sensors…',

        sensorScanResults:
            'Search complete: {found} sensors found; {new} new.',

        sensorScanNoNew:
            'Search complete: {found} sensors found. No new sensors found.',

        sensorScanTimeout:
            'Sensor search timed out. Please try again.',

        sensorSaved:
            'Sensor settings saved.',

        sensorSaveFailed:
            'The sensor settings could not be saved.',

        sensorAdded:
            'Sensor added.',

        sensorAddFailed:
            'The sensor could not be added.',

        sensorRemoved:
            'Sensor removed.',

        sensorRemoveFailed:
            'The sensor could not be removed.',

        fanRequest:
            'PWM request',

        fanRequestWinner:
            'Determines shared fan output',

        temperature:
            'Temperature',

        sensorStatus:
            'Sensor status',

        sensorInitializing:
            'Initializing',

        sensorReady:
            'DS18B20 ready',

        sensorError:
            'DS18B20 error — fan set to 100% in automatic mode',

        sensorMissing:
            'No OneWire sensor detected — fan set to 100% in automatic mode',

        sensorInvalidFamily:
            'Unsupported OneWire sensor family — fan set to 100% in automatic mode',

        sensorInvalidCrc:
            'Invalid OneWire ROM checksum — fan set to 100% in automatic mode',

        sensorReadError:
            'Temperature read failed — fan set to 100% in automatic mode',

        ds18b20RomId:
            'DS18B20 ROM ID',

        fanPwmPin:
            'Fan PWM pin',

        ds18b20Pin:
            'DS18B20 data pin',

        romCrcStatus:
            'ROM CRC status',

        crcValid:
            'Valid',

        crcInvalid:
            'Invalid',

        crcUnavailable:
            'Unavailable',

        fanOutput:
            'Fan output',

        fanControl:
            'Fan control',

        coolingMode:
            'Control mode',

        automaticMode:
            'Auto',

        manualMode:
            'Manual',

        targetTemperature:
            'Target temperature',

        manualOutput:
            'Manual PWM output',

        minimumFanPower:
            'Minimum fan power',

        startTemperature:
            'Start temperature',

        fullLoadTemperature:
            'Full-load temperature',

        saveCoolingSettings:
            'Save cooling settings',

        coolingSaved:
            'Cooling settings saved.',

        coolingSaveFailed:
            'Could not save cooling settings.',

        fanPwmError:
            'Fan PWM could not be initialized.',

        invalidCoolingSettings:
            'Check the manual and minimum PWM percentages (0 to 100%).',

        productDescription:
            'RGB MACHINE STATUS LIGHTING FOR grblHAL',

        slogan:
            'See what’s running.',

        quickPreview:
            'Quick Preview',

        previewHint:
            'Preview a saved LED state for five seconds. The machine state is not changed.',

        requestFailed:
            'Request failed. Please try again.',

        invalidPins:
            'LED, UART RX, fan PWM and DS18B20 pins must all be different.',

        invalidUartBaud:
            'Select a supported UART baud rate.',

        hardwareCommunication:
            'Hardware & Communication',

        hardwareRestartHint:
            'Pin and baud rate changes take effect after a restart. All four hardware pins must be different.',

        ledConfiguration:
            'LED configuration',

        deviceInformation:
            'Device information',

        firmwareUpdate:
            'Firmware update',

        firmwareUpdateHelp:
            'Upload the FlexiLight XIAO ESP32-S3 OTA image. First-flash images cannot be installed here. Saved settings are preserved.',

        firmwareFile:
            'Firmware OTA image (.bin)',

        firmwareChooseFile:
            'Choose firmware file',

        firmwareInstall:
            'Install firmware',

        firmwareUpdateConfirm:
            'Install this firmware image and restart FlexiLight? The current settings will be kept.',

        firmwareConfirmTitle:
            'Install firmware?',

        firmwareConfirmMessage:
            'FlexiLight will install the selected OTA image and restart after the update succeeds. Saved settings will be retained.',

        cancel:
            'Cancel',

        firmwareUpdateProgress:
            'Upload progress',

        firmwareUpdateSuccess:
            'Firmware verified. FlexiLight is restarting.',

        firmwareUpdateFailed:
            'Firmware update failed. The installed firmware remains active.',

        firmwareImageInvalid:
            'This is not a valid FlexiLight firmware image.',

        firmwareFirstFlashRejected:
            'This is a first-flash image. Use USB flashing; web OTA accepts only the OTA image.',

        firmwareWrongChip:
            'This firmware is not for an ESP32-S3.',

        firmwareWrongProduct:
            'This firmware is not a FlexiLight XIAO ESP32-S3 OTA image.',

        firmwareNoOtaPartition:
            'No compatible OTA partition is available.',

        firmwareImageTooLarge:
            'The firmware image is larger than the available OTA partition.',

        firmwareUploadRequired:
            'Choose a firmware .bin file first.',

        firmwareUploading:
            'Uploading and validating firmware…',

        lastDisconnect:
            'Last disconnect',

        setupAccessPoint:
            'Setup access point',

        yes:
            'Yes',

        no:
            'No',

        machineStatus:
            'Machine status',

        currentState:
            'Current state',

        lastStatusReceived:
            'Last status received',

        connectionStatus:
            'Connection status',

        uartDiagnostics:
            'FlexiHAL UART',

        uartInitialized:
            'UART initialized',

        uartMode:
            'Mode',

        receiveOnly:
            'Receive only',

        uartRxPin:
            'UART RX pin',

        baudRate:
            'Baud rate',

        uartSource:
            'Status source',

        flexihalUart:
            'FlexiHAL UART',

        uartDiagnosticsNote:
            'UART input is captured passively before the status parser.',

        gpio4HardwareDiagnostics:
            'GPIO4 hardware state',

        uartHardwareState:
            'UART hardware check',

        gpio4LogicLevel:
            'GPIO4 sampled logic level',

        gpio4InputEnabled:
            'Input enabled',

        gpio4GpioOutputEnable:
            'GPIO-controlled output enable',

        gpio4EffectiveOutputEnable:
            'Effective output enable',

        gpio4MayDriveLine:
            'Can GPIO4 drive the line?',

        gpio4OutputMode:
            'Output mode',

        gpio4PullUp:
            'Pull-up',

        gpio4PullDown:
            'Pull-down',

        gpio4IoMuxFunction:
            'IO-MUX selection',

        gpio4MatrixInput:
            'UART1 RX matrix input',

        inverted:
            'inverted',

        gpio4MatrixOutput:
            'GPIO4 output matrix',

        signal:
            'Signal',

        rawRegisterValues:
            'Raw register values',

        gpio4DiagnosticNote:
            'A peripheral-controlled output enable is unknown and is treated as potentially active.',

        uart55Bytes:
            'Received 0x55 bytes',

        uart55Runs:
            '0x55 patterns (4+ consecutive bytes)',

        uart55LongestRun:
            'Longest consecutive 0x55 run',

        uartBreakErrors:
            'Break errors',

        uartBufferFullErrors:
            'RX buffer full events',

        uartFifoOverflowErrors:
            'RX FIFO overflow events',

        uartFrameErrors:
            'Frame errors',

        uartParityErrors:
            'Parity errors',

        verified:
            'Verified',

        failed:
            'Mismatch',

        unknown:
            'Unknown',

        enabled:
            'Enabled',

        disabled:
            'Disabled',

        yes:
            'Yes',

        no:
            'No',

        high:
            'HIGH',

        low:
            'LOW',

        pushPull:
            'Push-pull',

        openDrain:
            'Open-drain',

        uartBytesReceived:
            'Bytes received',

        uartBytesPerSecond:
            'Receive rate',

        uartValidStatuses:
            'Valid status messages',

        uartInvalidStatuses:
            'Invalid status messages',

        uartLastByte:
            'Last byte received',

        uartLastValidStatus:
            'Last valid status',

        uartLiveConsole:
            'UART live console',

        uartConsoleStart:
            'Start',

        uartConsoleStop:
            'Stop',

        uartConsoleClear:
            'Clear',

        uartConsoleAutoscroll:
            'Autoscroll',

        uartConsoleCopy:
            'Copy',

        uartConsoleDisplay:
            'Display format',

        uartConsoleStopped:
            'Console stopped',

        uartConsoleRunning:
            'Live capture active',

        requestFailedRetrying:
            'Temporary request error. Retrying…',

        uartConsoleDropped:
            'Older bytes were overwritten in the ring buffer',

        uartConsoleCopied:
            'Console copied',

        uartConsoleCopyFailed:
            'Could not copy console',

        setupApActive:
            'Active',

        setupApInactive:
            'Inactive',

        saveLanguage:
            'Save language',

        languageSaved:
            'Language saved.',

        restartConfirm:
            'Restart FlexiLight now?',

        settings:
            'Settings',

        machineState:
            'Machine Status',

        currentLedConfiguration:
            'Current LED Configuration',

        ledCount:
            'LED Count',

        brightness:
            'Brightness',

        wifiConnection:
            'WiFi Connection',

        status:
            'Status',

        ipAddress:
            'IP Address',

        connected:
            'Connected',

        disconnected:
            'Disconnected',

        waitingStatus:
            'Waiting for grblHAL status...',

        machineReady:
            'Machine ready',

        programRunning:
            'Program running',

        manualMovement:
            'Manual movement active',

        homingActive:
            'Homing cycle active',

        holdActive:
            'Machine hold active',

        doorActive:
            'Machine paused / door state',

        alarmCondition:
            'Alarm condition',

        toolActive:
            'Tool operation active',

        checkActive:
            'Check mode active',

        sleeping:
            'Machine sleeping',


        /* ========================================================
           Visible machine states
           ======================================================== */

        stateDisconnected:
            'DISCONNECTED',

        dashboardDisconnected:
            'DISCONNECTED',

        stateUnknown:
            'UNKNOWN',

        stateIdle:
            'IDLE',

        stateRun:
            'RUN',

        stateJog:
            'JOG',

        stateHome:
            'HOME',

        stateHold:
            'HOLD',

        stateDoor:
            'DOOR',

        stateAlarm:
            'ALARM',

        stateTool:
            'TOOL',

        stateCheck:
            'CHECK',

        stateSleep:
            'SLEEP',


        /* ========================================================
           System diagnostics
           ======================================================== */

        systemInformation:
            'System Information',

        firmware:
            'Firmware',

        buildId:
            'Build ID',

        otaPartition:
            'Running OTA partition',

        otaBootState:
            'OTA boot state',

        chip:
            'Chip',

        cpu:
            'CPU',

        flash:
            'Flash',

        freeHeap:
            'Free Heap',

        uptime:
            'Uptime',

        wifiSignal:
            'WiFi Signal',

        wifiReconnects:
            'Reconnect attempts',

        lastWifiDisconnect:
            'Last disconnect',

        never:
            'Never',

        ago:
            'ago',

        cores:
            'cores',

        signalExcellent:
            'Excellent',

        signalGood:
            'Good',

        signalFair:
            'Fair',

        signalWeak:
            'Weak',


        /* ========================================================
           Settings
           ======================================================== */

        globalSettings:
            'Global Settings',

        systemSettings:
            'System Settings',

        language:
            'Language',

        english:
            'English',

        german:
            'German',

        ledStates:
            'LED States',

        state:
            'State',

        color:
            'Color',

        effect:
            'Effect',

        speedMs:
            'Speed ms',

        ledTest:
            'LED test',

        preview:
            'Preview',

        solid:
            'Solid',

        blink:
            'Blink',

        pulse:
            'Pulse',

        tailLength:
            'Tail length (LEDs)',
        tailLength:
            'Schweiflänge (LEDs)',
        knightRider:
            'Knight Rider',
        blockLength:
            'Block length (LEDs)',

        chase:
            'Chase',

        saveSettings:
            'Save settings',

        restoreDefaults:
            'Restore defaults',

        unsavedChanges:
            '⚠ Unsaved changes',

        defaultsLoaded:
            'Defaults loaded. Press Save settings to keep them.',

        settingsSaved:
            'Settings saved.',

        settingsSavedRestart:
            'Settings saved. Restart the device to activate the new hardware settings.',

        ledDataPin:
            'LED data pin',

        grblRxPin:
            'grblHAL UART RX pin',

        pinRestartHint:
            'Pin changes take effect after a restart. Both pins must be different.',

        saveFailed:
            'Save failed.',

        previewActive:
            'Preview active for 5 seconds.',


        /* ========================================================
           WiFi configuration
           ======================================================== */

        wifiConfiguration:
            'WiFi Configuration',

        wifiConfigurationDescription:
            'Manage the stored WiFi connection.',

        connectedNetwork:
            'Connected network',

        forgetWifi:
            'Forget WiFi',

        wifiForgetWarning:
            'The device will restart and open the WiFi configuration portal.',

        wifiFixedCredentialsWarning:
            'WiFi credentials are compiled into the firmware and cannot be removed from the web interface.',

        wifiForgetSuccess:
            'WiFi settings removed. The device is restarting...',

        wifiForgetFailed:
            'Could not remove the WiFi settings.',

        deviceRestart:
            'Device restart',

        deviceRestartDescription:
            'Restart the controller manually. LED output is interrupted briefly during the restart.',

        restartDevice:
            'Restart device',

        restartRequested:
            'Restart requested...',

        deviceRestarting:
            'Device is restarting. This page will reload automatically...',

        restartFailed:
            'The restart request failed.',


        /* ========================================================
           Web authentication
           ======================================================== */

        webSecurity:
            'Web Interface Security',

        webSecurityDescription:
            'Protect the web interface with a username and password.',

        protectionStatus:
            'Protection status',

        protectionEnabled:
            'Enabled',

        protectionDisabled:
            'Disabled',

        username:
            'Username',

        newPassword:
            'New password',

        confirmPassword:
            'Confirm password',

        passwordHint:
            'Leave the password fields empty to keep the current password.',

        enableProtection:
            'Enable protection',

        disableProtection:
            'Disable protection',

        setPassword:
            'Set / change password',

        removePassword:
            'Remove password',

        passwordRemoved:
            'Password removed. Web protection is disabled.',

        passwordSaved:
            'Password saved.',

        protectionEnabledMessage:
            'Web protection enabled.',

        protectionDisabledMessage:
            'Web protection disabled.',

        passwordsDoNotMatch:
            'Passwords do not match.',

        passwordRequired:
            'Please enter a password.',

        usernameRequired:
            'Please enter a username.',

        passwordNotConfigured:
            'Set a password before enabling protection.',

        authSaveFailed:
            'Could not save authentication settings.',

        loginRequired:
            'Login required'
    },


    de: {

        /* ========================================================
           Navigation / Dashboard
           ======================================================== */

        dashboard:
            'Dashboard',

        navigation:
            'Hauptnavigation',

        pageTitleDashboard:
            'FlexiLight — Dashboard',

        pageTitleLed:
            'FlexiLight — LED',

        pageTitleWifi:
            'FlexiLight — WLAN',

        pageTitleSystem:
            'FlexiLight — System',

        pageTitleDiagnostics:
            'FlexiLight — Diagnose',

        pageTitleSettings:
            'FlexiLight — Einstellungen',

        pageTitleCooling:
            'FlexiLight — Lüfter',

        ledPreview:
            'LED-Vorschau',

        led:
            'LED',

        wifi:
            'WLAN',

        system:
            'System',

        diagnostics:
            'Diagnose',

        fans:
            'Lüfter',

        cooling:
            'Kühlung',

        coolingStatus:
            'Kühlungsstatus',

        sensorCount:
            'Konfiguriert / erreichbar / erkannt',

        configuredSensors:
            'Konfigurierte Sensoren',

        availableSensors:
            'Verfügbare Sensoren',

        scanSensors:
            'Sensoren suchen',

        sensorName:
            'Sensorname',

        defaultSensorName:
            'DS18B20',

        addSensor:
            'Sensor hinzufügen',

        removeSensor:
            'Entfernen',

        saveSensor:
            'Sensor speichern',

        noConfiguredSensors:
            'Keine Sensoren konfiguriert. Erkannte Sensoren können unten hinzugefügt werden.',

        noAvailableSensors:
            'Keine unkonfigurierten Sensoren erkannt.',

        sensorUnavailable:
            'Sensor nicht erreichbar',

        sensorScanFailed:
            'Die Sensorsuche konnte nicht gestartet werden.',

        sensorScanning:
            'Sensoren werden gesucht…',

        sensorScanResults:
            'Suche abgeschlossen: {found} Sensoren gefunden; {new} neu.',

        sensorScanNoNew:
            'Suche abgeschlossen: {found} Sensoren gefunden. Keine neuen Sensoren gefunden.',

        sensorScanTimeout:
            'Zeitüberschreitung bei der Sensorsuche. Bitte erneut versuchen.',

        sensorSaved:
            'Sensoreinstellungen gespeichert.',

        sensorSaveFailed:
            'Sensoreinstellungen konnten nicht gespeichert werden.',

        sensorAdded:
            'Sensor hinzugefügt.',

        sensorAddFailed:
            'Sensor konnte nicht hinzugefügt werden.',

        sensorRemoved:
            'Sensor entfernt.',

        sensorRemoveFailed:
            'Sensor konnte nicht entfernt werden.',

        fanRequest:
            'PWM-Anforderung',

        fanRequestWinner:
            'Bestimmt die gemeinsame Lüfterleistung',

        temperature:
            'Temperatur',

        sensorStatus:
            'Sensorstatus',

        sensorInitializing:
            'Initialisierung',

        sensorReady:
            'DS18B20 bereit',

        sensorError:
            'DS18B20-Fehler — im Automatikmodus Lüfter auf 100 %',

        sensorMissing:
            'Kein OneWire-Sensor erkannt — im Automatikmodus Lüfter auf 100 %',

        sensorInvalidFamily:
            'Nicht unterstützte OneWire-Sensorfamilie — im Automatikmodus Lüfter auf 100 %',

        sensorInvalidCrc:
            'Ungültige OneWire-ROM-Prüfsumme — im Automatikmodus Lüfter auf 100 %',

        sensorReadError:
            'Temperaturmessung fehlgeschlagen — im Automatikmodus Lüfter auf 100 %',

        ds18b20RomId:
            'DS18B20-ROM-ID',

        fanPwmPin:
            'Lüfter-PWM-Pin',

        ds18b20Pin:
            'DS18B20-Datenpin',

        romCrcStatus:
            'ROM-CRC-Status',

        crcValid:
            'Gültig',

        crcInvalid:
            'Ungültig',

        crcUnavailable:
            'Nicht verfügbar',

        fanOutput:
            'Lüfterleistung',

        fanControl:
            'Lüftersteuerung',

        coolingMode:
            'Regelmodus',

        automaticMode:
            'Auto',

        manualMode:
            'Hand',

        targetTemperature:
            'Solltemperatur',

        manualOutput:
            'Manuelle PWM-Leistung',

        minimumFanPower:
            'Mindestleistung',

        startTemperature:
            'Starttemperatur',

        fullLoadTemperature:
            'Volllasttemperatur',

        saveCoolingSettings:
            'Kühlungseinstellungen speichern',

        coolingSaved:
            'Kühlungseinstellungen gespeichert.',

        coolingSaveFailed:
            'Kühlungseinstellungen konnten nicht gespeichert werden.',

        fanPwmError:
            'Lüfter-PWM konnte nicht initialisiert werden.',

        invalidCoolingSettings:
            'Manuelle PWM-Leistung und Mindestleistung (0 bis 100 %) prüfen.',

        productDescription:
            'RGB-MASCHINENSTATUSBELEUCHTUNG FÜR grblHAL',

        slogan:
            'Was läuft, darf man ruhig sehen.',

        quickPreview:
            'Schnellauswahl',

        previewHint:
            'Zeigt einen gespeicherten LED-Status fünf Sekunden lang. Der Maschinenstatus bleibt unverändert.',

        requestFailed:
            'Anfrage fehlgeschlagen. Bitte erneut versuchen.',

        invalidPins:
            'LED-, UART-RX-, Lüfter-PWM- und DS18B20-Pins müssen alle verschieden sein.',

        invalidUartBaud:
            'Bitte eine unterstützte UART-Baudrate wählen.',

        hardwareCommunication:
            'Hardware & Kommunikation',

        hardwareRestartHint:
            'Pin- und Baudratenänderungen werden nach einem Neustart aktiv. Alle vier Hardware-Pins müssen verschieden sein.',

        ledConfiguration:
            'LED-Konfiguration',

        deviceInformation:
            'Geräteinformationen',

        firmwareUpdate:
            'Firmware-Update',

        firmwareUpdateHelp:
            'Lade das FlexiLight-OTA-Image für XIAO ESP32-S3 hoch. First-Flash-Images können hier nicht installiert werden. Gespeicherte Einstellungen bleiben erhalten.',

        firmwareFile:
            'Firmware-OTA-Image (.bin)',

        firmwareChooseFile:
            'Firmwaredatei auswählen',

        firmwareInstall:
            'Firmware installieren',

        firmwareUpdateConfirm:
            'Dieses Firmware-Image installieren und FlexiLight neu starten? Die aktuellen Einstellungen bleiben erhalten.',

        firmwareConfirmTitle:
            'Firmware installieren?',

        firmwareConfirmMessage:
            'FlexiLight installiert das ausgewählte OTA-Image und startet nach erfolgreichem Update neu. Gespeicherte Einstellungen bleiben erhalten.',

        cancel:
            'Abbrechen',

        firmwareUpdateProgress:
            'Upload-Fortschritt',

        firmwareUpdateSuccess:
            'Firmware geprüft. FlexiLight startet neu.',

        firmwareUpdateFailed:
            'Firmware-Update fehlgeschlagen. Die installierte Firmware bleibt aktiv.',

        firmwareImageInvalid:
            'Dies ist kein gültiges FlexiLight-Firmware-Image.',

        firmwareFirstFlashRejected:
            'Dies ist ein First-Flash-Image. Bitte per USB flashen; Web-OTA akzeptiert nur das OTA-Image.',

        firmwareWrongChip:
            'Diese Firmware ist nicht für einen ESP32-S3 bestimmt.',

        firmwareWrongProduct:
            'Dies ist kein FlexiLight-XIAO-ESP32-S3-OTA-Image.',

        firmwareNoOtaPartition:
            'Keine passende OTA-Partition verfügbar.',

        firmwareImageTooLarge:
            'Das Firmware-Image ist größer als die verfügbare OTA-Partition.',

        firmwareUploadRequired:
            'Bitte zuerst eine Firmware-.bin-Datei auswählen.',

        firmwareUploading:
            'Firmware wird hochgeladen und geprüft…',

        lastDisconnect:
            'Letzte Trennung',

        setupAccessPoint:
            'Setup-Access-Point',

        yes:
            'Ja',

        no:
            'Nein',

        machineStatus:
            'Maschinenstatus',

        currentState:
            'Aktueller Status',

        lastStatusReceived:
            'Letzter Status empfangen',

        connectionStatus:
            'Verbindungsstatus',

        uartDiagnostics:
            'FlexiHAL-UART',

        uartInitialized:
            'UART initialisiert',

        uartMode:
            'Betriebsart',

        receiveOnly:
            'Nur Empfang',

        uartRxPin:
            'UART-RX-Pin',

        baudRate:
            'Baudrate',

        uartSource:
            'Statusquelle',

        flexihalUart:
            'FlexiHAL-UART',

        uartDiagnosticsNote:
            'UART-Daten werden passiv vor dem Statusparser erfasst.',

        gpio4HardwareDiagnostics:
            'GPIO4-Hardwarezustand',

        uartHardwareState:
            'UART-Hardwareprüfung',

        gpio4LogicLevel:
            'Abgefragter GPIO4-Logikpegel',

        gpio4InputEnabled:
            'Eingang aktiviert',

        gpio4GpioOutputEnable:
            'GPIO-gesteuerte Ausgangsfreigabe',

        gpio4EffectiveOutputEnable:
            'Wirksame Ausgangsfreigabe',

        gpio4MayDriveLine:
            'Kann GPIO4 die Leitung treiben?',

        gpio4OutputMode:
            'Ausgangsmodus',

        gpio4PullUp:
            'Pull-up',

        gpio4PullDown:
            'Pull-down',

        gpio4IoMuxFunction:
            'IO-MUX-Auswahl',

        gpio4MatrixInput:
            'UART1-RX-Matrixeingang',

        inverted:
            'invertiert',

        gpio4MatrixOutput:
            'GPIO4-Ausgangsmatrix',

        signal:
            'Signal',

        rawRegisterValues:
            'Rohe Registerwerte',

        gpio4DiagnosticNote:
            'Eine per Peripherie gesteuerte Ausgangsfreigabe ist unbekannt und wird vorsorglich als möglicherweise aktiv behandelt.',

        uart55Bytes:
            'Empfangene 0x55-Bytes',

        uart55Runs:
            '0x55-Muster (mindestens 4 aufeinanderfolgende Bytes)',

        uart55LongestRun:
            'Längste 0x55-Bytefolge',

        uartBreakErrors:
            'Break-Fehler',

        uartBufferFullErrors:
            'RX-Puffer voll',

        uartFifoOverflowErrors:
            'RX-FIFO-Überläufe',

        uartFrameErrors:
            'Frame-Fehler',

        uartParityErrors:
            'Paritätsfehler',

        verified:
            'Bestätigt',

        failed:
            'Abweichung',

        unknown:
            'Unbekannt',

        enabled:
            'Aktiviert',

        disabled:
            'Deaktiviert',

        yes:
            'Ja',

        no:
            'Nein',

        high:
            'HIGH',

        low:
            'LOW',

        pushPull:
            'Push-Pull',

        openDrain:
            'Open-Drain',

        uartBytesReceived:
            'Empfangene Bytes',

        uartBytesPerSecond:
            'Empfangsrate',

        uartValidStatuses:
            'Gültige Statusmeldungen',

        uartInvalidStatuses:
            'Ungültige Statusmeldungen',

        uartLastByte:
            'Letztes Byte empfangen',

        uartLastValidStatus:
            'Letzte gültige Statusmeldung',

        uartLiveConsole:
            'UART-Live-Konsole',

        uartConsoleStart:
            'Start',

        uartConsoleStop:
            'Stopp',

        uartConsoleClear:
            'Leeren',

        uartConsoleAutoscroll:
            'Autoscroll',

        uartConsoleCopy:
            'Kopieren',

        uartConsoleDisplay:
            'Anzeigeformat',

        uartConsoleStopped:
            'Konsole angehalten',

        uartConsoleRunning:
            'Live-Erfassung aktiv',

        requestFailedRetrying:
            'Vorübergehender Anfragefehler. Neuer Versuch …',

        uartConsoleDropped:
            'Ältere Bytes wurden im Ringpuffer überschrieben',

        uartConsoleCopied:
            'Konsole kopiert',

        uartConsoleCopyFailed:
            'Konsole konnte nicht kopiert werden',

        setupApActive:
            'Aktiv',

        setupApInactive:
            'Inaktiv',

        saveLanguage:
            'Sprache speichern',

        languageSaved:
            'Sprache gespeichert.',

        restartConfirm:
            'FlexiLight jetzt neu starten?',

        settings:
            'Einstellungen',

        machineState:
            'Maschinenstatus',

        currentLedConfiguration:
            'Aktuelle LED-Konfiguration',

        ledCount:
            'LED-Anzahl',

        brightness:
            'Helligkeit',

        wifiConnection:
            'WLAN-Verbindung',

        status:
            'Status',

        ipAddress:
            'IP-Adresse',

        connected:
            'Verbunden',

        disconnected:
            'Getrennt',

        waitingStatus:
            'Warte auf grblHAL-Status...',

        machineReady:
            'Maschine bereit',

        programRunning:
            'Programm läuft',

        manualMovement:
            'Manuelle Bewegung aktiv',

        homingActive:
            'Referenzfahrt aktiv',

        holdActive:
            'Maschine angehalten',

        doorActive:
            'Maschine pausiert / Türstatus',

        alarmCondition:
            'Alarmzustand',

        toolActive:
            'Werkzeugvorgang aktiv',

        checkActive:
            'Prüfmodus aktiv',

        sleeping:
            'Maschine im Ruhemodus',


        /* ========================================================
           Sichtbare Maschinenzustände
           ======================================================== */

        stateDisconnected:
            'GETRENNT',

        dashboardDisconnected:
            'NICHT VERBUNDEN',

        stateUnknown:
            'UNBEKANNT',

        stateIdle:
            'BEREIT',

        stateRun:
            'LÄUFT',

        stateJog:
            'JOG',

        stateHome:
            'REFERENZFAHRT',

        stateHold:
            'HALT',

        stateDoor:
            'TÜR',

        stateAlarm:
            'ALARM',

        stateTool:
            'WERKZEUG',

        stateCheck:
            'PRÜFMODUS',

        stateSleep:
            'RUHEMODUS',


        /* ========================================================
           Systemdiagnose
           ======================================================== */

        systemInformation:
            'Systeminformationen',

        firmware:
            'Firmware',

        buildId:
            'Build-Kennung',

        otaPartition:
            'Aktive OTA-Partition',

        otaBootState:
            'OTA-Startstatus',

        chip:
            'Chip',

        cpu:
            'CPU',

        flash:
            'Flash',

        freeHeap:
            'Freier Speicher',

        uptime:
            'Laufzeit',

        wifiSignal:
            'WLAN-Signal',

        wifiReconnects:
            'Verbindungsversuche',

        lastWifiDisconnect:
            'Letzte Trennung',

        never:
            'Noch nie',

        ago:
            'her',

        cores:
            'Kerne',

        signalExcellent:
            'Ausgezeichnet',

        signalGood:
            'Gut',

        signalFair:
            'Mittel',

        signalWeak:
            'Schwach',


        /* ========================================================
           Einstellungen
           ======================================================== */

        globalSettings:
            'Globale Einstellungen',

        systemSettings:
            'Systemeinstellungen',

        language:
            'Sprache',

        english:
            'Englisch',

        german:
            'Deutsch',

        ledStates:
            'LED-Zustände',

        state:
            'Status',

        color:
            'Farbe',

        effect:
            'Effekt',

        speedMs:
            'Geschwindigkeit ms',

        ledTest:
            'LED-Test',

        preview:
            'Vorschau',

        solid:
            'Statisch',

        blink:
            'Blinken',

        pulse:
            'Pulsieren',

        knightRider:
            'Knight Rider',
        blockLength:
            'Blocklänge (LEDs)',

        chase:
            'Lauflicht',

        saveSettings:
            'Einstellungen speichern',

        restoreDefaults:
            'Standardwerte wiederherstellen',

        unsavedChanges:
            '⚠ Ungespeicherte Änderungen',

        defaultsLoaded:
            'Standardwerte geladen. Zum Übernehmen Einstellungen speichern.',

        settingsSaved:
            'Einstellungen gespeichert.',

        settingsSavedRestart:
            'Einstellungen gespeichert. Zum Aktivieren der neuen Hardwareeinstellungen das Gerät neu starten.',

        ledDataPin:
            'LED-Datenpin',

        grblRxPin:
            'grblHAL UART-RX-Pin',

        pinRestartHint:
            'Pinänderungen werden nach einem Neustart aktiv. Beide Pins müssen verschieden sein.',

        saveFailed:
            'Speichern fehlgeschlagen.',

        previewActive:
            'Vorschau für 5 Sekunden aktiv.',


        /* ========================================================
           WLAN-Konfiguration
           ======================================================== */

        wifiConfiguration:
            'WLAN-Konfiguration',

        wifiConfigurationDescription:
            'Verwaltung der gespeicherten WLAN-Verbindung.',

        connectedNetwork:
            'Verbundenes Netzwerk',

        forgetWifi:
            'WLAN-Einstellungen löschen',

        wifiForgetWarning:
            'Das Gerät startet anschließend neu und öffnet den WLAN-Einrichtungsmodus.',

        wifiFixedCredentialsWarning:
            'WLAN-Zugangsdaten sind in die Firmware einkompiliert und können nicht über das Webinterface gelöscht werden.',

        wifiForgetSuccess:
            'WLAN-Einstellungen gelöscht. Das Gerät startet neu...',

        wifiForgetFailed:
            'Die WLAN-Einstellungen konnten nicht gelöscht werden.',

        deviceRestart:
            'Geräteneustart',

        deviceRestartDescription:
            'Startet den Controller manuell neu. Die Beleuchtung wird während des Neustarts kurz unterbrochen.',

        restartDevice:
            'Gerät neu starten',

        restartRequested:
            'Neustart angefordert...',

        deviceRestarting:
            'Das Gerät startet neu. Diese Seite wird automatisch neu geladen...',

        restartFailed:
            'Die Neustartanforderung ist fehlgeschlagen.',


        /* ========================================================
           Web-Authentifizierung
           ======================================================== */

        webSecurity:
            'Webinterface-Sicherheit',

        webSecurityDescription:
            'Schützt das Webinterface mit Benutzername und Passwort.',

        protectionStatus:
            'Schutzstatus',

        protectionEnabled:
            'Aktiviert',

        protectionDisabled:
            'Deaktiviert',

        username:
            'Benutzername',

        newPassword:
            'Neues Passwort',

        confirmPassword:
            'Passwort bestätigen',

        passwordHint:
            'Passwortfelder leer lassen, um das aktuelle Passwort beizubehalten.',

        enableProtection:
            'Schutz aktivieren',

        disableProtection:
            'Schutz deaktivieren',

        setPassword:
            'Passwort setzen / ändern',

        removePassword:
            'Passwort entfernen',

        passwordRemoved:
            'Passwort entfernt. Der Webschutz ist deaktiviert.',

        passwordSaved:
            'Passwort gespeichert.',

        protectionEnabledMessage:
            'Webschutz aktiviert.',

        protectionDisabledMessage:
            'Webschutz deaktiviert.',

        passwordsDoNotMatch:
            'Die Passwörter stimmen nicht überein.',

        passwordRequired:
            'Bitte ein Passwort eingeben.',

        usernameRequired:
            'Bitte einen Benutzernamen eingeben.',

        passwordNotConfigured:
            'Vor dem Aktivieren muss ein Passwort gesetzt werden.',

        authSaveFailed:
            'Authentifizierungseinstellungen konnten nicht gespeichert werden.',

        loginRequired:
            'Anmeldung erforderlich'
    }
};


let currentLanguage =
    document.documentElement.lang === 'de' ? 'de' : 'en';


function tr(key)
{
    const table =
        I18N[currentLanguage] ||
        I18N.en;


    return (
        table[key] ||
        I18N.en[key] ||
        key
    );
}


function setLanguage(language)
{
    const previousLanguage = currentLanguage;
    currentLanguage =
        language === 'de'
            ? 'de'
            : 'en';


    if (document.documentElement.lang !== currentLanguage)
        document.documentElement.lang = currentLanguage;

    const languageSelect = document.getElementById('language');
    if (languageSelect && languageSelect.value !== currentLanguage)
        languageSelect.value = currentLanguage;

    document.querySelectorAll('[data-language]').forEach(button =>
    {
        const active = button.dataset.language === currentLanguage;
        if (button.classList.contains('is-active') !== active)
            button.classList.toggle('is-active', active);
        const pressed = active ? 'true' : 'false';
        if (button.getAttribute('aria-pressed') !== pressed)
            button.setAttribute('aria-pressed', pressed);
    });


    document
        .querySelectorAll(
            '[data-i18n]'
        )
        .forEach(
            element =>
            {
                const translatedText = tr(element.dataset.i18n);
                if (element.textContent !== translatedText)
                    element.textContent = translatedText;
            }
        );

    document.querySelectorAll('[data-i18n-aria]').forEach(element =>
    {
        const translatedLabel = tr(element.dataset.i18nAria);
        if (element.getAttribute('aria-label') !== translatedLabel)
            element.setAttribute('aria-label', translatedLabel);
    });

    if (previousLanguage !== currentLanguage)
        window.dispatchEvent(new CustomEvent('flexilight:languagechange', {detail:currentLanguage}));
}

async function changeLanguage(language)
{
    if (language !== 'de' && language !== 'en') return;
    const body = new URLSearchParams();
    body.set('language', language);
    const message = document.getElementById('footerLanguageMessage');
    try
    {
        const response = await fetch('/api/settings/save', {method:'POST', body});
        if (!response.ok) throw new Error('language_save_failed');
        setLanguage(language);
        if (message) message.textContent = '';
    }
    catch(error)
    {
        if (message) message.textContent = tr('saveFailed');
    }
}

setLanguage(currentLanguage);

)rawliteral";
