DESFire_AC v1.0.1 | Example 01: Card Inventory & Format
This sketch is running on platform ESP32
Found chip PN532
Firmware ver. 1.6
[PN532] NFC Reader is ready.
NFC Reader is initialized.
DESFire_AC Library v1.0.1 (Major: 1, Minor: 0, Build: 1)
[MODE] Press BOOT (GPIO 0) anytime to toggle FormatPICC (default: FALSE).

[READY] Please place a DESFire card on the reader...

after Boot Button pressing:

[MODE] BOOT pressed -> FormatPICC on next tap: TRUE (ERASE CARD!)

========================================
 Found a card! Running example...
========================================

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 2560 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
No user applications present on card.

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 02:

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 2208 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 1 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 03:

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 1856 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 2 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

  [App 2] AID: 0x200003 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Standard Data   | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Standard Data   | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Standard Data   | Comm: ENC   | AR: 0x2314 | Size: 32 B

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 04:

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 1408 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 3 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

  [App 2] AID: 0x200003 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Standard Data   | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Standard Data   | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Standard Data   | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 3] AID: 0x200004 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Backup Data     | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Backup Data     | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Backup Data     | Comm: ENC   | AR: 0x2314 | Size: 32 B

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 05:

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 1056 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 4 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

  [App 2] AID: 0x200003 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Standard Data   | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Standard Data   | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Standard Data   | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 3] AID: 0x200004 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Backup Data     | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Backup Data     | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Backup Data     | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 4] AID: 0x200005 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Value           | Comm: Plain | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x01 : Value           | Comm: MAC   | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x02 : Value           | Comm: ENC   | AR: 0x2314 | Limits: [0 .. 10000]

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 06:

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 416 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 5 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

  [App 2] AID: 0x200003 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Standard Data   | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Standard Data   | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Standard Data   | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 3] AID: 0x200004 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Backup Data     | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Backup Data     | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Backup Data     | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 4] AID: 0x200005 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Value           | Comm: Plain | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x01 : Value           | Comm: MAC   | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x02 : Value           | Comm: ENC   | AR: 0x2314 | Limits: [0 .. 10000]

  [App 5] AID: 0x200006 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Linear Record   | Comm: Plain | AR: 0x2314 | Recs: 3/3 (32 B each)
    -> File 0x01 : Linear Record   | Comm: MAC   | AR: 0x2314 | Recs: 3/3 (32 B each)
    -> File 0x02 : Linear Record   | Comm: ENC   | AR: 0x2314 | Recs: 3/3 (32 B each)

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

after example 07:


========================================
 Found a card! Running example...
========================================

--------------------------------------------------------------------------------
STEP 1: PICC VERSION, MEMORY & UID
--------------------------------------------------------------------------------
Card Type        : MIFARE DESFire EV3 (HW 51.0 / SW 3.0)
Storage Capacity : 2048 Bytes
Free Memory      : 96 Bytes
Version UID (7B) : 04 35 99 32 50 14 90 
PICC KeySettings : Raw=0x0F | Auth=AES-128 | MaxKeys=1

--------------------------------------------------------------------------------
STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)
--------------------------------------------------------------------------------
Originality      : GENUINE NXP SILICON (ECDSA signature valid)

--------------------------------------------------------------------------------
STEP 3: APPLICATIONS & FILES INVENTORY
--------------------------------------------------------------------------------
Found 5 application(s):

  [App 1] AID: 0x200002 | Auth: AES-128 | Keys: 5
    -> (No files or directory locked)

  [App 2] AID: 0x200003 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Standard Data   | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Standard Data   | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Standard Data   | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 3] AID: 0x200004 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Backup Data     | Comm: Plain | AR: 0x2314 | Size: 32 B
    -> File 0x01 : Backup Data     | Comm: MAC   | AR: 0x2314 | Size: 32 B
    -> File 0x02 : Backup Data     | Comm: ENC   | AR: 0x2314 | Size: 32 B

  [App 4] AID: 0x200005 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Value           | Comm: Plain | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x01 : Value           | Comm: MAC   | AR: 0x2314 | Limits: [0 .. 10000]
    -> File 0x02 : Value           | Comm: ENC   | AR: 0x2314 | Limits: [0 .. 10000]

  [App 5] AID: 0x200006 | Auth: AES-128 | Keys: 5
    -> File 0x00 : Linear Record   | Comm: Plain | AR: 0x2314 | Recs: 3/3 (32 B each)
    -> File 0x01 : Linear Record   | Comm: MAC   | AR: 0x2314 | Recs: 3/3 (32 B each)
    -> File 0x02 : Linear Record   | Comm: ENC   | AR: 0x2314 | Recs: 3/3 (32 B each)
    -> File 0x03 : Cyclic Record   | Comm: Plain | AR: 0x2314 | Recs: 0/3 (16 B each)
    -> File 0x04 : Cyclic Record   | Comm: MAC   | AR: 0x2314 | Recs: 0/3 (16 B each)
    -> File 0x05 : Cyclic Record   | Comm: ENC   | AR: 0x2314 | Recs: 0/3 (16 B each)

--------------------------------------------------------------------------------
EXAMPLE 01 COMPLETED!
--------------------------------------------------------------------------------

