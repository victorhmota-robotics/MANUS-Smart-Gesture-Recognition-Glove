# 🧤 MANUS — Luva Inteligente com IA Embarcada

Este projeto consiste em um sistema de reconhecimento de gestos em tempo real utilizando uma luva equipada com sensores de flexão e uma IMU (InvenSense ICM-20948), processados por um **ESP32-S3**.

## 📂 Estrutura do Projeto

```text
MANUS/
│
├── firmware/           # Código C++/Arduino para o ESP32-S3
│   ├── firmware.ino    # Loop principal, leitura de sensores e BLE
│   └── model.h         # Pesos e lógica de inferência da MLP
│
├── ai_training/        # Scripts para treinamento do modelo de IA
│   └── train_model.py  # Script Python (Scikit-Learn) para treinar a MLP
│
├── hardware/           # Documentação de hardware
│   └── esquema_eletrico_MANUS.png
│
├── .gitignore          # Arquivos ignorados pelo Git
└── README.md           # Este arquivo
```

## 🚀 Como Funciona

1.  **Aquisição (50Hz):** O ESP32 lê 5 sensores de flexão e 6 eixos da IMU.
2.  **Processamento:** Calcula a média dos valores em uma janela de 1 segundo (50 amostras).
3.  **Inferência:** O vetor de 11 features é normalizado e enviado para uma rede neural MLP (11 -> 16 -> 8 -> 10).
4.  **Comunicação:** Se a confiança for > 0.7, o nome do gesto é enviado via **Bluetooth Low Energy (BLE)**.

## 🛠️ Requisitos

*   **Hardware:** ESP32-S3, 5x Sensores de Flexão, 1x IMU ICM-20948.
*   **Firmware:** Arduino IDE ou PlatformIO com bibliotecas BLE instaladas.
*   **IA:** Python 3.x, Scikit-Learn, Pandas, Numpy.

## 📝 Licença

Este projeto é para fins educacionais e de prototipagem.
