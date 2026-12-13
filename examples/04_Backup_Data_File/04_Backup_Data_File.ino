/*
  DESFire_AC Library - Example 04: Backup Data Files (Abort vs. Commit)
  =====================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Creates an isolated demo application (AID 0x200004) with three 32-byte
  Backup Data Files (Plain, MAC, ENC). Demonstrates shadow-buffer rollback
  via abortTransaction() and atomic persistence via commitTransaction(),
  printing all written and read data in Hex + ASCII.
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 04: Backup Data File";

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

constexpr uint32_t DEMO_APP_ID = 0x200004;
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
      Serial.println("[INFO] Previous demo app 0x200004 found -> removing for clean start...");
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
  Serial.println("STEP 1: CREATE DEMO APPLICATION (0x200004) & 3 BACKUP DATA FILES (32 BYTES)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  removeOldDemoAppIfPresent(df);

  if (!checkStatus("Create Application 0x200004", df.plainCreateApplication(DEMO_APP_ID, 0x0F, 5, DF_KEY_AES))) {
    return;
  }
  if (!checkStatus("Select Application 0x200004", df.plainSelectApplication(DEMO_APP_ID))) {
    return;
  }

  for (uint8_t m = 0; m < 3; m++) {
    std::array<char, 48> label{};
    snprintf(label.data(), label.size(), "Create Backup File 0x%02X (%s, 32B, AR 0x2314)", m, names[m]);
    if (!checkStatus(label.data(), df.plainCreateBackupDataFile(m, modes[m], DEMO_AR, FILE_SIZE))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: DEMONSTRATE ABORT (ROLLBACK) VS. COMMIT (PERSIST) ON ALL 3 FILES");
  Serial.println("--------------------------------------------------------------------------------");

  for (uint8_t m = 0; m < 3; m++) {
    std::array<byte, FILE_SIZE> abortedTx{};
    std::array<byte, FILE_SIZE> committedTx{};
    std::array<byte, FILE_SIZE> rxData{};
    uint32_t bytesRead = 0;

    snprintf((char*)abortedTx.data(), abortedTx.size(), "ABORTED_BKP_%s_DATA!", names[m]);
    snprintf((char*)committedTx.data(), committedTx.size(), "COMMITTED_BKP_%s_OK!", names[m]);

    Serial.printf("\n--- Backup File 0x%02X (%s) ---\n", m, names[m]);

    // 2a. Write into shadow buffer, then discard with abortTransaction()
    if (!checkStatus("Auth Write Key #3 (EV1 AES)", df.authenticateAES(0x03, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Stage Data into Shadow Buffer", df.writeData(m, 0, FILE_SIZE, abortedTx.data()))) {
      return;
    }
    printBufferHexAndAscii("STAGED", abortedTx.data(), FILE_SIZE);

    if (!checkStatus("AbortTransaction (0xA7 - discard changes)", df.abortTransaction())) {
      return;
    }

    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Read File after Abort", df.readData(m, 0, FILE_SIZE, rxData.data(), &bytesRead))) {
      return;
    }
    printBufferHexAndAscii("READ ABORT", rxData.data(), bytesRead);

    // 2b. Write again into shadow buffer, then persist permanently with commitTransaction()
    if (!checkStatus("Auth Write Key #3 (EV1 AES)", df.authenticateAES(0x03, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Stage Final Data into Shadow Buffer", df.writeData(m, 0, FILE_SIZE, committedTx.data()))) {
      return;
    }
    printBufferHexAndAscii("WRITTEN", committedTx.data(), FILE_SIZE);

    if (!checkStatus("CommitTransaction (0xC7 - save permanently)", df.commitTransaction())) {
      return;
    }

    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Read File after Commit", df.readData(m, 0, FILE_SIZE, rxData.data(), &bytesRead))) {
      return;
    }
    printBufferHexAndAscii("READ", rxData.data(), bytesRead);

    bool match = (bytesRead == FILE_SIZE && memcmp(committedTx.data(), rxData.data(), FILE_SIZE) == 0);
    Serial.printf("       COMPARE   : %s\n", match ? "EXACT MATCH (32/32 bytes)" : "MISMATCH!");
    if (!match) return;
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 04 COMPLETED!");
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
