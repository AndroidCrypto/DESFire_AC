/*
  DESFire_AC Library - Example 03: Standard Data Files (Plain, MAC & Encrypted)
  =============================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Creates an isolated demo application (AID 0x200003) with three 32-byte
  Standard Data Files (Plain, MAC, ENC), writes and reads data with role-based
  AES keys, prints Hex + ASCII payloads, and tests changeFileSettings (0xEEEE).
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 03: Standard Data File";

// ============================================================================
// Board-Specific SPI Pin Configuration (ESP32 vs. ESP32-S3)
// ============================================================================
#if defined(CONFIG_IDF_TARGET_ESP32) || (defined(ARDUINO_ARCH_ESP32) && !defined(CONFIG_IDF_TARGET_ESP32S2) && !defined(CONFIG_IDF_TARGET_ESP32S3) && !defined(CONFIG_IDF_TARGET_ESP32C3) && !defined(CONFIG_IDF_TARGET_ESP32C5) && !defined(CONFIG_IDF_TARGET_ESP32C6) && !defined(CONFIG_IDF_TARGET_ESP32H2))
  #define NFC_SCK  32
  #define NFC_MISO 33
  #define NFC_MOSI 25
  #define NFC_SS   26
  #define NFC_IRQ  27
  #define NFC_RES  -1
  #define PROCESSOR_NAME "ESP32"
#elif defined(CONFIG_IDF_TARGET_ESP32S3) || defined(__ESP32_S3__)
  #define NFC_SCK  10
  #define NFC_MISO 11
  #define NFC_MOSI 12
  #define NFC_SS   13
  #define NFC_IRQ  16
  #define NFC_RES  -1
  #define PROCESSOR_NAME "S3"
#endif

#include "Ada_PN532.h"
#include "DESFire_AC.h"

bool COMM_DEBUG_PRINT = false;  // Set to true for raw ISO 7816-4 TX/RX APDU hex dumps
DESFire_AC desfire(&nfc, COMM_DEBUG_PRINT);

static bool cardRunCompleted   = false;
static bool waitForCardRemoval = false;

constexpr uint32_t DEMO_APP_ID = 0x200003;
constexpr uint16_t DEMO_AR     = 0x2314;  // Read=Key2, Write=Key3, R&W=Key1, Change=Key4
constexpr uint32_t FILE_SIZE   = 32;

// ============================================================================
// Helpers: Status Output & Hex/ASCII Data Dump
// ============================================================================
bool checkStatus(const char* stepLabel, DF_StatusCode status) {
  if (status == DF_STATUS_OK) {
    Serial.printf("[OK]   %s\n", stepLabel);
    return true;
  }
  Serial.printf("[FAIL] %s -> %s\n", stepLabel, desfire.getStatusMessage(status));
  return false;
}

void printBufferHexAndAscii(const char* label, const byte* buf, size_t len) {
  Serial.printf("       %-10s HEX : ", label);
  for (size_t i = 0; i < len; i++) {
    Serial.printf("%02X ", *(buf + i));
  }
  Serial.println();

  Serial.printf("       %-10s STR : \"", label);
  for (size_t i = 0; i < len; i++) {
    byte b = *(buf + i);
    if (b == 0x00) break;
    Serial.print((b >= 0x20 && b <= 0x7E) ? (char)b : '.');
  }
  Serial.println("\"");
}

void removeOldDemoAppIfPresent(DESFire_AC& df) {
  df.plainSelectApplication(0x000000);
  if (df.plainGetApplicationIDs() != DF_STATUS_OK) return;

  for (uint8_t i = 0; i < df.appList.count; i++) {
    if (*(df.appList.appIDs + i) == DEMO_APP_ID) {
      Serial.println("[INFO] Previous demo app 0x200003 found -> removing for clean start...");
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
  const std::array<DF_CommMode, 3> modes = {{ DF_COMM_PLAIN, DF_COMM_MAC, DF_COMM_ENC }};
  const std::array<const char*, 3> names = {{ "Plain", "MAC", "ENC" }};

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 1: CREATE DEMO APPLICATION (0x200003) & 3 STANDARD DATA FILES (32 BYTES)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  removeOldDemoAppIfPresent(df);

  if (!checkStatus("Create Application 0x200003", df.plainCreateApplication(DEMO_APP_ID, 0x0F, 5, DF_KEY_AES))) {
    return;
  }
  if (!checkStatus("Select Application 0x200003", df.plainSelectApplication(DEMO_APP_ID))) {
    return;
  }

  for (uint8_t m = 0; m < 3; m++) {
    std::array<char, 48> label{};
    snprintf(label.data(), label.size(), "Create Std File 0x%02X (%s, 32B, AR 0x2314)", m, names[m]);
    if (!checkStatus(label.data(), df.plainCreateStdDataFile(m, modes[m], DEMO_AR, FILE_SIZE))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: WRITE (KEY #3), READ (KEY #2) & COMPARE WRITTEN VS. READ DATA");
  Serial.println("--------------------------------------------------------------------------------");

  for (uint8_t m = 0; m < 3; m++) {
    std::array<byte, FILE_SIZE> txData{};
    std::array<byte, FILE_SIZE> rxData{};
    uint32_t bytesRead = 0;
    snprintf((char*)txData.data(), txData.size(), "StdFile_%s_Hello_DESFire!", names[m]);

    Serial.printf("\n--- File 0x%02X (%s) ---\n", m, names[m]);
    if (!checkStatus("Auth Write Key #3 (EV1 AES)", df.authenticateAES(0x03, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Write 32 Bytes", df.writeData(m, 0, FILE_SIZE, txData.data()))) {
      return;
    }
    printBufferHexAndAscii("WRITTEN", txData.data(), FILE_SIZE);

    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Read 32 Bytes", df.readData(m, 0, FILE_SIZE, rxData.data(), &bytesRead))) {
      return;
    }
    printBufferHexAndAscii("READ", rxData.data(), bytesRead);

    bool match = (bytesRead == FILE_SIZE && memcmp(txData.data(), rxData.data(), FILE_SIZE) == 0);
    Serial.printf("       COMPARE   : %s\n", match ? "EXACT MATCH (32/32 bytes)" : "MISMATCH!");
    if (!match) return;
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 3: CHANGE FILE SETTINGS ON FILE 0x00 (PLAIN/0x2314 -> MAC/0xEEEE -> RESTORE)");
  Serial.println("--------------------------------------------------------------------------------");

  if (!checkStatus("Auth Change Key #4 (EV1 AES)", df.authenticateAES(0x04, DESFire_AC::DEFAULT_AES_KEY))) {
    return;
  }
  if (!checkStatus("ChangeFileSettings 0x00 -> MAC / 0xEEEE (FREE)", df.changeFileSettings(0x00, DF_COMM_MAC, 0xEEEE))) {
    return;
  }
  if (!checkStatus("Verify FileSettings 0x00", df.plainGetFileSettings(0x00))) {
    return;
  }
  Serial.printf("       Current File 0x00: CommMode=%u | AR=0x%04X\n",
                (unsigned)df.fileSettings.commMode, df.fileSettings.rawAccessRights);

  // Restore original Plain / 0x2314 (ChangeAccess 0x0E sends in Plain mode automatically in v1.0.1)
  if (!checkStatus("Restore FileSettings 0x00 -> Plain / 0x2314", df.changeFileSettings(0x00, DF_COMM_PLAIN, DEMO_AR))) {
    return;
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 03 COMPLETED!");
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
    cardRunCompleted   = false;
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
