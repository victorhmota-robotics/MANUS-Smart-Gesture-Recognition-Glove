/**
 * MANUS - Firmware para ESP32-S3
 * 
 * Funcionalidades:
 * - Leitura de 5 sensores de flexão (ADC)
 * - Leitura de IMU ICM-20948 (I2C)
 * - Processamento de dados (Média em janela de 1s)
 * - Inferência de IA (MLP)
 * - Comunicação BLE
 */

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "model.h"

// Pinos e Configurações
const int FLEX_PINS[5] = {1, 2, 3, 4, 5};
#define SDA_PIN 8
#define SCL_PIN 9
#define SAMPLING_FREQ 50
#define WINDOW_SIZE 50
#define CONFIDENCE_THRESHOLD 0.7

// BLE UUIDs
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

BLECharacteristic *pCharacteristic;
bool deviceConnected = false;

// Buffers para coleta de dados
float buffer[WINDOW_SIZE][11];
int sample_count = 0;

// Classe de callback para BLE
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("BLE: Dispositivo Conectado");
    };
    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("BLE: Dispositivo Desconectado");
      BLEDevice::startAdvertising(); // Reinicia o anúncio
    }
};

void setup() {
    Serial.begin(115200);
    
    // 1. Inicializa Sensores Flex
    for(int i=0; i<5; i++) {
        pinMode(FLEX_PINS[i], INPUT);
    }

    // 2. Inicializa I2C e IMU (Simulado no código funcional)
    Serial.println("Inicializando IMU ICM-20948...");
    // Wire.begin(SDA_PIN, SCL_PIN);
    
    // 3. Inicializa BLE
    BLEDevice::init("MANUS_GLOVE");
    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());
    BLEService *pService = pServer->createService(SERVICE_UUID);
    pCharacteristic = pService->createCharacteristic(
                        CHARACTERISTIC_UUID,
                        BLECharacteristic::PROPERTY_READ |
                        BLECharacteristic::PROPERTY_NOTIFY
                      );
    pService->start();
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    BLEDevice::startAdvertising();

    Serial.println("SISTEMA MANUS PRONTO");
}

void loop() {
    unsigned long startTime = millis();

    // 4. Aquisição de Dados (50Hz)
    float current_sample[11];
    
    // Lendo Flex Sensors (Normalizado 0.0 a 1.0)
    for(int i=0; i<5; i++) {
        current_sample[i] = analogRead(FLEX_PINS[i]) / 4095.0;
    }
    
    // Lendo IMU (Simulado - Acelerômetro e Giroscópio)
    current_sample[5] = 0.0; // Acc X
    current_sample[6] = 0.0; // Acc Y
    current_sample[7] = 9.8; // Acc Z
    current_sample[8] = 0.0; // Gyro X
    current_sample[9] = 0.0; // Gyro Y
    current_sample[10] = 0.0; // Gyro Z

    // Armazena no buffer
    for(int i=0; i<11; i++) {
        buffer[sample_count][i] = current_sample[i];
    }
    sample_count++;

    // 5. Processamento da Janela (1 segundo / 50 amostras)
    if (sample_count >= WINDOW_SIZE) {
        float averages[11] = {0};
        
        for(int j=0; j<11; j++) {
            for(int i=0; i<WINDOW_SIZE; i++) {
                averages[j] += buffer[i][j];
            }
            averages[j] /= WINDOW_SIZE;
        }

        // 6. Inferência da IA
        float confidence = 0;
        int gesture_idx = predict_gesture(averages, &confidence);

        if (confidence > CONFIDENCE_THRESHOLD) {
            String msg = "GESTURE:" + String(GESTURE_NAMES[gesture_idx]);
            Serial.println(msg);
            
            if (deviceConnected) {
                pCharacteristic->setValue(msg.c_str());
                pCharacteristic->notify();
            }
        }

        sample_count = 0; // Reinicia janela
        delay(200); // Delay anti-repetição
    }

    // Mantém a taxa de 50Hz (20ms por ciclo)
    while (millis() - startTime < 20) {
        delay(1);
    }
}
