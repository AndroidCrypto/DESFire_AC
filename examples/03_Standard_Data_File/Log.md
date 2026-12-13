DESFire_AC v1.0.1 | Example 01: Card Inventory & Format
This sketch is running on platform ESP32
Found chip PN532
Firmware ver. 1.6
[PN532] NFC Reader is ready.
NFC Reader is initialized.
DESFire_AC Library v1.0.1 (Major: 1, Minor: 0, Build: 1)

[READY] Please place a DESFire card on the reader...

========================================
 Found a card! Running example...
========================================

--------------------------------------------------------------------------------
STEP 1: CREATE DEMO APPLICATION (0x200003) & 3 STANDARD DATA FILES (32 BYTES)
--------------------------------------------------------------------------------
[OK]   Create Application 0x200003
[OK]   Select Application 0x200003
[OK]   Create Std File 0x00 (Plain, 32B, AR 0x2314)
[OK]   Create Std File 0x01 (MAC, 32B, AR 0x2314)
[OK]   Create Std File 0x02 (ENC, 32B, AR 0x2314)

--------------------------------------------------------------------------------
STEP 2: WRITE (KEY #3), READ (KEY #2) & COMPARE WRITTEN VS. READ DATA
--------------------------------------------------------------------------------

--- File 0x00 (Plain) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Write 32 Bytes
       WRITTEN    HEX : 53 74 64 46 69 6C 65 5F 50 6C 61 69 6E 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 
       WRITTEN    STR : "StdFile_Plain_Hello_DESFire!"
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read 32 Bytes
       READ       HEX : 53 74 64 46 69 6C 65 5F 50 6C 61 69 6E 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 
       READ       STR : "StdFile_Plain_Hello_DESFire!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--- File 0x01 (MAC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Write 32 Bytes
       WRITTEN    HEX : 53 74 64 46 69 6C 65 5F 4D 41 43 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 00 00 
       WRITTEN    STR : "StdFile_MAC_Hello_DESFire!"
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read 32 Bytes
       READ       HEX : 53 74 64 46 69 6C 65 5F 4D 41 43 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 00 00 
       READ       STR : "StdFile_MAC_Hello_DESFire!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--- File 0x02 (ENC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Write 32 Bytes
       WRITTEN    HEX : 53 74 64 46 69 6C 65 5F 45 4E 43 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 00 00 
       WRITTEN    STR : "StdFile_ENC_Hello_DESFire!"
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read 32 Bytes
       READ       HEX : 53 74 64 46 69 6C 65 5F 45 4E 43 5F 48 65 6C 6C 6F 5F 44 45 53 46 69 72 65 21 00 00 00 00 00 00 
       READ       STR : "StdFile_ENC_Hello_DESFire!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--------------------------------------------------------------------------------
STEP 3: CHANGE FILE SETTINGS ON FILE 0x00 (PLAIN/0x2314 -> MAC/0xEEEE -> RESTORE)
--------------------------------------------------------------------------------
[OK]   Auth Change Key #4 (EV1 AES)
[OK]   ChangeFileSettings 0x00 -> MAC / 0xEEEE (FREE)
[OK]   Verify FileSettings 0x00
       Current File 0x00: CommMode=1 | AR=0xEEEE
[OK]   Restore FileSettings 0x00 -> Plain / 0x2314

--------------------------------------------------------------------------------
EXAMPLE 03 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
