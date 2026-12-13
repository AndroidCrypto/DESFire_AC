/*
  DESFire_AC Library - Example 02: Application Setup & AES Key Management
  =======================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Creates an isolated demo application (AID 0x200002) with 5 AES-128 keys,
  rotates all keys with versions, tests EV1 AES (0xAA), EV2 First (0x71),
  and EV2 Non-First (0x77) authentication, reads key versions, and restores
  default zero keys. Does not format the PICC or touch other applications.
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 02: Application & Keys";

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

// ============================================================================
// Isolated Demo Application & Role-Separated AES-128 Keys
// ============================================================================
constexpr uint32_t DEMO_APP_ID = 0x200002;

constexpr std::array<byte, 16> DEMO_KEY0_MASTER = { { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                      0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x00 } };
constexpr std::array<byte, 16> DEMO_KEY1_RW = { { 0x11, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                  0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x11 } };
constexpr std::array<byte, 16> DEMO_KEY2_READ = { { 0x22, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                    0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x22 } };
constexpr std::array<byte, 16> DEMO_KEY3_WRITE = { { 0x33, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                     0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x33 } };
constexpr std::array<byte, 16> DEMO_KEY4_CHANGE = { { 0x44, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                      0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x44 } };

bool checkStatus(const char* stepLabel, DF_StatusCode status) {
  if (status == DF_STATUS_OK) {
    Serial.printf("[OK]   %s\n", stepLabel);
    return true;
  }
  Serial.printf("[FAIL] %s -> %s\n", stepLabel, desfire.getStatusMessage(status));
  return false;
}

// ============================================================================
// Helper: Remove previous DEMO_APP_ID cleanly if present
// ============================================================================
void removeOldDemoAppIfPresent(DESFire_AC& df) {
  df.plainSelectApplication(0x000000);
  if (df.plainGetApplicationIDs() != DF_STATUS_OK) return;

  for (uint8_t i = 0; i < df.appList.count; i++) {
    if (*(df.appList.appIDs + i) == DEMO_APP_ID) {
      Serial.println("[INFO] Previous demo app 0x200002 found -> removing for clean start...");
      if (df.authenticateIsoDes(0x00, DESFire_AC::DEFAULT_DES_KEY) != DF_STATUS_OK) {
        df.authenticateAES(0x00, DESFire_AC::DEFAULT_AES_KEY);
      }
      df.plainDeleteApplication(DEMO_APP_ID);
      break;
    }
  }
}

// ============================================================================
// Example Workflow (executed once per card tap)
// ============================================================================
void runExampleWorkflow(DESFire_AC& df) {
  const std::array<const byte*, 5> customKeys = { { DEMO_KEY0_MASTER.data(),
                                                    DEMO_KEY1_RW.data(),
                                                    DEMO_KEY2_READ.data(),
                                                    DEMO_KEY3_WRITE.data(),
                                                    DEMO_KEY4_CHANGE.data() } };
  const std::array<byte, 5> keyVersions = { { 0x10, 0x11, 0x12, 0x13, 0x14 } };

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 1: CREATE & SELECT DEMO APPLICATION (AID 0x200002, 5 AES-128 KEYS)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  removeOldDemoAppIfPresent(df);

  // KeySettings 0x0F: MasterKey changeable, free directory list, free create/delete, config changeable
  if (!checkStatus("Create Application 0x200002", df.plainCreateApplication(DEMO_APP_ID, 0x0F, 5, DF_KEY_AES))) {
    return;
  }
  if (!checkStatus("Select Application 0x200002", df.plainSelectApplication(DEMO_APP_ID))) {
    return;
  }
  if (!checkStatus("Read Application KeySettings", df.plainGetKeySettings())) {
    return;
  }
  Serial.printf("       Settings byte: 0x%02X | MaxKeys: %u | KeyType: AES-128\n",
                df.keySettings.rawSettingsByte, df.keySettings.maxKeys);

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: ROTATE ALL 5 KEYS FROM FACTORY ZERO TO CUSTOM KEYS (VER 0x10..0x14)");
  Serial.println("--------------------------------------------------------------------------------");

  for (byte k = 0; k < 5; k++) {
    const byte* activeMaster = (k == 0) ? DESFire_AC::DEFAULT_AES_KEY : customKeys[0];
    if (!checkStatus("Auth Master Key #0 (EV1 AES)", df.authenticateAES(0x00, activeMaster))) {
      return;
    }
    std::array<char, 48> label{};
    snprintf(label.data(), label.size(), "ChangeKey #%u -> Custom (Ver 0x%02X)", k, keyVersions[k]);
    if (!checkStatus(label.data(), df.changeAesKey(k, customKeys[k], DESFire_AC::DEFAULT_AES_KEY, keyVersions[k]))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 3: VERIFY EV1 AES (0xAA), EV2 FIRST (0x71), EV2 NON-FIRST (0x77) & VERSIONS");
  Serial.println("--------------------------------------------------------------------------------");

  for (byte k = 0; k < 5; k++) {
    std::array<char, 48> ev1Label{};
    snprintf(ev1Label.data(), ev1Label.size(), "EV1 AES Auth (0xAA) with Key #%u", k);
    if (!checkStatus(ev1Label.data(), df.authenticateAES(k, customKeys[k]))) {
      return;
    }

    byte ver = 0x00;
    std::array<char, 48> ev2Label{};
    snprintf(ev2Label.data(), ev2Label.size(), "EV2 First Auth (0x71) + GetKeyVersion #%u", k);
    DF_StatusCode st = df.authenticateEV2First(k, customKeys[k]);
    if (st == DF_STATUS_OK) st = df.getKeyVersion(k, &ver);
    if (!checkStatus(ev2Label.data(), st)) {
      return;
    }
    Serial.printf("       Key #%u reported version: 0x%02X\n", k, ver);
  }

  // Switch active role within the same EV2 session without starting a new TI
  if (!checkStatus("EV2 Non-First Auth (0x77) switch to Key #1", df.authenticateEV2NonFirst(0x01, customKeys[1]))) {
    return;
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 4: RESTORE ALL 5 KEYS BACK TO DEFAULT ZERO AES KEY");
  Serial.println("--------------------------------------------------------------------------------");

  if (!checkStatus("Re-select Application 0x200002", df.plainSelectApplication(DEMO_APP_ID))) {
    return;
  }

  for (int k = 4; k >= 0; k--) {
    DF_StatusCode authSt = (k > 0) ? df.authenticateEV2First(0x00, customKeys[0])
                                   : df.authenticateAES(0x00, customKeys[0]);
    if (!checkStatus((k > 0) ? "Auth Master Key #0 (EV2 First)" : "Auth Master Key #0 (EV1 AES)", authSt)) {
      return;
    }
    std::array<char, 48> label{};
    snprintf(label.data(), label.size(), "Restore Key #%d -> Default Zero AES Key", k);
    if (!checkStatus(label.data(), df.changeAesKey((byte)k, DESFire_AC::DEFAULT_AES_KEY, customKeys[k], 0x00))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 02 COMPLETED!");
  Serial.println("--------------------------------------------------------------------------------");
}

// ============================================================================
// Arduino Setup
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println(PROGRAM_VERSION);
  Serial.printf("This sketch is running on platform %s\n", PROCESSOR_NAME);

  pinMode(NFC_IRQ, INPUT_PULLUP);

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
  Serial.println("\n[READY] Please place a DESFire card on the reader...");
}
// ============================================================================
// Arduino Main Loop
// ============================================================================
void loop() {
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