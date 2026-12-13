#ifndef DESFIRE_AC_H
#define DESFIRE_AC_H

#include <Arduino.h>
#include <Adafruit_PN532.h>
#include <mbedtls/aes.h>
// required for NXP Originality Check (Read_Sig – 0x3C)
#include <mbedtls/ecdsa.h>
#include <mbedtls/ecp.h>

// ============================================================================
// MIFARE DESFire Command Codes (Native / ISO 7816-4 Wrapped)
// ============================================================================
// Security & Authentication
#define DF_CMD_AUTHENTICATE_LEGACY 0x0A         // DES/2K3DES Legacy Auth
#define DF_CMD_AUTHENTICATE_ISO 0x1A            // 2K3DES/3K3DES ISO Auth
#define DF_CMD_AUTHENTICATE_AES 0xAA            // AES-128 Auth (EV1+)
#define DF_CMD_AUTHENTICATE_EV2_FIRST 0x71      // AES-128 EV2 First Auth (EV2+)
#define DF_CMD_AUTHENTICATE_EV2_NON_FIRST 0x77  // AES-128 EV2 Non-First Auth (EV2+)
#define DF_CMD_CHANGE_KEY_SETTINGS 0x54
#define DF_CMD_GET_KEY_SETTINGS 0x45
#define DF_CMD_CHANGE_KEY 0xC4
#define DF_CMD_GET_KEY_VERSION 0x64
#define DF_CMD_READ_SIG 0x3C  // Read NXP Originality Signature (56 bytes ECDSA)
// Keysets EV2 & EV3 only
#define DF_CMD_ROLL_KEY_SET 0x55        // Roll to finalized KeySet (EV2/EV3)
#define DF_CMD_INITIALIZE_KEY_SET 0x56  // Initialize new KeySet (EV2/EV3)
#define DF_CMD_FINALIZE_KEY_SET 0x57    // Finalize KeySet before rolling (EV2/EV3)
#define DF_CMD_CHANGE_KEY_EV2 0xC6      // Change Key inside specific KeySet (EV2/EV3)

// PICC Level Commands
#define DF_CMD_CREATE_APPLICATION 0xCA
#define DF_CMD_DELETE_APPLICATION 0xDA
#define DF_CMD_GET_APPLICATION_IDS 0x6A
#define DF_CMD_SELECT_APPLICATION 0x5A
#define DF_CMD_FORMAT_PICC 0xFC
#define DF_CMD_GET_VERSION 0x60
#define DF_CMD_GET_FREE_MEMORY 0x6E
#define DF_CMD_SET_CONFIGURATION 0x5C
#define DF_CMD_GET_CARD_UID 0x51

// Application & File Level Commands
#define DF_CMD_GET_FILE_IDS 0x6F
#define DF_CMD_GET_FILE_SETTINGS 0xF5
#define DF_CMD_CHANGE_FILE_SETTINGS 0x5F
#define DF_CMD_CREATE_STD_DATA_FILE 0xCD
#define DF_CMD_CREATE_BACKUP_FILE 0xCB
#define DF_CMD_CREATE_VALUE_FILE 0xCC
#define DF_CMD_CREATE_LINEAR_RECORD 0xC1
#define DF_CMD_CREATE_CYCLIC_RECORD 0xC0
#define DF_CMD_DELETE_FILE 0xDF
#define DF_CMD_CREATE_TMAC_FILE 0xCE  // Create Transaction MAC File (EV2/EV3)

// Data Manipulation Commands
#define DF_CMD_READ_DATA 0xBD
#define DF_CMD_WRITE_DATA 0x3D
#define DF_CMD_GET_VALUE 0x6C
#define DF_CMD_CREDIT 0x0C
#define DF_CMD_DEBIT 0xDC
#define DF_CMD_LIMITED_CREDIT 0x1C
#define DF_CMD_WRITE_RECORD 0x3B
#define DF_CMD_UPDATE_RECORD 0xDB  // Update existing Record in-place (EV2/EV3)
#define DF_CMD_READ_RECORDS 0xBB
#define DF_CMD_CLEAR_RECORD_FILE 0xEB
#define DF_CMD_COMMIT_TRANSACTION 0xC7
#define DF_CMD_ABORT_TRANSACTION 0xA7

// Protocol Constants
#define DF_ADDITIONAL_FRAME 0xAF
#define DF_ISO_CLA 0x90
#define DF_STATUS_SUCCESS_1 0x91
#define DF_STATUS_SUCCESS_2 0x00

#define DF_MAX_APP_IDS 28   // Max applications on EV1 (expandable for EV2/EV3)
#define DF_MAX_FILE_IDS 32  // Max files per application

// ============================================================================
// Status, Security & Session Enums
// ============================================================================
enum DF_StatusCode : byte {
  DF_STATUS_OK = 0,               // Success (0x9000, 0x9100 - OPERATION_OK)
  DF_STATUS_ERROR = 1,            // Error in communication
  DF_STATUS_COLLISION = 2,        // Collision detected
  DF_STATUS_TIMEOUT = 3,          // Timeout in communication
  DF_STATUS_NO_ROOM = 4,          // A buffer is not big enough
  DF_STATUS_INTERNAL_ERROR = 5,   // Internal error in the code
  DF_STATUS_INVALID = 6,          // Invalid argument
  DF_STATUS_CRC_WRONG = 7,        // The CRC_A does not match
  COMMAND_NOT_FOUND = 8,          // (910B) Status used only in Read_Sig
  COMMAND_FORMAT_ERROR = 9,       // (910C) Status used only in Read_Sig
  ILLEGAL_COMMAND_CODE = 10,      // (911C) Command code not supported
  INTEGRITY_ERROR = 11,           // (911E) CRC or MAC does not match data
  NO_SUCH_KEY = 12,               // (9140) Invalid key number specified
  LENGTH_ERROR = 13,              // (6700, 917E) Length of command string invalid
  PERMISSION_DENIED = 14,         // (919D) Current status does not allow command
  PARAMETER_ERROR = 15,           // (919E) Value of parameter(s) invalid
  AUTHENTICATION_DELAY = 16,      // (91AD) Currently not allowed to authenticate
  AUTHENTICATION_ERROR = 17,      // (91AE) Current auth status does not allow command
  ADDITIONAL_FRAME = 18,          // (91AF) Additional data frame expected
  BOUNDARY_ERROR = 19,            // (91BE) Attempt to read/write beyond limits
  COMMAND_ABORTED = 20,           // (91CA) Previous command was not completed
  MEMORY_ERROR = 21,              // (6581, 91EE) Failure reading/writing NVM
  FILE_NOT_FOUND = 22,            // (91F0) Specified file number does not exist
  SECURITY_NOT_SATISFIED = 23,    // (6982) Security status not satisfied
  CONDITIONS_NOT_SATISFIED = 24,  // (6985) Conditions of use not satisfied
  FILE_OR_APP_NOT_FOUND = 25,     // (6A82) File or application not found
  INCORRECT_PARAMS = 26,          // (6A86) Incorrect parameters P1-P2
  INCORRECT_LC = 27,              // (6A87) Lc inconsistent with P1-P2
  CLA_NOT_SUPPORTED = 28,         // (6E00) CLA not supported
  DF_WRONG_RESPONSE_LEN = 29,
  DF_WRONG_RESPONSE_CMAC = 30,
  DF_WRONG_RNDA = 31,
  DF_CMD_CTR_OVERFLOW = 32,
  DF_UNKNOWN_ERROR = 33,
  DF_SDM_NOT_IMPLEMENTED_IN_LIB = 34,
  DUPLICATE_ERROR = 35,          // (91DE) File or application already exists
  OUT_OF_EEPROM_ERROR = 36,      // (910E) No more memory available
  APPLICATION_NOT_FOUND = 0xA0,  // (91A0) APPLICATION_NOT_FOUND
  DF_STATUS_MIFARE_NACK = 0xFF   // A MIFARE PICC responded with NAK
};

enum DF_KeyType : byte {
  DF_KEY_DES_2K3DES = 0x00,  // Bits 7-6 = 00
  DF_KEY_3K3DES = 0x40,      // Bits 7-6 = 01
  DF_KEY_AES = 0x80,         // Bits 7-6 = 10
  DF_KEY_UNKNOWN = 0xFF
};

enum DF_AuthMode : byte {
  DF_AUTH_NONE = 0,
  DF_AUTH_LEGACY_DES = 1,  // CMD 0x0A
  DF_AUTH_ISO_3DES = 2,    // CMD 0x1A
  DF_AUTH_EV1_AES = 3,     // CMD 0xAA
  DF_AUTH_EV2_AES = 4      // CMD 0x71 / 0x77
};

enum DF_CommMode : byte {
  DF_COMM_PLAIN = 0x00,
  DF_COMM_MAC = 0x01,
  DF_COMM_ENC = 0x03  // Full Encryption (Secured)
};

enum DF_FileType : byte {
  DF_FILE_STANDARD_DATA = 0x00,
  DF_FILE_BACKUP_DATA = 0x01,
  DF_FILE_VALUE = 0x02,
  DF_FILE_LINEAR_RECORD = 0x03,
  DF_FILE_CYCLIC_RECORD = 0x04,
  DF_FILE_TRANSACTION_MAC = 0x05,
  DF_FILE_UNKNOWN = 0xFF
};

// ============================================================================
// Data Structures
// ============================================================================
struct DF_VersionInfo {
  // Frame 1: Hardware Information (7 Bytes)
  byte hwVendorID;
  byte hwType;
  byte hwSubType;
  byte hwMajorVersion;
  byte hwMinorVersion;
  byte hwStorageSizeRaw;
  byte hwProtocol;

  // Frame 2: Software Information (7 Bytes)
  byte swVendorID;
  byte swType;
  byte swSubType;
  byte swMajorVersion;  // 1 = EV1, 2 = EV2, 3 = EV3
  byte swMinorVersion;
  byte swStorageSizeRaw;
  byte swProtocol;

  // Frame 3: Production Information (14 Bytes)
  byte uid[7];
  byte batchNumber[5];
  byte productionWeek;  // BCD coded
  byte productionYear;  // BCD coded

  // Decoded helper values
  uint32_t storageSizeBytes;
  bool isValid;
};

struct DF_KeySettings {
  byte rawSettingsByte;  // Byte 0: Key Settings
  byte rawMaxKeysByte;   // Byte 1: Key Type (bits 7-6) + Max Keys (bits 3-0)

  // Decoded Key Settings flags
  bool allowMasterKeyChange;   // Bit 0: 1 = Master key changeable, 0 = frozen
  bool freeDirectoryList;      // Bit 1: 1 = GetAppIDs/GetFileIDs free, 0 = auth required
  bool freeCreateDelete;       // Bit 2: 1 = Create/Delete free, 0 = master key required
  bool allowConfigChange;      // Bit 3: 1 = KeySettings changeable, 0 = frozen
  byte changeKeyAccessRights;  // Bits 7-4: 0x0..0xD = specific key, 0xE = same key, 0xF = frozen

  // Decoded Key Info
  DF_KeyType keyType;  // DES/2K3DES, 3K3DES, or AES
  uint8_t maxKeys;     // Number of keys (1..14)
  bool isValid;
};

struct DF_KeySettingsEx {
  DF_KeySettings base;       // Standard 2-Byte KeySettings & decoded flags
  bool hasKeySets;           // True if 6-byte extended response was returned
  byte aksVersion;           // Byte 2: Application Key Set Version
  uint8_t maxKeySets;        // Byte 3: Maximum number of key sets (2..16)
  uint8_t maxKeySize;        // Byte 4: Maximum key size in bytes (16 or 24)
  byte rollKeyAccessRights;  // Byte 5: Key number authorized to roll key sets (0x0..0xF)
  bool isValid;
};

struct DF_SessionState {
  DF_AuthMode authMode;
  byte authenticatedKeyNo;
  uint32_t selectedAppID;  // 0x000000 = PICC Master Level

  // EV1 / ISO Session Data
  byte sessionKey[16];
  byte iv[16];

  // EV2 Secure Messaging Data
  byte sesAuthEncKey[16];
  byte sesAuthMacKey[16];
  byte transactionID[4];  // TI (4 bytes)
  uint16_t cmdCounter;    // CmdCtr (2 bytes)
};

struct DF_ApplicationList {
  uint32_t appIDs[DF_MAX_APP_IDS];  // 24-bit AIDs decoded from LSB
  uint8_t count;                    // Number of applications found
  bool isValid;                     // True if getApplicationIDs() succeeded
};

struct DF_FileList {
  byte fileIDs[DF_MAX_FILE_IDS];
  uint8_t count;
  bool isValid;
};

struct DF_FileSettings {
  byte fileID;
  DF_FileType fileType;
  DF_CommMode commMode;

  // Decoded 16-bit Access Rights (each 4-bit nibble: 0x0..0xD = Key#, 0xE = Free, 0xF = Never)
  uint16_t rawAccessRights;
  byte readAccess;
  byte writeAccess;
  byte readWriteAccess;
  byte changeAccess;

  // Type 0x00 (Standard) & 0x01 (Backup)
  uint32_t fileSize;

  // Type 0x02 (Value)
  int32_t lowerLimit;
  int32_t upperLimit;
  int32_t limitedCreditValue;
  bool limitedCreditEnabled;

  // Type 0x03 (Linear Record) & 0x04 (Cyclic Record)
  uint32_t recordSize;
  uint32_t maxRecords;
  uint32_t currentRecords;

  bool isValid;
};

// ============================================================================
// Decoupled 7-Key Configuration Structure for Custom SDM Provisioning
// ============================================================================
struct DF_SdmKeySet {
  std::array<const byte*, 7> keys{};  // Pointers to 7 x 16-byte AES-128 keys (Slot 0..6)
  std::array<byte, 7> versions{};     // Key versions (e.g. 0x10..0x16)
};

// Proximity Check Feature
struct DF_PreparePC_Response {
  uint8_t status;
  uint8_t option;
  uint16_t publishedResponseTime;
  uint8_t extra[8];
  uint8_t extraLength;
};

// ============================================================================
// DESFire_AC Class Declaration
// ============================================================================
class DESFire_AC {
private:
  Adafruit_PN532* _nfc;
  bool _debugPrint;

  // Debug & Communication Helpers
  void printHex(const byte* buffer, uint16_t bufferSize);
  DF_StatusCode interpretErrorCode(const byte* sw1_2);
  DF_StatusCode basicTransceive(byte* sendData, byte sendLen, byte* backData, byte* backLen);
  uint32_t decodeStorageSize(byte storageByte);

  // used in authentication
  void rotateLeft(byte* data, uint8_t len);
  void rotateRight(byte* data, uint8_t len);
  bool aesCbcCrypt(bool encrypt, const byte* key, byte* iv, const byte* input, byte* output, size_t length);

  void generateCmacSubkeys(const byte* key, byte* k1, byte* k2);
  bool aesCmac(const byte* key, byte* iv, const byte* input, size_t length, byte* macOut16);
  void updateSessionIvTx(byte cmd, const byte* payload, size_t payloadLen, byte* macOut8 = nullptr);
  DF_StatusCode verifyAndUpdateSessionIvRx(const byte* rxPayload, size_t rxPayloadLen, const byte* rxMac8);
  uint32_t calculateDesfireCrc32(const byte* data, size_t length, uint32_t initialCrc = 0xFFFFFFFF);

  void desBlockCrypt(bool encrypt, const byte* key8, const byte* input8, byte* output8);
  void des3BlockCrypt(bool encrypt, const byte* key16, const byte* input8, byte* output8);
  bool des3CbcCrypt(bool encrypt, const byte* key16, byte* iv8, const byte* input, byte* output, size_t length);

  // AuthenticateEv2First
  bool deriveEv2SessionKeys(const byte* key16, const byte* rndA16, const byte* rndB16);
  DF_StatusCode transceiveEV2(byte cmd, const byte* cmdHeader, size_t headerLen,
                              const byte* plainData, size_t plainDataLen,
                              DF_CommMode commMode,
                              byte* rxPlainOut = nullptr, size_t* rxPlainLenOut = nullptr, size_t maxRxOut = 0);

  // Internal Little-Endian (LSB) Converters
  uint16_t uint16FromLsb(const byte* input);
  void uint16ToLsb(uint16_t value, byte* output);

  uint32_t uint24FromLsb(const byte* input);
  void uint24ToLsb(uint32_t value, byte* output);
  int32_t int32FromLsb(const byte* input);
  void int32ToLsb(int32_t value, byte* output);

public:

  // Standard Factory Default Keys (16 zero bytes)
  static constexpr byte DEFAULT_AES_KEY[16] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  };

  static constexpr byte DEFAULT_DES_KEY[16] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  };

  public:

  // ==========================================================================
  // Library Version Information (Semantic Versioning: Major.Minor.Build)
  // ==========================================================================
  static constexpr uint8_t LIB_VERSION_MAJOR = 1;
  static constexpr uint8_t LIB_VERSION_MINOR = 0;
  static constexpr uint8_t LIB_VERSION_BUILD = 1;
  static constexpr char    LIB_VERSION_STR[] = "1.0.1";

  static uint8_t getVersionMajor() { return LIB_VERSION_MAJOR; }
  static uint8_t getVersionMinor() { return LIB_VERSION_MINOR; }
  static uint8_t getVersionBuild() { return LIB_VERSION_BUILD; }
  static const char* getVersionString() { return LIB_VERSION_STR; }

  // Public Card & Session Data
  DF_VersionInfo versionInfo;
  DF_KeySettings keySettings;
  DF_SessionState session;
  DF_ApplicationList appList;
  DF_FileList fileList;
  DF_FileSettings fileSettings;

  // Constructor
  DESFire_AC(Adafruit_PN532* nfcInstance, bool debugPrint = false);

  // Configuration & Session Management
  void setDebugPrint(bool enable);
  void resetSession();
  void setDebugMode(bool enable);
  const char* getStatusMessage(DF_StatusCode status);

  // PICC & Application Level Commands (Plain)
  DF_StatusCode plainGetVersion();
  DF_StatusCode plainGetFreeMemory(uint32_t* freeMemoryBytes);
  DF_StatusCode plainGetKeySettings();
  DF_StatusCode plainGetApplicationIDs();
  DF_StatusCode plainSelectApplication(uint32_t appID);
  DF_StatusCode plainGetFileIDs();
  DF_StatusCode plainGetFileSettings(byte fileID);
  DF_StatusCode plainCreateApplication(uint32_t appID, byte keySettings, byte maxKeys, DF_KeyType keyType = DF_KEY_AES);
  DF_StatusCode plainCreateStdDataFile(byte fileID, DF_CommMode commMode, uint16_t accessRights, uint32_t fileSize);
  DF_StatusCode plainWriteData(byte fileID, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode plainReadData(byte fileID, uint32_t offset, uint32_t length, byte* buffer, uint32_t* bytesRead);
  DF_StatusCode plainDeleteFile(byte fileID);
  DF_StatusCode plainDeleteApplication(uint32_t appID);
  DF_StatusCode formatPICC();
  DF_StatusCode readSignature(byte* sigOut56, uint8_t* sigLen = nullptr);
  bool verifyOriginalitySignature(const byte* uid7, const byte* sig56, const byte* nxpPubKey57);
  // Automatic NXP Originality Check (reads version, signature & verifies against NXP EV1/EV2/EV3 keys)
  DF_StatusCode checkOriginality(bool* isGenuineOut);
  // WARNING: Irreversibly enables 4-byte Random UID on the PICC (Bit 1 = 0x02, keeps Format PICC enabled)
  DF_StatusCode enableRandomUid();

  // Key Management, File Settings & Real Card UID (EV1 AES Mode)
  DF_StatusCode changeAesKey(byte targetKeyNo, const byte* newKey16, const byte* oldKey16 = nullptr, byte keyVersion = 0x01);
  DF_StatusCode changeKeySettings(byte newSettings);
  DF_StatusCode changeFileSettings(byte fileID, DF_CommMode newCommMode, uint16_t newAccessRights);
  DF_StatusCode getCardUid(byte* uid7Out);
  DF_StatusCode getKeyVersion(byte keyNo, byte* versionOut);

  // EV1 AES Auth (0xAA)
  DF_StatusCode authenticateAES(byte keyNo, const byte* key16);  // this is using the 0xAA command

  DF_StatusCode authenticateIsoDes(byte keyNo, const byte* key16);  // ISO 2K3DES Authentication (0x1A) - Standard for Factory DES/2K3DES Keys

  DF_StatusCode changePiccKeyDesToAes(const byte* newAesKey16, byte keyVersion = 0x01);
  DF_StatusCode changePiccKeyAesToDes(const byte* newDesKey16);

  // AuthenticateEv2First
  DF_StatusCode authenticateEV2First(byte keyNo, const byte* key16);     // 0x71
  DF_StatusCode authenticateEV2NonFirst(byte keyNo, const byte* key16);  // 0x77

  bool runCmacSelfTest();
  DF_StatusCode macWriteData(byte fileID, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode macReadData(byte fileID, uint32_t offset, uint32_t length, byte* buffer, uint32_t* bytesRead);
  // Secured / Encrypted File Read & Write (EV1 AES Mode)
  DF_StatusCode encWriteData(byte fileID, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode encReadData(byte fileID, uint32_t offset, uint32_t length, byte* buffer, uint32_t* bytesRead);
  // Unified Auto-Mode File Read & Write (automatically selects Plain, MAC, or Secured)
  DF_StatusCode writeData(byte fileID, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode readData(byte fileID, uint32_t offset, uint32_t length, byte* buffer, uint32_t* bytesRead);

  // Backup Data Files & Transaction Control
  DF_StatusCode plainCreateBackupDataFile(byte fileID, DF_CommMode commMode, uint16_t accessRights, uint32_t fileSize);
  DF_StatusCode commitTransaction();
  DF_StatusCode abortTransaction();

  // Value Files (0xCC, 0x6C, 0x0C, 0xDC)
  DF_StatusCode plainCreateValueFile(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                     int32_t lowerLimit, int32_t upperLimit, int32_t initialValue,
                                     bool limitedCreditEnabled = false);
  DF_StatusCode getValue(byte fileID, int32_t* value);
  DF_StatusCode credit(byte fileID, int32_t amount);
  DF_StatusCode debit(byte fileID, int32_t amount);

  // Record Files (0xC1 Linear, 0xC0 Cyclic, 0x3B WriteRecord, 0xBB ReadRecords, 0xEB ClearRecordFile)
  DF_StatusCode plainCreateLinearRecordFile(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                            uint32_t recordSize, uint32_t maxRecords);
  DF_StatusCode plainCreateCyclicRecordFile(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                            uint32_t recordSize, uint32_t maxRecords);
  DF_StatusCode writeRecord(byte fileID, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode updateRecord(byte fileID, uint32_t recordNo, uint32_t offset, uint32_t length, const byte* data);
  DF_StatusCode readRecords(byte fileID, uint32_t recordOffset, uint32_t recordCount, byte* buffer, uint32_t* bytesRead);
  DF_StatusCode clearRecordFile(byte fileID);

  DF_StatusCode createTransactionMacFile(byte fileID, DF_CommMode commMode, byte readAccess, byte changeAccess,
                                         const byte* tmacKey16, byte tmacKeyVersion = 0x01);
  // Extended CommitTransaction (EV2/EV3): optionally returns 12-byte [TMC(4) || TMAC(8)] directly!
  DF_StatusCode commitTransaction(bool returnTmac, byte* tmacOut12);
  // Backoffice Verification of 8-byte Transaction MAC against UID, AID, TMC, TxData & Secret TMAC Key
  bool verifyTransactionMac(const byte* uid7, uint32_t appID, uint32_t tmc,
                            const byte* txData, size_t txDataLen,
                            const byte* secretTmacKey16, const byte* expectedTmac8);


  uint32_t uint32FromLsb(const byte* input);
  void uint32ToLsb(uint32_t value, byte* output);

  // Key Rolling Feature
  DF_StatusCode plainCreateApplicationEx(uint32_t appID, byte keySettings, byte maxKeys, DF_KeyType keyType, byte maxKeySets, byte rollKeyAccess, byte aksVersion, byte maxKeySize);

  DF_KeySettingsEx keySettingsEx;
  DF_StatusCode plainGetKeySettingsEx();
  DF_StatusCode getKeySetVersions(byte* versionsOut, size_t maxLen, size_t* outLen);

  DF_StatusCode initializeKeySet(byte keySetNo, DF_KeyType keyType);
  DF_StatusCode changeAesKeySet(byte keySetNo, byte keyNo, const byte* newKey16, const byte* oldKey16, byte keyVersion);
  DF_StatusCode finalizeKeySet(byte keySetNo, byte keySetVersion);
  DF_StatusCode rollKeySet(byte keySetNo);

  // ==========================================================================
  // NFC Forum Type 4 Tag (NDEF) Support (Smartphone-readable URLs & Text)
  // ==========================================================================
  DF_StatusCode createApplicationIso(uint32_t appID, byte keySettings, byte maxKeys, DF_KeyType keyType,
                                     uint16_t isoFileID, const byte* dfName, size_t dfNameLen,
                                     bool enableSdm = false);

  DF_StatusCode createStdDataFileIso(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                     uint32_t fileSize, uint16_t isoFileID, bool enableSdm = false);

  DF_StatusCode createStdDataFileIsoSdm(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                        uint32_t fileSize, uint16_t isoFileID,
                                        byte sdmOptions, uint16_t sdmAccessRights,
                                        uint32_t uidOffset, uint32_t ctrOffset,
                                        uint32_t macInputOffset, uint32_t macOffset);

  DF_StatusCode formatNdefUri(const char* uri, bool readOnlyForPhones = true, uint16_t maxNdefFileSize = 512);
  DF_StatusCode formatNdefText(const char* text, const char* langCode = "en",
                               bool readOnlyForPhones = true, uint16_t maxNdefFileSize = 512);
  DF_StatusCode readNdefMessage(char* outText, size_t maxOutLen, size_t* actualLen = nullptr);

  // ==========================================================================
  // Secure Dynamic Messaging (SDM)
  // ==========================================================================

  // Settings for Plaintext UID + Counter
  DF_StatusCode changeFileSettingsSdm(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                      byte sdmOptions, uint16_t sdmAccessRights,
                                      uint32_t uidOffset, uint32_t ctrOffset,
                                      uint32_t macInputOffset, uint32_t macOffset);

  // Settings for Encrypted PICC Data (UID + Counter)
  DF_StatusCode changeFileSettingsSdmEncPicc(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                             byte sdmOptions, uint16_t sdmAccessRights,
                                             uint32_t piccDataOffset,
                                             uint32_t macInputOffset, uint32_t macOffset);

  // Settings for Encrypted File Data + PICC Data (UID + Counter)
  DF_StatusCode changeFileSettingsSdmEncFile(byte fileID, DF_CommMode commMode, uint16_t accessRights,
                                             byte sdmOptions, uint16_t sdmAccessRights,
                                             uint32_t piccDataOffset,
                                             uint32_t encOffset, uint32_t encLength,
                                             uint32_t macInputOffset, uint32_t macOffset);

  // Custom Keys for SDM
  DF_StatusCode applyCustomSdmKeysToCurrentApp(const DF_SdmKeySet& customKeys);
  DF_StatusCode formatNdefSdmUri(const char* baseUrl, bool readOnlyForPhones = true,
                                 uint16_t maxNdefFileSize = 256, byte sdmMacKeyNo = 0x00,
                                 const DF_SdmKeySet* customKeys = nullptr);
  DF_StatusCode formatNdefSdmEncryptedPiccUri(const char* baseUrl, bool readOnlyForPhones = true,
                                              uint16_t maxNdefFileSize = 256,
                                              byte sdmMetaKeyNo = 0x00, byte sdmMacKeyNo = 0x00,
                                              const DF_SdmKeySet* customKeys = nullptr);
  DF_StatusCode formatNdefSdmEncryptedFileUri(const char* baseUrl, const char* secretPayload16,
                                              bool readOnlyForPhones = true,
                                              uint16_t maxNdefFileSize = 256,
                                              byte sdmMetaKeyNo = 0x00, byte sdmMacKeyNo = 0x00,
                                              const DF_SdmKeySet* customKeys = nullptr);
 
  // ==========================================================================
  // Tutorial & Didactic Debug Methods (implemented in DESFire_AC_Debug.cpp)
  // ==========================================================================
  DF_StatusCode plainCreateApplicationDebug(uint32_t appID, byte keySettings, byte maxKeys,
                                              DF_KeyType keyType = DF_KEY_AES);
  DF_StatusCode selectApplicationDebug(uint32_t appID);
  DF_StatusCode createStdDataFileDebug(byte fileID, DF_CommMode commMode,
                                       uint16_t accessRights, uint32_t fileSize);
  DF_StatusCode writeStandardFileDebug(byte fileID, uint32_t offset, uint32_t length,
                                       const byte* data, DF_CommMode commMode);
  DF_StatusCode readStandardFileDebug(byte fileID, uint32_t offset, uint32_t length,
                                      byte* outBuffer, DF_CommMode commMode);
  DF_StatusCode authenticateAESDebug(byte keyNo, const byte* key);
  DF_StatusCode changeAesKeyDebug(byte targetKeyNo, const byte* newKey16,
                                  const byte* oldKey16 = nullptr, byte keyVersion = 0x01);
  DF_StatusCode authenticateEV2FirstDebug(byte keyNo, const byte* key16);


};

#endif  // DESFIRE_AC_H
