# Build, upload and erase / Bauen, Flashen und Löschen

This guide applies to the FlexiLight v0.2.4 target: **Seeed Studio XIAO ESP32-S3**. Run commands from the project root. The PlatformIO environment is `seeed_xiao_esp32s3`; the serial monitor uses **115200 baud**.

Diese Anleitung gilt für das FlexiLight-v0.2.4-Ziel **Seeed Studio XIAO ESP32-S3**. Befehle im Projektverzeichnis ausführen. Die PlatformIO-Umgebung heißt `seeed_xiao_esp32s3`; der serielle Monitor verwendet **115200 Baud**.

## Interactive helper / Interaktives Hilfsskript

On Windows PowerShell, run:

```powershell
.\flexilight.ps1
```

The menu lists available COM ports and provides build, upload, build-and-upload, serial monitor and full-flash-erase actions. The erase action first probes the device and only proceeds for an identified ESP32-S3 after the exact confirmation `ERASE`.

Unter Windows PowerShell starten mit:

```powershell
.\flexilight.ps1
```

Das Menü listet verfügbare COM-Ports und bietet Build, Flash, Build-und-Flash, seriellen Monitor sowie vollständiges Löschen des Flashs. Vor dem Löschen prüft das Skript den Chip; fortgesetzt wird nur bei erkanntem ESP32-S3 und nach der exakten Eingabe `ERASE`.

Set PLATFORMIO_BUILD_DIR to a build directory inside the project before running PlatformIO. For PowerShell use `$env:PLATFORMIO_BUILD_DIR = Join-Path (Get-Location) '.pio/build'`. For POSIX shells use `export PLATFORMIO_BUILD_DIR="$PWD/.pio/build"`.

Vor dem Build PLATFORMIO_BUILD_DIR auf einen Build-Ordner im Projekt setzen. Die Befehle stehen in der README.

## Build / Bauen

```powershell
pio run -e seeed_xiao_esp32s3
```

The project writes build output to the directory configured by `PLATFORMIO_BUILD_DIR`. PlatformIO reports the firmware image path at the end of a successful build.

```powershell
pio run -e seeed_xiao_esp32s3
```

Der Build schreibt seine Artefakte in den über `PLATFORMIO_BUILD_DIR` konfigurierten Ordner. PlatformIO meldet den Pfad des Firmware-Images nach erfolgreichem Build.

## Normal upload / Normaler Upload

First confirm the selected COM port belongs to the XIAO, then run:

```powershell
pio run -e seeed_xiao_esp32s3 -t upload --upload-port COM14
```

Replace `COM14` with the port shown on your system. This project-specific PlatformIO upload uses the board configuration; do not write `firmware.bin` to a guessed flash address. A normal upload does **not** erase NVS, so saved WiFi credentials and FlexiLight settings remain stored.

Zuerst sicherstellen, dass der ausgewählte COM-Port zum XIAO gehört, dann ausführen:

```powershell
pio run -e seeed_xiao_esp32s3 -t upload --upload-port COM14
```

`COM14` durch den angezeigten Port ersetzen. Dieser projektgerechte PlatformIO-Upload verwendet die Boardkonfiguration; `firmware.bin` nicht an eine geratene Flash-Adresse schreiben. Ein normaler Upload löscht **nicht** das NVS: gespeicherte WLAN-Zugangsdaten und FlexiLight-Einstellungen bleiben erhalten.

## Serial monitor / Serieller Monitor

```powershell
pio device monitor --port COM14 --baud 115200
```

Replace `COM14` as needed. Stop the monitor with `Ctrl+C`.

`COM14` bei Bedarf ersetzen. Den Monitor mit `Ctrl+C` beenden.

## Full flash erase / Flash vollständig löschen

**Destructive:** erasing removes WiFi credentials and all saved FlexiLight settings. It is separate from a normal firmware update. Verify the board and COM port immediately before erasing. Do not run this command unless a factory reset is intended.

**Zerstörend:** Das Löschen entfernt WLAN-Zugangsdaten und sämtliche gespeicherten FlexiLight-Einstellungen. Es ist nicht Teil eines normalen Firmwareupdates. Board und COM-Port unmittelbar vorher verifizieren. Nur ausführen, wenn ein vollständiger Werksreset beabsichtigt ist.

The helper performs a non-destructive chip-identification probe, requires the exact confirmation `ERASE`, then invokes the PlatformIO-packaged esptool without raw addresses. The equivalent command is:

Das Hilfsskript identifiziert den Chip zunächst zerstörungsfrei, verlangt dann exakt `ERASE` und startet anschließend das mit PlatformIO installierte esptool ohne rohe Flash-Adressen. Der entsprechende Befehl lautet:

```powershell
pio pkg exec -p tool-esptoolpy -- esptool.py --port COM14 erase_flash
```

Replace `COM14` only after confirming the connected device. This erases the complete flash including NVS; configure WiFi again after the next boot.

`COM14` nur nach Prüfung des angeschlossenen Geräts ersetzen. Der vollständige Flash inklusive NVS wird gelöscht; WLAN muss beim nächsten Start neu eingerichtet werden.

## Web OTA

For compatible XIAO ESP32-S3 devices with OTA partitions, follow the checksum verification and installation steps in the [README](../README.md#web-ota). Select the versioned OTA application BIN under System → Firmware update. Never select the first-flash image. Keep power connected until restart and verify the running version.

Für kompatible XIAO-ESP32-S3-Geräte mit OTA-Partitionen die Prüfsumme und Installationsschritte in der [README](../README.md#web-ota) beachten. Unter System → Firmware Update die versionierte OTA-App-BIN auswählen. Keine First-Flash-Datei verwenden. Stromversorgung bis zum Neustart sicherstellen und die laufende Version prüfen.
