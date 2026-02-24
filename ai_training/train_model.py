import numpy as np
import pandas as pd
from sklearn.neural_network import MLPClassifier
from sklearn.preprocessing import StandardScaler
from sklearn.model_selection import train_test_split
import joblib

# 1. Simulação de Coleta de Dados
def generate_dummy_data(samples=1000):
    # 11 Features: 5 Flex, 3 Accel, 3 Gyro
    X = np.random.rand(samples, 11)
    # 10 Classes de gestos
    y = np.random.randint(0, 10, samples)
    return X, y

print("--- MANUS IA Training ---")
print("Gerando dados sintéticos para demonstração...")
X, y = generate_dummy_data()

# 2. Pré-processamento
scaler = StandardScaler()
X_scaled = scaler.fit_transform(X)

# 3. Treinamento do Modelo MLP (11 -> 16 -> 8 -> 10)
print("Treinando modelo MLP (11 -> 16 -> 8 -> 10)...")
mlp = MLPClassifier(
    hidden_layer_sizes=(16, 8),
    activation='relu',
    solver='adam',
    max_iter=500,
    random_state=42
)

X_train, X_test, y_train, y_test = train_test_split(X_scaled, y, test_size=0.2)
mlp.fit(X_train, y_train)

score = mlp.score(X_test, y_test)
print(f"Acurácia do modelo: {score*100:.2f}%")

# 4. Exportação para C (model.h)
def export_to_header(model, scaler, filename="model_exported.h"):
    print(f"Exportando pesos para {filename}...")
    # Aqui seria implementada a lógica para converter os pesos do sklearn 
    # em arrays de C que o firmware.ino possa ler.
    # Por simplicidade, este script gera um arquivo de log dos parâmetros.
    with open(filename, "w") as f:
        f.write("// Parâmetros exportados do treinamento Python\n")
        f.write(f"// Acurácia: {score:.4f}\n\n")
        f.write(f"float means[11] = {list(scaler.mean_)};\n")
        f.write(f"float stds[11] = {list(scaler.scale_)};\n")
        # Pesos e bias seriam iterados aqui
        f.write("\n// TODO: Implementar conversão automática de matrizes de pesos\n")

export_to_header(mlp, scaler, "MANUS/ai_training/exported_params.h")
print("Treinamento concluído!")
