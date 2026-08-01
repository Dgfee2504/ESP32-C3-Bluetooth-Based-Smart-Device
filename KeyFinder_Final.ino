#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define BUZZER_PIN 2
#define LED_PIN    3
#define MOTOR_PIN  7

#define SERVICE_UUID "12345678-1234-1234-1234-123456789abc"
#define CHAR_UUID    "abcd1234-ab12-ab12-ab12-abcdef123456"

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pChar) {
    Serial.println("onWrite triggered!");

    String cmd = pChar->getValue().c_str();
    cmd.trim(); // removes \r, \n, spaces from both ends

    // Debug: print raw length and ASCII values
    Serial.print("Raw length: ");
    Serial.println(cmd.length());
    for (int i = 0; i < cmd.length(); i++) {
      Serial.print((int)cmd[i]);
      Serial.print(" ");
    }
    Serial.println();
    Serial.println("Received: " + cmd);

    if (cmd == "LED:1") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    } else if (cmd == "LED:0") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    } else if (cmd == "BUZZ:1") {
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("BUZZ ON");
    } else if (cmd == "BUZZ:0") {
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("BUZZ OFF");
    } else if (cmd == "MOTOR:1") {
      digitalWrite(MOTOR_PIN, HIGH);
      Serial.println("MOTOR ON");
    } else if (cmd == "MOTOR:0") {
      digitalWrite(MOTOR_PIN, LOW);
      Serial.println("MOTOR OFF");
    } else if (cmd == "ALL:1") {
      digitalWrite(LED_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);
      digitalWrite(MOTOR_PIN, HIGH);
      Serial.println("ALL ON");
    } else if (cmd == "ALL:0") {
      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(MOTOR_PIN, LOW);
      Serial.println("ALL OFF");
    } else {
      Serial.println("Unknown command: " + cmd);
    }
  }
};

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* s) {
    Serial.println("Client connected!");
  }
  void onDisconnect(BLEServer* s) {
    BLEDevice::startAdvertising();
    Serial.println("Disconnected — advertising again");
  }
};

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);

  BLEDevice::init("ESP32_KEY_FINDER");

  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  BLECharacteristic *pChar = pService->createCharacteristic(
    CHAR_UUID,
    BLECharacteristic::PROPERTY_WRITE  // removed PROPERTY_WRITE_NR
  );

  pChar->setCallbacks(new MyCallbacks());
  pChar->addDescriptor(new BLE2902());

  pService->start();
  BLEDevice::getAdvertising()->start();
  Serial.println("Advertising as ESP32_KEY_FINDER");
}

void loop() {}