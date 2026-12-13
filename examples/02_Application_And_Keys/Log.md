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
STEP 1: CREATE & SELECT DEMO APPLICATION (AID 0x200002, 5 AES-128 KEYS)
--------------------------------------------------------------------------------
[INFO] Previous demo app 0x200002 found -> removing for clean start...
[OK]   Create Application 0x200002
[OK]   Select Application 0x200002
[OK]   Read Application KeySettings
       Settings byte: 0x0F | MaxKeys: 5 | KeyType: AES-128

--------------------------------------------------------------------------------
STEP 2: ROTATE ALL 5 KEYS FROM FACTORY ZERO TO CUSTOM KEYS (VER 0x10..0x14)
--------------------------------------------------------------------------------
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   ChangeKey #0 -> Custom (Ver 0x10)
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   ChangeKey #1 -> Custom (Ver 0x11)
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   ChangeKey #2 -> Custom (Ver 0x12)
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   ChangeKey #3 -> Custom (Ver 0x13)
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   ChangeKey #4 -> Custom (Ver 0x14)

--------------------------------------------------------------------------------
STEP 3: VERIFY EV1 AES (0xAA), EV2 FIRST (0x71), EV2 NON-FIRST (0x77) & VERSIONS
--------------------------------------------------------------------------------
[OK]   EV1 AES Auth (0xAA) with Key #0
[OK]   EV2 First Auth (0x71) + GetKeyVersion #0
       Key #0 reported version: 0x10
[OK]   EV1 AES Auth (0xAA) with Key #1
[OK]   EV2 First Auth (0x71) + GetKeyVersion #1
       Key #1 reported version: 0x11
[OK]   EV1 AES Auth (0xAA) with Key #2
[OK]   EV2 First Auth (0x71) + GetKeyVersion #2
       Key #2 reported version: 0x12
[OK]   EV1 AES Auth (0xAA) with Key #3
[OK]   EV2 First Auth (0x71) + GetKeyVersion #3
       Key #3 reported version: 0x13
[OK]   EV1 AES Auth (0xAA) with Key #4
[OK]   EV2 First Auth (0x71) + GetKeyVersion #4
       Key #4 reported version: 0x14
[OK]   EV2 Non-First Auth (0x77) switch to Key #1

--------------------------------------------------------------------------------
STEP 4: RESTORE ALL 5 KEYS BACK TO DEFAULT ZERO AES KEY
--------------------------------------------------------------------------------
[OK]   Re-select Application 0x200002
[OK]   Auth Master Key #0 (EV2 First)
[OK]   Restore Key #4 -> Default Zero AES Key
[OK]   Auth Master Key #0 (EV2 First)
[OK]   Restore Key #3 -> Default Zero AES Key
[OK]   Auth Master Key #0 (EV2 First)
[OK]   Restore Key #2 -> Default Zero AES Key
[OK]   Auth Master Key #0 (EV2 First)
[OK]   Restore Key #1 -> Default Zero AES Key
[OK]   Auth Master Key #0 (EV1 AES)
[OK]   Restore Key #0 -> Default Zero AES Key

--------------------------------------------------------------------------------
EXAMPLE 02 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
