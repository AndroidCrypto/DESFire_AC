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
STEP 1: CREATE DEMO APPLICATION (0x200005) & 3 VALUE FILES (INIT = 500)
--------------------------------------------------------------------------------
[INFO] Previous demo app 0x200005 found -> removing for clean start...
[OK]   Create Application 0x200005
[OK]   Select Application 0x200005
[OK]   Create Value File 0x00 (Plain, Limits 0..10000, Init 50
[OK]   Create Value File 0x01 (MAC, Limits 0..10000, Init 500)
[OK]   Create Value File 0x02 (ENC, Limits 0..10000, Init 500)

--------------------------------------------------------------------------------
STEP 2: GET VALUE (KEY #2), CREDIT +250 & DEBIT -100 (KEY #1 + COMMIT)
--------------------------------------------------------------------------------

--- Value File 0x00 (Plain) ---
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Initial)
       VALUE READ (Initial) : 500
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Credit +250 (0x0C)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (After Credit)
       VALUE READ (+250)    : 750
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Debit -100 (0xDC)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Final)
       VALUE READ (Final)   : 650 (expected 650)

--- Value File 0x01 (MAC) ---
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Initial)
       VALUE READ (Initial) : 500
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Credit +250 (0x0C)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (After Credit)
       VALUE READ (+250)    : 750
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Debit -100 (0xDC)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Final)
       VALUE READ (Final)   : 650 (expected 650)

--- Value File 0x02 (ENC) ---
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Initial)
       VALUE READ (Initial) : 500
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Credit +250 (0x0C)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (After Credit)
       VALUE READ (+250)    : 750
[OK]   Auth R&W Key #1 (EV1 AES)
[OK]   Debit -100 (0xDC)
[OK]   CommitTransaction (0xC7)
[OK]   Auth Read Key #2 (EV1 AES)
[OK]   GetValue (Final)
       VALUE READ (Final)   : 650 (expected 650)

--------------------------------------------------------------------------------
EXAMPLE 05 COMPLETED!
--------------------------------------------------------------------------------

>> Please remove the card from the reader...

[READY] Card removed. Please place a DESFire card on the reader...
