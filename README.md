# TinyML EMG CNN+LSTM pipeline

This project trains the requested TensorFlow/Keras CNN+LSTM model from one raw
EMG channel. Each repetition is one `(600, 1)` sample. No windows are made.

## Run

```powershell
python -m pip install -r requirements.txt
python train.py
```

The loader uses `Session1`–`Session5` for training, `Session6` for validation,
and `Session7` for the held-out test. It rejects missing repetitions or any
repetition that is not exactly 600 samples. The training mean and standard
deviation are saved in `models/normalization.json`; validation and test data
never affect them.

## Outputs

Training produces the requested Keras, TFLite, INT8, normalization, plot,
history, confusion matrix, and classification report files under `models/`,
`plots/`, and `results/`. It also prints FP32/INT8 accuracy, model sizes, and
an activation-tensor RAM estimate.

The model is a 32/64/128 Conv1D + BatchNorm + ReLU + MaxPool stack, LSTM(64),
Dense(32), Dropout(0.3), and four-class softmax. The 128-filter convolution
and LSTM are the primary inference bottlenecks. INT8 conversion reduces flash
for weights, but ESP32 suitability still depends on the exact board, runtime,
tensor arena, and available application memory; benchmark the generated model
on the target hardware before deployment.
