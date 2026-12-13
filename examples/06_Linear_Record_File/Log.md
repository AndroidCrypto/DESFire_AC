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
STEP 1: CREATE DEMO APPLICATION (0x200006) & 3 LINEAR RECORD FILES (3 x 32 B)
--------------------------------------------------------------------------------
[OK]   Create Application 0x200006
[OK]   Select Application 0x200006
[OK]   Create Linear Record File 0x00 (Plain, 3x32B)
[OK]   Create Linear Record File 0x01 (MAC, 3x32B)
[OK]   Create Linear Record File 0x02 (ENC, 3x32B)

--------------------------------------------------------------------------------
STEP 2: APPEND 3 RECORDS, TEST FULL-FILE OVERFLOW & READ BACK ALL RECORDS
--------------------------------------------------------------------------------

--- Linear Record File 0x00 (Plain) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #1   STR : "LinRec_Plain_Entry_1"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #2   STR : "LinRec_Plain_Entry_2"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #3   STR : "LinRec_Plain_Entry_3"
[OK]   4th WriteRecord blocked as expected -> BOUNDARY_ERROR (0x91BE)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords (offset=0, count=3)
       READ REC[0]  HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[0]  STR : "LinRec_Plain_Entry_3"
       READ REC[1]  HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[1]  STR : "LinRec_Plain_Entry_2"
       READ REC[2]  HEX : 4C 69 6E 52 65 63 5F 50 6C 61 69 6E 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[2]  STR : "LinRec_Plain_Entry_1"

--- Linear Record File 0x01 (MAC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #1   STR : "LinRec_MAC_Entry_1"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #2   STR : "LinRec_MAC_Entry_2"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #3   STR : "LinRec_MAC_Entry_3"
[OK]   4th WriteRecord blocked as expected -> BOUNDARY_ERROR (0x91BE)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords (offset=0, count=3)
       READ REC[0]  HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[0]  STR : "LinRec_MAC_Entry_3"
       READ REC[1]  HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[1]  STR : "LinRec_MAC_Entry_2"
       READ REC[2]  HEX : 4C 69 6E 52 65 63 5F 4D 41 43 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[2]  STR : "LinRec_MAC_Entry_1"

--- Linear Record File 0x02 (ENC) ---
[OK]   Auth Write Key #3 (EV1 AES)
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #1   HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #1   STR : "LinRec_ENC_Entry_1"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #2   HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #2   STR : "LinRec_ENC_Entry_2"
[OK]   WriteRecord + CommitTransaction
[OK]   CommitTransaction (0xC7)
       WRITTEN #3   HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       WRITTEN #3   STR : "LinRec_ENC_Entry_3"
[OK]   4th WriteRecord blocked as expected -> BOUNDARY_ERROR (0x91BE)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   ReadRecords (offset=0, count=3)
       READ REC[0]  HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 33 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[0]  STR : "LinRec_ENC_Entry_3"
       READ REC[1]  HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 32 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[1]  STR : "LinRec_ENC_Entry_2"
       READ REC[2]  HEX : 4C 69 6E 52 65 63 5F 45 4E 43 5F 45 6E 74 72 79 5F 31 00 00 00 00 00 00 00 00 00 00 00 00 00 00 
       READ REC[2]  STR : "LinRec_ENC_Entry_1"

--------------------------------------------------------------------------------
EXAMPLE 06 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
