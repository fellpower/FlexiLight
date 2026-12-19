# FlexiLight

WS2812 machine status lighting for FlexiHAL / grblHAL on the Seeed Studio XIAO ESP32-S3.

**Version 0.2.4** · [English](#english) · [Deutsch](#deutsch)

![FlexiLight](docs/images/flexilight-header.svg)

## English

FlexiLight runs independently and listens to the grblHAL status stream over UART. It never sends commands to the machine. ncSender, UDP and LinuxCNC integration are outside the current scope.

### Features

- Dashboard with machine status and temporary LED previews
- Per-state color, effect and speed, global LED count and brightness
- Solid, Blink, Pulse, Chase and Knight Rider effects
- Knight Rider moves a continuous block back and forth. Set block length from 1 to the active LED count and tail length from 0 to block length minus 1. The default block is 8 LEDs and the default tail is 3. The tail fades behind the leading edge and changes sides with direction. A tail of 0 gives a uniform block.
- Settings are stored per machine state in NVS. Choose Knight Rider for HOME to use it during homing.
- Automatic or manual fan control, DS18B20 sensor configuration and temperature monitoring
- Wi-Fi setup, optional web authentication, English and German interface
- Passive UART diagnostics with counters, GPIO information and a live byte console
- Web OTA for compatible FlexiLight application images

### Hardware

| FlexiLight connection | XIAO pad | GPIO | Notes |
|---|---|---:|---|
| WS2812 data | D2 | 3 | LED output |
| FlexiHAL UART RX on combined PCB | D3 | 4 | Receive only |
| DS18B20 | D4 | 5 | 1-Wire bus |
| Fan PWM | D10 | 9 | PWM output |

The combined Pendant/FlexiLight PCB uses Pendant D9/GPIO8 as TX to FlexiLight D3/GPIO4. Connect common GND and use appropriate signal levels. The firmware default UART RX is D8/GPIO7. On the combined PCB select D3 in hardware settings and restart if it is not already configured. Confirm all pins are distinct before changing settings. UART defaults to 115200 baud. Configure the FlexiHAL to provide its grblHAL status stream on the connected UART. The tested configuration uses `MPG_ENABLE=2` and `KEYPAD_ENABLE=0`. Rebuild and install the matching FlexiHAL firmware if these settings change.

Use a suitably rated LED power supply and level shifting where required. The optional [Adafruit NeoPixel Driver BFF](https://learn.adafruit.com/adafruit-neopixel-driver-bff) provides a level shifter. Check its input routing against the actual wiring before connecting it, especially when D3 is used for UART.

### Build and initial installation

Install PlatformIO Core or the PlatformIO IDE with the Espressif 32 platform. Open the project root and run the following commands. PlatformIO resolves the libraries listed in `platformio.ini`.

PowerShell

```powershell
$env:PLATFORMIO_BUILD_DIR = Join-Path (Get-Location) '.pio/build'
pio run -e seeed_xiao_esp32s3
pio device list
```

Linux or macOS shell

```sh
export PLATFORMIO_BUILD_DIR="$PWD/.pio/build"
pio run -e seeed_xiao_esp32s3
pio device list
```

For a new board, verify the USB port and run `pio run -e seeed_xiao_esp32s3 -t upload --upload-port PORT`, replacing `PORT` with the detected port. See [flashing instructions](docs/FLASHING.md) for monitoring and the destructive erase procedure. The build also generates an OTA application image and a separate first-flash image in the build directory.

### Wi-Fi and access protection

On first start, connect to the FlexiLight setup access point and use its captive portal to enter your Wi-Fi credentials. Open the device address shown by your router or serial monitor. Set a web username and password and explicitly enable web authentication in settings. It is disabled by default. UART live data and firmware uploads require authentication when enabled. HTTP Basic authentication over plain HTTP does not encrypt credentials. Use a trusted isolated network and avoid exposing the device to the internet. The setup access point may be open.

### Web OTA

1. Confirm the device is a XIAO ESP32-S3 with a compatible OTA partition layout. Initial USB installation and devices using a factory-only layout require separate handling.
2. Download `flexilight-v0.2.4-xiao-esp32s3.bin` and its matching `.sha256` file from the intended release when available. Verify the SHA-256 against the published value with `Get-FileHash -Algorithm SHA256 FILE` in PowerShell or `sha256sum FILE` on Linux. A checksum detects corruption and does not authenticate the publisher.
3. Keep power and the network stable. Open **System → Firmware update**, select the versioned OTA BIN and choose **Install firmware**. Confirm the dialog.
4. Wait for upload, verification and restart. Reconnect and check the firmware version and OTA boot state under System. The firmware attempts to confirm a pending boot after 30 seconds. Rollback depends on the installed bootloader and partition layout.
5. The update writes the inactive application slot and is intended to preserve NVS settings. Do not upload the first-flash image. If rejected, check the board, image type, size and partition layout. Keep a known working USB recovery method available.

### Licensing

Project code is under [MIT](LICENSE). Third-party libraries retain their own licenses. FastLED, WiFiManager and DallasTemperature declare MIT. OneWire contains license notices in its source files. Review [third-party notices](docs/THIRD-PARTY.md) before distributing binaries.

## Deutsch

FlexiLight läuft eigenständig und empfängt den grblHAL-Status über UART. Es sendet keine Maschinenbefehle. ncSender, UDP und LinuxCNC gehören nicht zum aktuellen Umfang.

### Funktionen

- Dashboard mit Maschinenstatus und temporärer LED-Vorschau
- Farbe, Effekt und Geschwindigkeit je Zustand, globale LED-Anzahl und Helligkeit
- Statisch, Blinken, Pulsieren, Lauflicht und Knight Rider
- Knight Rider bewegt einen zusammenhängenden Block hin und her. Die Blocklänge reicht von 1 bis zur aktiven LED-Anzahl, die Schweiflänge von 0 bis Blocklänge minus 1. Standard sind 8 Block-LEDs und 3 Schweif-LEDs. Der Schweif wird nach hinten dunkler und wechselt mit der Richtung die Seite. Bei 0 leuchtet der Block gleichmäßig.
- Speicherung je Maschinenzustand im NVS. Für die Referenzfahrt kann Knight Rider bei HOME ausgewählt werden.
- Automatische oder manuelle Lüftersteuerung, DS18B20-Konfiguration und Temperaturanzeige
- WLAN-Einrichtung, optionale Web-Authentifizierung, Deutsch und Englisch
- Passive UART-Diagnose mit Zählern, GPIO-Informationen und Live-Konsole
- Web-OTA für kompatible FlexiLight-App-Images

### Hardware

| FlexiLight-Anschluss | XIAO-Pad | GPIO | Funktion |
|---|---|---:|---|
| WS2812 DATA | D2 | 3 | LED-Ausgang |
| FlexiHAL UART RX auf kombinierter Platine | D3 | 4 | Nur Empfang |
| DS18B20 | D4 | 5 | 1-Wire |
| Lüfter-PWM | D10 | 9 | PWM-Ausgang |

Auf der kombinierten Platine führt Pendant D9/GPIO8 als TX zu FlexiLight D3/GPIO4. Gemeinsame Masse und passende Signalpegel sicherstellen. Der Firmware-Standard für UART RX ist D8/GPIO7. Auf der kombinierten Platine in den Hardwareeinstellungen D3 auswählen und neu starten, falls noch nicht gespeichert. Alle Pins müssen verschieden sein. Standard sind 115200 Baud. FlexiHAL muss den grblHAL-Status über den angeschlossenen UART ausgeben.

Geeignete LED-Stromversorgung und bei Bedarf Pegelwandler verwenden. Der optionale [Adafruit NeoPixel Driver BFF](https://learn.adafruit.com/adafruit-neopixel-driver-bff) enthält einen Pegelwandler. Eingang anhand der tatsächlichen Verdrahtung prüfen, besonders wenn D3 für UART verwendet wird.

### Build und Erstinstallation

PlatformIO Core oder PlatformIO IDE mit Espressif-32-Plattform installieren. Im Projektordner die oben gezeigten Build-Befehle für die eigene Shell ausführen. Die Bibliotheken stehen in `platformio.ini`. Den USB-Port prüfen und für ein neues Board den Upload-Befehl mit dem eigenen Port ausführen. Die [Flash-Anleitung](docs/FLASHING.md) beschreibt den seriellen Monitor und das vollständige Löschen des Flashs.

### WLAN und Zugriffsschutz

Beim ersten Start das FlexiLight-Setup-WLAN verbinden und im Einrichtungsportal die WLAN-Daten eingeben. Die Geräteadresse im Router oder seriellen Monitor ermitteln. In den Einstellungen Benutzername und Passwort setzen und den Webschutz ausdrücklich aktivieren. Standardmäßig ist er deaktiviert. UART-Live-Daten und Firmware-Upload werden bei aktiviertem Schutz authentifiziert. HTTP Basic über unverschlüsseltes HTTP schützt die Zugangsdaten nicht vor Mitschneiden. Ein vertrauenswürdiges, isoliertes Netz verwenden und das Gerät nicht öffentlich erreichbar machen. Das Setup-WLAN kann offen sein.

### Web-OTA

1. XIAO ESP32-S3 und kompatible OTA-Partitionierung prüfen. Für Erstinstallation oder reine Factory-Layouts ist USB erforderlich.
2. Die versionierte OTA-BIN und die passende SHA-256-Datei aus dem vorgesehenen Release beziehen, sobald es verfügbar ist. Prüfsumme mit `Get-FileHash -Algorithm SHA256 FILE` oder `sha256sum FILE` vergleichen. Die Prüfsumme bestätigt keine Herausgeberidentität.
3. Stabile Stromversorgung und Netzwerk sicherstellen. **System → Firmware Update** öffnen, die OTA-BIN auswählen, Installation starten und bestätigen.
4. Upload, Prüfung und Neustart abwarten. Erneut verbinden und Version sowie OTA-Bootstatus prüfen. Nach 30 Sekunden versucht die Firmware die Bootbestätigung. Rollback hängt vom vorhandenen Bootloader und Layout ab.
5. Die Einstellungen im NVS sollen erhalten bleiben. Keine First-Flash-Datei hochladen. Bei Ablehnung Board, Dateityp, Größe und Partitionierung prüfen. Einen funktionierenden USB-Wiederherstellungsweg bereithalten.

### Lizenz

Projektcode steht unter [MIT](LICENSE). Für Bibliotheken gelten deren eigene Lizenzen. Hinweise stehen unter [Drittanbieter](docs/THIRD-PARTY.md).
