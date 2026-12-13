# DESFire_AC Full

Private Library with full code for the DESFire_AC Library

## Versions

### Version 1.0.0

- Full working

### Version 1.0.1

- Einige Befehle haben die interne CMAC-Fortschreibung nicht durchgeführt, daher gab es bei hintereinander liegenden Befehlen Probleme.
- Bereinigung: Proximity Feature wurde komplett entfernt

## Description:

Arduino C++ library for ESP32 and ESP32-S3 to control MIFARE DESFire EV1/EV2/EV3 cards via PN532 (SPI), supporting EV1 AES and EV2 Secure Messaging, all file types, originality checks, NDEF, and SDM.

## Tags

arduino esp32 esp32-s3 nfc rfid mifare-desfire desfire-ev1 desfire-ev2 desfire-ev3 pn532 aes-cmac secure-messaging ndef smartcard

## README.md

# DESFire_AC

An Arduino library for **ESP32** and **ESP32-S3** to work with **MIFARE DESFire EV1, EV2, and EV3** smartcards using an **Adafruit PN532** NFC reader over SPI.

`DESFire_AC` (`v1.0.1`) supports plain, MAC-protected, and AES-encrypted communication across both legacy **EV1 AES (`0xAA`)** and **EV2 Secure Messaging (`0x71` / `0x77`)** sessions, along with ISO 2K3DES authentication (`0x1A`) for factory cards.

> [!WARNING]
> **Mandatory `Adafruit_PN532.cpp` Modification (`PN532_PACKBUFFSIZ = 128`)**
>
> By default, `Adafruit_PN532` allocates only a 64-byte packet buffer, which is too small for longer DESFire responses (such as the 56-byte `Read_Sig` originality signature). Before compiling, open `Adafruit_PN532.cpp`, locate `PN532_PACKBUFFSIZ` (default `64`), and increase it to `128`:
>
> ```cpp
> #define PN532_PACKBUFFSIZ 128               ///< Packet buffer size in bytes
> byte pn532_packetbuffer[PN532_PACKBUFFSIZ]; ///< Packet buffer used in various
>                                             ///< transactions
> ```
>
> Save the file and restart the Arduino IDE so the modified library source is recompiled.

## Features

- **Card & PICC Management:** `GetVersion` (`0x60`), `GetFreeMemory` (`0x6E`), `GetKeySettings` / `ChangeKeySettings`, `FormatPICC` (`0xFC`), `GetCardUID` (`0x51`), permanent Random UID activation (`0x5C`), and NXP ECDSA `secp224r1` originality check (`Read_Sig` `0x3C`, including Random UID cards under EV2).
- **Authentication & Keys:** ISO 2K3DES (`0x1A`), EV1 AES-128 (`0xAA`), EV2 First (`0x71`) & Non-First (`0x77`), key rotation (`0xC4`), key version lookup (`0x64`), PICC DES/AES switching, and EV2/EV3 KeySet rolling (`0x55`–`0x57`, `0xC6`).
- **All DESFire File Types:** Standard Data (`0xCD`), Backup Data (`0xCB`), Value (`0xCC`), Linear Record (`0xC1`), Cyclic Record (`0xC0`), and Transaction MAC (`0xCE`) files with `Plain`, `MAC`, and `ENC` modes plus `CommitTransaction` / `AbortTransaction`.
- **NDEF & SDM:** NFC Forum Type 4 Tag NDEF formatting/reading and Secure Dynamic Messaging (SDM) configuration helpers.
- **Built-in Diagnostics:** RFC 4493 / NIST SP 800-38B AES-CMAC self-test, optional raw APDU hex trace, and human-readable status messages.

## Hardware Setup

### Default SPI Pin Mapping

| Signal | ESP32 | ESP32-S3 |
| :--- | :---: | :---: |
| `NFC_SCK` | `32` | `10` |
| `NFC_MISO` | `33` | `11` |
| `NFC_MOSI` | `25` | `12` |
| `NFC_SS` | `26` | `13` |
| `NFC_IRQ` | `27` | `16` |

## Examples (`examples/`)

All examples are standalone **Serial Monitor (`115200 baud`)** sketches supporting both **ESP32** and **ESP32-S3**. Each workflow runs once per card tap and waits until the card is removed. File examples isolate their data inside dedicated demo applications (`AID 0x200002`–`0x200006`) without formatting the PICC.

| Example | Demo AID | Description |
| :--- | :--- | :--- |
| **`01_Card_Inventory_And_Format`** | PICC Root | Reads DESFire generation, memory capacity, free EEPROM, UID (including Random UID detection), NXP originality signature (`0x3C`), and all applications/files. Defaults to read-only; press the `BOOT` button (`GPIO 0`, interrupt-driven) to toggle `FormatPICC` (`0xFC`) on the next tap, with automatic reset to `false` afterward. |
| **`02_Application_And_Keys`** | `0x200002` | Creates a 5-key AES-128 application, rotates keys `#0`–`#4` to custom keys with versions `0x10`–`0x14`, verifies EV1 AES (`0xAA`), EV2 First (`0x71`), EV2 Non-First (`0x77`), and `GetKeyVersion` (`0x64`), then restores factory zero AES keys. |
| **`03_Standard_Data_File`** | `0x200003` | Creates three 32-byte Standard Data Files (`Plain`, `MAC`, `ENC`) with role-separated access rights (`0x2314`), writes with Key `#3`, reads and verifies byte-for-byte with Key `#2` (Hex + ASCII output), and tests `ChangeFileSettings` including `0xEEEE` (`FREE` change access). |
| **`04_Backup_Data_File`** | `0x200004` | Creates three 32-byte Backup Data Files (`Plain`, `MAC`, `ENC`) and demonstrates atomic shadow-buffer transactions: staging data followed by `AbortTransaction` (`0xA7`) rollback verification, then staging and persisting with `CommitTransaction` (`0xC7`). |
| **`05_Value_File`** | `0x200005` | Creates three 32-bit Value Files (`Plain`, `MAC`, `ENC`, limits `0..10000`, initial balance `500`), reads the balance with Key `#2`, executes `Credit(+250)` and `Debit(-100)` with Key `#1` and `CommitTransaction`, and verifies the final balance (`650`). |
| **`06_Linear_Record_File`** | `0x200006` | Shares `AID 0x200006` (File IDs `0x00`–`0x02`) to create three Linear Record Files (`3 x 32 B`), appends 3 entries per file, verifies the expected `BOUNDARY_ERROR` (`0x91BE`) on a 4th write when full, aborts cleanly, and reads all records back in Hex + ASCII. |
| **`07_Cyclic_Record_File`** | `0x200006` | Shares `AID 0x200006` (File IDs `0x03`–`0x05`, preserving Example 06 files) to fit 2K cards with three Cyclic Record Files (`3 x 16 B`). Writes 4 entries to show ring-buffer wrap-around, updates record `#0` in-place via `UpdateRecord` (`0xDB` under EV2), reads back active records, and clears the file with `ClearRecordFile` (`0xEB`). |

## Tested Environment

```text
Arduino IDE       : 2.3.11 (macOS)
esp32 Boards      : 3.3.13
Adafruit_PN532    : 1.3.4 (modified: PN532_PACKBUFFSIZ = 128)
```
