/*
  DESFire_AC Library - Example 05: Value Files (Plain, MAC & Encrypted)
  ===================================================================
  Standalone Serial Monitor example for MIFARE DESFire EV1 / EV2 / EV3.
  Creates an isolated demo application (AID 0x200005) with three 32-bit
  Value Files (Plain, MAC, ENC, limits 0..10000, initial value 500),
  executes credit(+250) and debit(-100) with commitTransaction(), and
  prints every balance readout.
*/

#include <Arduino.h>
#include <array>

// ============================================================================
// Program & Example Metadata
// ============================================================================
const char* PROGRAM_VERSION = "DESFire_AC v1.0.1 | Example 05: Value File";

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

constexpr uint32_t DEMO_APP_ID   = 0x200005;
constexpr uint16_t DEMO_AR       = 0x2314;  // Read=Key2, Write=Key3, R&W=Key1, Change=Key4
constexpr int32_t  LOWER_LIMIT   = 0;
constexpr int32_t  UPPER_LIMIT   = 10000;
constexpr int32_t  INITIAL_VALUE = 500;

bool checkStatus(const char* stepLabel, DF_StatusCode status) {
  if (status == DF_STATUS_OK) {
    Serial.printf("[OK]   %s\n", stepLabel);
    return true;
  }
  Serial.printf("[FAIL] %s -> %s\n", stepLabel, desfire.getStatusMessage(status));
  return false;
}

void removeOldDemoAppIfPresent(DESFire_AC& df) {
  df.plainSelectApplication(0x000000);
  if (df.plainGetApplicationIDs() != DF_STATUS_OK) return;

  for (uint8_t i = 0; i < df.appList.count; i++) {
    if (*(df.appList.appIDs + i) == DEMO_APP_ID) {
      Serial.println("[INFO] Previous demo app 0x200005 found -> removing for clean start...");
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
  Serial.println("STEP 1: CREATE DEMO APPLICATION (0x200005) & 3 VALUE FILES (INIT = 500)");
  Serial.println("--------------------------------------------------------------------------------");

  df.resetSession();
  removeOldDemoAppIfPresent(df);

  if (!checkStatus("Create Application 0x200005", df.plainCreateApplication(DEMO_APP_ID, 0x0F, 5, DF_KEY_AES))) {
    return;
  }
  if (!checkStatus("Select Application 0x200005", df.plainSelectApplication(DEMO_APP_ID))) {
    return;
  }

  for (uint8_t m = 0; m < 3; m++) {
    std::array<char, 56> label{};
    snprintf(label.data(), label.size(), "Create Value File 0x%02X (%s, Limits 0..10000, Init 500)", m, names[m]);
    if (!checkStatus(label.data(),
                     df.plainCreateValueFile(m, modes[m], DEMO_AR, LOWER_LIMIT, UPPER_LIMIT, INITIAL_VALUE, false))) {
      return;
    }
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("STEP 2: GET VALUE (KEY #2), CREDIT +250 & DEBIT -100 (KEY #1 + COMMIT)");
  Serial.println("--------------------------------------------------------------------------------");

  for (uint8_t m = 0; m < 3; m++) {
    int32_t currentVal = 0;
    Serial.printf("\n--- Value File 0x%02X (%s) ---\n", m, names[m]);

    // Initial readout
    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("GetValue (Initial)", df.getValue(m, &currentVal))) {
      return;
    }
    Serial.printf("       VALUE READ (Initial) : %ld\n", (long)currentVal);

    // Credit +250 + Commit
    if (!checkStatus("Auth R&W Key #1 (EV1 AES)", df.authenticateAES(0x01, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Credit +250 (0x0C)", df.credit(m, 250))) {
      return;
    }
    if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
      return;
    }

    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("GetValue (After Credit)", df.getValue(m, &currentVal))) {
      return;
    }
    Serial.printf("       VALUE READ (+250)    : %ld\n", (long)currentVal);

    // Debit -100 + Commit
    if (!checkStatus("Auth R&W Key #1 (EV1 AES)", df.authenticateAES(0x01, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("Debit -100 (0xDC)", df.debit(m, 100))) {
      return;
    }
    if (!checkStatus("CommitTransaction (0xC7)", df.commitTransaction())) {
      return;
    }

    if (!checkStatus("Auth Read Key #2 (EV1 AES)", df.authenticateAES(0x02, DESFire_AC::DEFAULT_AES_KEY))) {
      return;
    }
    if (!checkStatus("GetValue (Final)", df.getValue(m, &currentVal))) {
      return;
    }
    Serial.printf("       VALUE READ (Final)   : %ld (expected 650)\n", (long)currentVal);
    if (currentVal != 650) return;
  }

  Serial.println("\n--------------------------------------------------------------------------------");
  Serial.println("EXAMPLE 05 COMPLETED!");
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
