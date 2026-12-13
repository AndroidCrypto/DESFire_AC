/*
  DESFire_AC Library - Example 01: Card Inventory & Interrupt-Toggled Format
  ==========================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Inspects PICC version, memory, UID, NXP originality signature, applications,
  and files. Press the BOOT button (GPIO 0) at any time to toggle FormatPICC
  between false (default, read-only inventory) and true (erase card on tap).
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 01: Card Inventory & Format";

// BOOT button pin (GPIO 0 on both ESP32 Classic and ESP32-S3, active LOW)
constexpr uint8_t BOOT_BUTTON_PIN = 0;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 250;

volatile bool bootButtonPressedFlag = false;
volatile uint32_t lastBootIsrMs = 0;
bool formatPiccEnabled = false;  // Default: false = read-only inventory

// ============================================================================
// Board-Specific SPI Pin Configuration (ESP32 vs. ESP32-S3)
// ============================================================================
#if defined(CONFIG_IDF_TARGET_ESP32) || (defined(ARDUINO_ARCH_ESP32) && !defined(CONFIG_IDF_TARGET_ESP32S2) && !defined(CONFIG_IDF_TARGET_ESP32S3) && !defined(CONFIG_IDF_TARGET_ESP32C3) && !defined(CONFIG_IDF_TARGET_ESP32C5) && !defined(CONFIG_IDF_TARGET_ESP32C6) && !defined(CONFIG_IDF_TARGET_ESP32H2))
#define NFC_SCK 32
#define NFC_MISO 33
#define NFC_MOSI 25
#define NFC_SS 26
#define NFC_IRQ 27
#define NFC_RES -1
#define PROCESSOR_NAME "ESP32"
#elif defined(CONFIG_IDF_TARGET_ESP32S3) || defined(__ESP32_S3__)
#define NFC_SCK 10
#define NFC_MISO 11
#define NFC_MOSI 12
#define NFC_SS 13
#define NFC_IRQ 16
#define NFC_RES -1
#define PROCESSOR_NAME "S3"
#endif

#include "Ada_PN532.h"
#include "DESFire_AC.h"

bool COMM_DEBUG_PRINT = false;  // Set to true for raw ISO 7816-4 TX/RX APDU hex dumps
DESFire_AC desfire(&nfc, COMM_DEBUG_PRINT);

static bool cardRunCompleted = false;
static bool waitForCardRemoval = false;

void IRAM_ATTR onBootButtonFalling() {
  uint32_t now = millis();
  if (now - lastBootIsrMs >= BUTTON_DEBOUNCE_MS) {
    lastBootIsrMs = now;
    bootButtonPressedFlag = true;
  }
}

// ============================================================================
// Helpers
// ============================================================================
void handleBootButtonToggle() {
  if (!bootButtonPressedFlag) return;
  bootButtonPressedFlag = false;

  formatPiccEnabled = !formatPiccEnabled;
  Serial.printf("\n[MODE] BOOT pressed -> FormatPICC on next tap: %s\n",
                formatPiccEnabled ? "TRUE (ERASE CARD!)" : "FALSE (Read-only inventory)");
}

const char* commModeToString(DF_CommMode mode) {
  switch (mode) {
    case DF_COMM_PLAIN: return "Plain";
    case DF_COMM_MAC: return "MAC";
    case DF_COMM_ENC: return "ENC";
    default: return "Unknown";
  }
}

const char* fileTypeToString(DF_FileType type) {
  switch (type) {
    case DF_FILE_STANDARD_DATA: return "Standard Data";
    case DF_FILE_BACKUP_DATA: return "Backup Data";
    case DF_FILE_VALUE: return "Value";
    case DF_FILE_LINEAR_RECORD: return "Linear Record";
    case DF_FILE_CYCLIC_RECORD: return "Cyclic Record";
    case DF_FILE_TRANSACTION_MAC: return "Transaction MAC";
    default: return "Unknown";
  }
}

// ============================================================================
// Example Workflow (executed once per card tap)
// ============================================================================
void runExampleWorkflow(DESFire_AC& df) {
  // Process any pending button press right before touching the card
  handleBootButtonToggle();

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 1: PICC VERSION, MEMORY & UID");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  df.plainSelectApplication(0x000000);

  if (df.plainGetVersion() != DF_STATUS_OK) {
    Serial.println("[FAIL] Could not read PICC version (is this a MIFARE DESFire card?).");
    return;
  }

  Serial.printf("Card Type        : MIFARE DESFire EV%u (HW %u.%u / SW %u.%u)\n",
                df.versionInfo.swMajorVersion,
                df.versionInfo.hwMajorVersion, df.versionInfo.hwMinorVersion,
                df.versionInfo.swMajorVersion, df.versionInfo.swMinorVersion);
  Serial.printf("Storage Capacity : %lu Bytes\n", (unsigned long)df.versionInfo.storageSizeBytes);

  uint32_t freeMem = 0;
  if (df.plainGetFreeMemory(&freeMem) == DF_STATUS_OK) {
    Serial.printf("Free Memory      : %lu Bytes\n", (unsigned long)freeMem);
  }

  bool isRandomUid = true;
  for (uint8_t i = 0; i < 7; i++) {
    if (*(df.versionInfo.uid + i) != 0x00) {
      isRandomUid = false;
      break;
    }
  }

  if (isRandomUid) {
    Serial.println("Version UID (7B) : 00 00 00 00 00 00 00 (Random UID enabled)");
  } else {
    Serial.print("Version UID (7B) : ");
    for (uint8_t i = 0; i < 7; i++) {
      Serial.printf("%02X ", *(df.versionInfo.uid + i));
    }
    Serial.println();
  }

  if (df.plainGetKeySettings() == DF_STATUS_OK) {
    const char* keyTypeName = (df.keySettings.keyType == DF_KEY_AES) ? "AES-128" : (df.keySettings.keyType == DF_KEY_3K3DES) ? "3K3DES"
                                                                                                                             : "DES/2K3DES";
    Serial.printf("PICC KeySettings : Raw=0x%02X | Auth=%s | MaxKeys=%u\n",
                  df.keySettings.rawSettingsByte, keyTypeName, df.keySettings.maxKeys);
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: NXP ORIGINALITY SIGNATURE CHECK (Read_Sig 0x3C)");
  Serial.println("--------------------------------------------------------------------------------");

  if (isRandomUid) {
    if (df.authenticateEV2First(0x00, DESFire_AC::DEFAULT_AES_KEY) != DF_STATUS_OK) {
      df.authenticateAES(0x00, DESFire_AC::DEFAULT_AES_KEY);
    }
  }

  bool isGenuine = false;
  DF_StatusCode origSt = df.checkOriginality(&isGenuine);
  if (origSt == DF_STATUS_OK) {
    Serial.printf("Originality      : %s\n",
                  isGenuine ? "GENUINE NXP SILICON (ECDSA signature valid)" : "INVALID SIGNATURE");
  } else {
    Serial.printf("Originality      : Skipped (%s)\n", df.getStatusMessage(origSt));
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 3: APPLICATIONS & FILES INVENTORY");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  DF_StatusCode appSt = df.plainGetApplicationIDs();
  if (appSt != DF_STATUS_OK) {
    Serial.printf("[INFO] Could not list applications: %s\n", df.getStatusMessage(appSt));
  } else if (df.appList.count == 0) {
    Serial.println("No user applications present on card.");
  } else {
    Serial.printf("Found %u application(s):\n", df.appList.count);
    for (uint8_t a = 0; a < df.appList.count; a++) {
      uint32_t aid = *(df.appList.appIDs + a);
      Serial.printf("\n  [App %u] AID: 0x%06lX", a + 1, (unsigned long)aid);

      if (df.plainSelectApplication(aid) != DF_STATUS_OK) {
        Serial.println(" (Select failed)");
        continue;
      }

      if (df.plainGetKeySettings() == DF_STATUS_OK) {
        const char* authName = (df.keySettings.keyType == DF_KEY_AES) ? "AES-128" : (df.keySettings.keyType == DF_KEY_3K3DES) ? "3K3DES"
                                                                                                                              : "DES/2K3DES";
        Serial.printf(" | Auth: %s | Keys: %u", authName, df.keySettings.maxKeys);
      }
      Serial.println();

      if (df.plainGetFileIDs() != DF_STATUS_OK || df.fileList.count == 0) {
        Serial.println("    -> (No files or directory locked)");
        continue;
      }

      for (uint8_t f = 0; f < df.fileList.count; f++) {
        byte fid = *(df.fileList.fileIDs + f);
        if (df.plainGetFileSettings(fid) != DF_STATUS_OK) {
          Serial.printf("    -> File 0x%02X : Settings locked/error\n", fid);
          continue;
        }
        const DF_FileSettings& fs = df.fileSettings;
        Serial.printf("    -> File 0x%02X : %-15s | Comm: %-5s | AR: 0x%04X",
                      fid, fileTypeToString(fs.fileType), commModeToString(fs.commMode), fs.rawAccessRights);
        if (fs.fileType == DF_FILE_STANDARD_DATA || fs.fileType == DF_FILE_BACKUP_DATA) {
          Serial.printf(" | Size: %lu B", (unsigned long)fs.fileSize);
        } else if (fs.fileType == DF_FILE_VALUE) {
          Serial.printf(" | Limits: [%ld .. %ld]", (long)fs.lowerLimit, (long)fs.upperLimit);
        } else if (fs.fileType == DF_FILE_LINEAR_RECORD || fs.fileType == DF_FILE_CYCLIC_RECORD) {
          Serial.printf(" | Recs: %lu/%lu (%lu B each)",
                        (unsigned long)fs.currentRecords,
                        (unsigned long)fs.maxRecords,
                        (unsigned long)fs.recordSize);
        }
        Serial.println();
      }
    }
  }

  // Re-check BOOT button right before executing FormatPICC so user can abort in time
  handleBootButtonToggle();

  if (formatPiccEnabled) {
    Serial.println("\n--------------------------------------------------------------------------------");
    Serial.println("STEP 4: FORMAT PICC (0xFC)");
    Serial.println("--------------------------------------------------------------------------------");
    df.plainSelectApplication(0x000000);
    DF_StatusCode authSt = df.authenticateIsoDes(0x00, DESFire_AC::DEFAULT_DES_KEY);
    if (authSt != DF_STATUS_OK) {
      authSt = df.authenticateAES(0x00, DESFire_AC::DEFAULT_AES_KEY);
    }
    if (authSt == DF_STATUS_OK) {
      DF_StatusCode fmtSt = df.formatPICC();
      Serial.printf("FormatPICC       : %s\n", df.getStatusMessage(fmtSt));
      if (fmtSt == DF_STATUS_OK) {
        uint32_t freeAfter = 0;
        if (df.plainGetFreeMemory(&freeAfter) == DF_STATUS_OK) {
          Serial.printf("Free After Format: %lu Bytes\n", (unsigned long)freeAfter);
        }
      }
    } else {
      Serial.printf("PICC Auth failed : %s\n", df.getStatusMessage(authSt));
    }
    // Automatically disarm FormatPICC after execution to prevent accidental double wipes
    formatPiccEnabled = false;
    Serial.println("[MODE] FormatPICC auto-reset to FALSE (Read-only inventory).");
  }
  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 01 COMPLETED!");
  Serial.println("--------------------------------------------------------------------------------");
}
// ============================================================================
// Arduino Setup
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(PROGRAM_VERSION);
  Serial.printf("This sketch is running on platform %s\n", PROCESSOR_NAME);
  pinMode(NFC_IRQ, INPUT_PULLUP);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BOOT_BUTTON_PIN), onBootButtonFalling, FALLING);
  if (initNfc()) {
    Serial.println("NFC Reader is initialized.");
  } else {
    Serial.println("ERROR: NFC Reader initialization failed. System halting.");
    while (1)
      ;
  }
  Serial.printf("DESFire_AC Library v%s (Major: %u, Minor: %u, Build: %u)\n",
                desfire.getVersionString(),
                desfire.getVersionMajor(),
                desfire.getVersionMinor(),
                desfire.getVersionBuild());
  Serial.println("[MODE] Press BOOT (GPIO 0) anytime to toggle FormatPICC (default: FALSE).");
  Serial.println("\n[READY] Please place a DESFire card on the reader...");
}
// ============================================================================
// Arduino Main Loop
// ============================================================================
void loop() {
  handleBootButtonToggle();
  static uint32_t lastNfcPollMs = 0;
  if (cardRunCompleted) {
    cardRunCompleted = false;
    waitForCardRemoval = true;
    Serial.println("\n>> Please remove the card from the reader...");
    return;
  }
  if (waitForCardRemoval) {
    if (millis() - lastNfcPollMs >= 200) {
      lastNfcPollMs = millis();
      if (desfire.plainGetVersion() != DF_STATUS_OK) {
        waitForCardRemoval = false;
        desfire.resetSession();
        Serial.println("\n[READY] Card removed. Please place a DESFire card on the reader...");
      }
    }
    return;
  }
  if (millis() - lastNfcPollMs >= 150) {
    lastNfcPollMs = millis();
    if (nfc.inListPassiveTarget()) {
      Serial.println("\n========================================");
      Serial.println(" Found a card! Running example...");
      Serial.println("========================================");
      runExampleWorkflow(desfire);
      cardRunCompleted = true;
    }
  }
}