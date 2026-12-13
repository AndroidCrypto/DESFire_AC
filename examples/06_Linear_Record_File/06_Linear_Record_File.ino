/*
  DESFire_AC Library - Example 06: Linear Record Files (Plain, MAC & Encrypted)
  =============================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Creates an isolated demo application (AID 0x200006) with three Linear Record
  Files (3 records x 32 bytes each). Writes 3 records, demonstrates the expected
  BOUNDARY_ERROR (0x91BE) on a 4th write when full, aborts the pending state,
  and prints all written and read records in Hex + ASCII.
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 06: Linear Record File";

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

constexpr uint32_t DEMO_APP_ID = 0x200006;
constexpr uint16_t DEMO_AR     = 0x2314;  // Read=Key2, Write=Key3, R&W=Key1, Change=Key4
constexpr uint32_t RECORD_SIZE = 32;
constexpr uint32_t MAX_RECORDS = 3;

bool checkStatus(const char* stepLabel, DF_StatusCode status) {
  if (status == DF_STATUS_OK) {
    Serial.printf("[OK]   %s\n", stepLabel);
    return true;
  }
  Serial.printf("[FAIL] %s -> %s\n", stepLabel, desfire.getStatusMessage(status));
  return false;
}

void printRecordHexAndAscii(const char* label, const byte* buf, size_t len) {
  Serial.printf("       %-12s HEX : ", label);
  for (size_t i = 0; i < len; i++) {
    Serial.printf("%02X ", *(buf + i));
  }
  Serial.println();

  Serial.printf("       %-12s STR : \"", label);
  for (size_t i = 0; i < len; i++) {
    byte b = *(buf + i);
    if (b == 0x00) break;
    Serial.print((b >= 0x20 && b <= 0x7E) ? (char)b : '.');
  }
  Serial.println("\"");
}

bool ensureRecordDemoAppAndCleanLinearFiles(DESFire_AC& df) {
  bool appExists = false;
  df.plainSelectApplication(0x000000);
  if (df.plainGetApplicationIDs() == DF_STATUS_OK) {
    for (uint8_t i = 0; i < df.appList.count; i++) {
      if (*(df.appList.appIDs + i) == DEMO_APP_ID) {
        appExists = true;
        break;
      }
    }
  }

  if (!appExists) {
    if (!checkStatus("Create Application 0x200006", df.plainCreateApplication(DEMO_APP_ID, 0x0F, 5, DF_KEY_AES))) {
      return false;
    }
  } else {
    Serial.println("[INFO] Reusing existing Application 0x200006 (preserving Example 07 files 0x03..0x05).");
  }

  if (!checkStatus("Select Application 0x200006", df.plainSelectApplication(DEMO_APP_ID))) {
    return false;
  }

  // Delete only old Linear Record Files (0x00..0x02) if present from an earlier run
  if (df.plainGetFileIDs() == DF_STATUS_OK) {
    for (uint8_t i = 0; i < df.fileList.count; i++) {
      byte fid = *(df.fileList.fileIDs + i);
      if (fid <= 0x02) {
        df.plainDeleteFile(fid);
      }
    }
  }
  return true;
}

// ============================================================================
// Example Workflow (executed once per card tap)
// ============================================================================
void runExampleWorkflow(DESFire_AC& df) {
  const std::array<DF_CommMode, 3> modes = {{ DF_COMM_PLAIN, DF_COMM_MAC, DF_COMM_ENC }};
  const std::array<const char*, 3> names = {{ "Plain", "MAC", "ENC" }};

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 1: CREATE DEMO APPLICATION (0x200006) & 3 LINEAR RECORD FILES (3 x 32 B)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
    df.resetSession();
  if (!ensureRecordDemoAppAndCleanLinearFiles(df)) {
    return;
  }

  for (uint8_t m = 0; m < 3; m++) {
    std::array<char, 56> label{};
    snprintf(label.data(), label.size(), "Create Linear Record File 0x%02X (%s, 3x32B)", m, names[m]);
    if (!checkStatus(label.data(), df.plainCreateLinearRecordFile(m, modes[m], DEMO_AR, RECORD_SIZE, MAX_RECORDS))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: APPEND 3 RECORDS, TEST FULL-FILE OVERFLOW & READ BACK ALL RECORDS");
  Serial.println("--------------------------------------------------------------------------------");

  for (uint8_t m = 0; m < 3; m++) {
    std::array<byte, RECORD_SIZE> txRec{};
    std::array<byte, RECORD_SIZE * MAX_RECORDS> rxAll{};
    uint32_t bytesRead = 0;

    Serial.printf("\n--- Linear Record File 0x%02X (%s) ---\n", m, names[m]);
    if (!checkStatus("Auth Write Key #3 (EV1 AES)", df.authenticateAES(0x03, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }

    for (uint8_t r = 0; r < MAX_RECORDS; r++) {
      txRec.fill(0);
      snprintf((char*)txRec.data(), txRec.size(), "LinRec_%s_Entry_%u", names[m], r + 1);
      if (!checkStatus("WriteRecord + CommitTransaction", df.writeRecord(m, 0, RECORD_SIZE, txRec.data()))) {
        return;
      }
      if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
        return;
      }
      std::array<char, 16> lbl{};
      snprintf(lbl.data(), lbl.size(), "WRITTEN #%u", r + 1);
      printRecordHexAndAscii(lbl.data(), txRec.data(), RECORD_SIZE);
    }

    // Intentional overflow test on full Linear Record File (4th record must return BOUNDARY_ERROR)
    txRec.fill(0);
    snprintf((char*)txRec.data(), txRec.size(), "LinRec_%s_Overflow", names[m]);
    DF_StatusCode ovfSt = df.writeRecord(m, 0, RECORD_SIZE, txRec.data());
    if (ovfSt == BOUNDARY_ERROR) {
      Serial.println("[OK]   4th WriteRecord blocked as expected -> BOUNDARY_ERROR (0x91BE)");
    } else {
      Serial.printf("[FAIL] Expected BOUNDARY_ERROR on 4th record, got: %s\n", df.getStatusMessage(ovfSt));
      return;
    }
    df.abortTransaction();

    // Read all 3 committed records (offset 0 = newest record on DESFire)
    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("ReadRecords (offset=0, count=3)", df.readRecords(m, 0, MAX_RECORDS, rxAll.data(), &bytesRead))) {
      return;
    }

    for (uint8_t r = 0; r < MAX_RECORDS; r++) {
      std::array<char, 16> lbl{};
      snprintf(lbl.data(), lbl.size(), "READ REC[%u]", r);
      printRecordHexAndAscii(lbl.data(), rxAll.data() + (r * RECORD_SIZE), RECORD_SIZE);
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 06 COMPLETED!");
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
