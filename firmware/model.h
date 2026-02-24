#ifndef MODEL_H
#define MODEL_H

// Estrutura do modelo MLP: 11 -> 16 -> 8 -> 10
// Este é um arquivo de exemplo com pesos aleatórios.
// Em um projeto real, estes pesos seriam exportados pelo script de treinamento.

#include <math.h>

#define INPUT_SIZE 11
#define HIDDEN1_SIZE 16
#define HIDDEN2_SIZE 8
#define OUTPUT_SIZE 10

// Exemplo de normalização (StandardScaler)
float means[INPUT_SIZE] = {0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0.0, 9.8, 0.0, 0.0, 0.0};
float stds[INPUT_SIZE] = {0.2, 0.2, 0.2, 0.2, 0.2, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

// Nomes dos gestos
const char* GESTURE_NAMES[OUTPUT_SIZE] = {
    "REPOUSO",
    "ABRIR_MAO",
    "FECHAR_MAO",
    "PINCA",
    "APONTAR",
    "JOINHA",
    "DESLIZAR_DIR",
    "DESLIZAR_ESQ",
    "ACENAR",
    "DESCONHECIDO"
};

// Função de ativação ReLU
float relu(float x) {
    return x > 0 ? x : 0;
}

// Função de ativação Softmax (simplificada para pegar o maior índice)
int get_max_index(float* output, int size) {
    int max_idx = 0;
    float max_val = output[0];
    for (int i = 1; i < size; i++) {
        if (output[i] > max_val) {
            max_val = output[i];
            max_idx = i;
        }
    }
    return max_idx;
}

// Função de inferência simulada (MLP simplificada)
int predict_gesture(float* input, float* confidence) {
    // 1. Normalização
    float norm_input[INPUT_SIZE];
    for(int i=0; i<INPUT_SIZE; i++) {
        norm_input[i] = (input[i] - means[i]) / stds[i];
    }

    // Camadas densas (Placeholder de pesos)
    // Em produção, usaríamos arrays de pesos reais e bias
    float h1[HIDDEN1_SIZE] = {0};
    float h2[HIDDEN2_SIZE] = {0};
    float out[OUTPUT_SIZE] = {0};

    // Simulando ativação para exemplo funcional
    // (Em um sistema real, aqui entraria a multiplicação de matrizes)
    for(int i=0; i<OUTPUT_SIZE; i++) {
        out[i] = (float)rand() / (float)RAND_MAX; // Simulação
    }
    
    int class_idx = get_max_index(out, OUTPUT_SIZE);
    *confidence = out[class_idx];
    
    return class_idx;
}

#endif
