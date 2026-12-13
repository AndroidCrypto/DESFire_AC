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
STEP 1: CREATE DEMO APPLICATION (0x200004) & 3 BACKUP DATA FILES (32 BYTES)
--------------------------------------------------------------------------------
[OK]   Create Application 0x200004
[OK]   Select Application 0x200004
[OK]   Create Backup File 0x00 (Plain, 32B, AR 0x2314)
[OK]   Create Backup File 0x01 (MAC, 32B, AR 0x2314)
[OK]   Create Backup File 0x02 (ENC, 32B, AR 0x2314)

--------------------------------------------------------------------------------
STEP 2: DEMONSTRATE ABORT (ROLLBACK) VS. COMMIT (PERSIST) ON ALL 3 FILES
--------------------------------------------------------------------------------

--- Backup File 0x00 (Plain) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Data into Shadow Buffer
       STAGED     HEX : 41 42 4F 52 54 45 44 5F 42 4B 50 5F 50 6C 61 69 6E 5F 44 41 54 41 21 00 00 00 00 00 00 00 00 00 
       STAGED     STR : "ABORTED_BKP_Plain_DATA!"
[OK]   AbortTransaction (0xA7 - discard changes)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Abort
       READ ABORT HEX : 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ ABORT STR : ""
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Final Data into Shadow Buffer
       WRITTEN    HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 50 6C 61 69 6E 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 
       WRITTEN    STR : "COMMITTED_BKP_Plain_OK!"
[OK]   CommitTransaction (0xC7 - save permanently)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Commit
       READ       HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 50 6C 61 69 6E 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 
       READ       STR : "COMMITTED_BKP_Plain_OK!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--- Backup File 0x01 (MAC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Data into Shadow Buffer
       STAGED     HEX : 41 42 4F 52 54 45 44 5F 42 4B 50 5F 4D 41 43 5F 44 41 54 41 21 00 00 00 00 00 00 00 00 00 00 00 
       STAGED     STR : "ABORTED_BKP_MAC_DATA!"
[OK]   AbortTransaction (0xA7 - discard changes)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Abort
       READ ABORT HEX : 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ ABORT STR : ""
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Final Data into Shadow Buffer
       WRITTEN    HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 4D 41 43 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN    STR : "COMMITTED_BKP_MAC_OK!"
[OK]   CommitTransaction (0xC7 - save permanently)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Commit
       READ       HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 4D 41 43 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 00 00 
       READ       STR : "COMMITTED_BKP_MAC_OK!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--- Backup File 0x02 (ENC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Data into Shadow Buffer
       STAGED     HEX : 41 42 4F 52 54 45 44 5F 42 4B 50 5F 45 4E 43 5F 44 41 54 41 21 00 00 00 00 00 00 00 00 00 00 00 
       STAGED     STR : "ABORTED_BKP_ENC_DATA!"
[OK]   AbortTransaction (0xA7 - discard changes)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Abort
       READ ABORT HEX : 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ ABORT STR : ""
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   Stage Final Data into Shadow Buffer
       WRITTEN    HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 45 4E 43 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN    STR : "COMMITTED_BKP_ENC_OK!"
[OK]   CommitTransaction (0xC7 - save permanently)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   Read File after Commit
       READ       HEX : 43 4F 4D 4D 49 54 54 45 44 5F 42 4B 50 5F 45 4E 43 5F 4F 4B 21 00 00 00 00 00 00 00 00 00 00 00 
       READ       STR : "COMMITTED_BKP_ENC_OK!"
       COMPARE   : EXACT MATCH (32/32 bytes)

--------------------------------------------------------------------------------
EXAMPLE 04 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
