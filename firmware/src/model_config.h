#ifndef MODEL_CONFIG_H
#define MODEL_CONFIG_H
#define WINDOW_SIZE 50
#define NUM_AXIS 3

// Thông số StandardScaler từ Colab
const float SCALER_MEAN[3] = {
  -9.46522868f,
  -0.03485546f,
   0.72931690f
};

const float SCALER_SCALE[3] = {
  0.01074442f,
  0.01167308f,
  0.01540552f
};

// Ngưỡng bất thường từ Colab
const float ANOMALY_THRESHOLD = 80.0f;

#endif