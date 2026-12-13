/*
  DESFire_AC Library - Example 07: Cyclic Record Files (Plain, MAC & Encrypted)
  =============================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Reuses application AID 0x200006 (shared with Example 06 to save NVM on 2K
  cards; creates AID 0x200006 automatically if run standalone) and adds three
  Cyclic Record Files at File IDs 0x03 (Plain), 0x04 (MAC), and 0x05 (ENC).
  Writes 4 records to show ring-buffer wrap-around, updates record #0 in-place
  via updateRecord (0xDB under EV2), prints all written and read records in
  Hex + ASCII, and clears the file with clearRecordFile (0xEB).
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 07: Cyclic Record File";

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

constexpr uint32_t DEMO_APP_ID = 0x200006;  // Shared Record Demo App (Linear: 0x00..0x02, Cyclic: 0x03..0x05)
constexpr byte FIRST_FILE_ID = 0x03;
constexpr uint16_t DEMO_AR = 0x2314;  // Read=Key2, Write=Key3, R&W=Key1, Change=Key4
constexpr uint32_t RECORD_SIZE = 16;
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

bool ensureRecordDemoAppAndCleanCyclicFiles(DESFire_AC& df) {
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
    Serial.println("[INFO] Reusing existing Application 0x200006 (preserving Example 06 files 0x00..0x02).");
  }

  if (!checkStatus("Select Application 0x200006", df.plainSelectApplication(DEMO_APP_ID))) {
    return false;
  }

  // Delete only old Cyclic Record Files (0x03..0x05) if present from an earlier run
  if (df.plainGetFileIDs() == DF_STATUS_OK) {
    for (uint8_t i = 0; i < df.fileList.count; i++) {
      byte fid = *(df.fileList.fileIDs + i);
      if (fid >= FIRST_FILE_ID && fid < (FIRST_FILE_ID + 3)) {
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
  const std::array<DF_CommMode, 3> modes = { { DF_COMM_PLAIN, DF_COMM_MAC, DF_COMM_ENC } };
  const std::array<const char*, 3> names = { { "Plain", "MAC", "ENC" } };

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 1: PREPARE APP 0x200006 & CREATE 3 CYCLIC RECORD FILES (0x03..0x05)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  if (!ensureRecordDemoAppAndCleanCyclicFiles(df)) {
    return;
  }

  for (uint8_t m = 0; m < 3; m++) {
    byte fid = FIRST_FILE_ID + m;
    std::array<char, 56> label{};
    snprintf(label.data(), label.size(), "Create Cyclic Record File 0x%02X (%s, 3x16B)", fid, names[m]);
    if (!checkStatus(label.data(), df.plainCreateCyclicRecordFile(fid, modes[m], DEMO_AR, RECORD_SIZE, MAX_RECORDS))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: WRITE 4 RECORDS (WRAP-AROUND), UPDATE #0 (EV2), READ & CLEAR");
  Serial.println("--------------------------------------------------------------------------------");

  for (uint8_t m = 0; m < 3; m++) {
    byte fid = FIRST_FILE_ID + m;
    std::array<byte, RECORD_SIZE> txRec{};
    std::array<byte, RECORD_SIZE> updRec{};
    std::array<byte, RECORD_SIZE * MAX_RECORDS> rxAll{};
    uint32_t bytesRead = 0;

    Serial.printf("\n--- Cyclic Record File 0x%02X (%s) ---\n", fid, names[m]);
    if (!checkStatus("Auth Write Key #3 (EV1 AES)", df.authenticateAES(0x03, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }

    for (uint8_t r = 0; r < 4; r++) {
      txRec.fill(0);
      snprintf((char*)txRec.data(), txRec.size(), "Cyc_%s_#%u", names[m], r + 1);
      if (!checkStatus("WriteRecord (0x3B)", df.writeRecord(fid, 0, RECORD_SIZE, txRec.data()))) {
        return;
      }
      if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
        return;
      }
      std::array<char, 16> lbl{};
      snprintf(lbl.data(), lbl.size(), "WRITTEN #%u", r + 1);
      printRecordHexAndAscii(lbl.data(), txRec.data(), RECORD_SIZE);
    }

    // In-place update of newest record (#0) via EV2 Secure Messaging (0xDB)
    updRec.fill(0);
    snprintf((char*)updRec.data(), updRec.size(), "Cyc_%s_UPD!", names[m]);
    if (!checkStatus("Auth R&W Key #1 (EV2 First)", df.authenticateEV2First(0x01, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("UpdateRecord #0 (0xDB)", df.updateRecord(fid, 0, 0, RECORD_SIZE, updRec.data()))) {
      return;
    }
    if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
      return;
    }
    printRecordHexAndAscii("UPDATED #0", updRec.data(), RECORD_SIZE);

    // Query actual committed record count (Cyclic files reserve 1 slot for atomic rollback)
    if (!checkStatus("GetFileSettings (check currentRecords)", df.plainGetFileSettings(fid))) {
      return;
    }
    uint32_t availRecs = df.fileSettings.currentRecords;
    Serial.printf("       Active committed records in ring: %lu / %lu\n",
                  (unsigned long)availRecs, (unsigned long)df.fileSettings.maxRecords);

    if (availRecs > 0) {
      if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
        return;
      }
      if (!checkStatus("ReadRecords", df.readRecords(fid, 0, availRecs, rxAll.data(), &bytesRead))) {
        return;
      }
      for (uint32_t r = 0; r < availRecs; r++) {
        std::array<char, 16> lbl{};
        snprintf(lbl.data(), lbl.size(), "READ REC[%lu]", (unsigned long)r);
        printRecordHexAndAscii(lbl.data(), rxAll.data() + (r * RECORD_SIZE), RECORD_SIZE);
      }
    }

    // Clear all records in the cyclic file
    if (!checkStatus("Auth R&W Key #1 (EV1 AES)", df.authenticateAES(0x01, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("ClearRecordFile (0xEB)", df.clearRecordFile(fid))) {
      return;
    }
    if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
      return;
    }
    if (df.plainGetFileSettings(fid) == DF_STATUS_OK) {
      Serial.printf("       Records remaining after clear   : %lu\n",
                    (unsigned long)df.fileSettings.currentRecords);
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 07 COMPLETED!");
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