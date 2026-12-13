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
STEP 1: PREPARE APP 0x200006 & CREATE 3 CYCLIC RECORD FILES (0x03..0x05)
--------------------------------------------------------------------------------
[INFO] Reusing existing Application 0x200006 (preserving Example 06 files 0x00..0x02).
[OK]   Select Application 0x200006
[OK]   Create Cyclic Record File 0x03 (Plain, 3x16B)
[OK]   Create Cyclic Record File 0x04 (MAC, 3x16B)
[OK]   Create Cyclic Record File 0x05 (ENC, 3x16B)

--------------------------------------------------------------------------------
STEP 2: WRITE 4 RECORDS (WRAP-AROUND), UPDATE #0 (EV2), READ & CLEAR
--------------------------------------------------------------------------------

--- Cyclic Record File 0x03 (Plain) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 43 79 63 5F 50 6C 61 69 6E 5F 23 31 00 00 00 00 
       WRITTEN #1   STR : "Cyc_Plain_#1"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 43 79 63 5F 50 6C 61 69 6E 5F 23 32 00 00 00 00 
       WRITTEN #2   STR : "Cyc_Plain_#2"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 43 79 63 5F 50 6C 61 69 6E 5F 23 33 00 00 00 00 
       WRITTEN #3   STR : "Cyc_Plain_#3"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #4   HEX : 43 79 63 5F 50 6C 61 69 6E 5F 23 34 00 00 00 00 
       WRITTEN #4   STR : "Cyc_Plain_#4"
[OK]   Auth R&W Key #1 (EV2 First)
[OK]   UpdateRecord #0 (0xDB)
[OK]   CommitTransaction (0xC7)
       UPDATED #0   HEX : 43 79 63 5F 50 6C 61 69 6E 5F 55 50 44 21 00 00 
       UPDATED #0   STR : "Cyc_Plain_UPD!"
[OK]   GetFileSettings (check currentRecords)
       Active committed records in ring: 2 / 3
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords
       READ REC[0]  HEX : 43 79 63 5F 50 6C 61 69 6E 5F 55 50 44 21 00 00 
       READ REC[0]  STR : "Cyc_Plain_UPD!"
       READ REC[1]  HEX : 43 79 63 5F 50 6C 61 69 6E 5F 23 33 00 00 00 00 
       READ REC[1]  STR : "Cyc_Plain_#3"
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   ClearRecordFile (0xEB)
[OK]   CommitTransaction (0xC7)
       Records remaining after clear   : 0

--- Cyclic Record File 0x04 (MAC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 43 79 63 5F 4D 41 43 5F 23 31 00 00 00 00 00 00 
       WRITTEN #1   STR : "Cyc_MAC_#1"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 43 79 63 5F 4D 41 43 5F 23 32 00 00 00 00 00 00 
       WRITTEN #2   STR : "Cyc_MAC_#2"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 43 79 63 5F 4D 41 43 5F 23 33 00 00 00 00 00 00 
       WRITTEN #3   STR : "Cyc_MAC_#3"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #4   HEX : 43 79 63 5F 4D 41 43 5F 23 34 00 00 00 00 00 00 
       WRITTEN #4   STR : "Cyc_MAC_#4"
[OK]   Auth R&W Key #1 (EV2 First)
[OK]   UpdateRecord #0 (0xDB)
[OK]   CommitTransaction (0xC7)
       UPDATED #0   HEX : 43 79 63 5F 4D 41 43 5F 55 50 44 21 00 00 00 00 
       UPDATED #0   STR : "Cyc_MAC_UPD!"
[OK]   GetFileSettings (check currentRecords)
       Active committed records in ring: 2 / 3
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords
       READ REC[0]  HEX : 43 79 63 5F 4D 41 43 5F 55 50 44 21 00 00 00 00 
       READ REC[0]  STR : "Cyc_MAC_UPD!"
       READ REC[1]  HEX : 43 79 63 5F 4D 41 43 5F 23 33 00 00 00 00 00 00 
       READ REC[1]  STR : "Cyc_MAC_#3"
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   ClearRecordFile (0xEB)
[OK]   CommitTransaction (0xC7)
       Records remaining after clear   : 0

--- Cyclic Record File 0x05 (ENC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 43 79 63 5F 45 4E 43 5F 23 31 00 00 00 00 00 00 
       WRITTEN #1   STR : "Cyc_ENC_#1"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 43 79 63 5F 45 4E 43 5F 23 32 00 00 00 00 00 00 
       WRITTEN #2   STR : "Cyc_ENC_#2"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 43 79 63 5F 45 4E 43 5F 23 33 00 00 00 00 00 00 
       WRITTEN #3   STR : "Cyc_ENC_#3"
[OK]   WriteRecord (0x3B)
[OK]   CommitTransaction (0xC7)
       WRITTEN #4   HEX : 43 79 63 5F 45 4E 43 5F 23 34 00 00 00 00 00 00 
       WRITTEN #4   STR : "Cyc_ENC_#4"
[OK]   Auth R&W Key #1 (EV2 First)
[OK]   UpdateRecord #0 (0xDB)
[OK]   CommitTransaction (0xC7)
       UPDATED #0   HEX : 43 79 63 5F 45 4E 43 5F 55 50 44 21 00 00 00 00 
       UPDATED #0   STR : "Cyc_ENC_UPD!"
[OK]   GetFileSettings (check currentRecords)
       Active committed records in ring: 2 / 3
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords
       READ REC[0]  HEX : 43 79 63 5F 45 4E 43 5F 55 50 44 21 00 00 00 00 
       READ REC[0]  STR : "Cyc_ENC_UPD!"
       READ REC[1]  HEX : 43 79 63 5F 45 4E 43 5F 23 33 00 00 00 00 00 00 
       READ REC[1]  STR : "Cyc_ENC_#3"
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   ClearRecordFile (0xEB)
[OK]   CommitTransaction (0xC7)
       Records remaining after clear   : 0

--------------------------------------------------------------------------------
EXAMPLE 07 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
