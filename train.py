"""Train, evaluate, and export the session-split EMG TinyML model."""

from pathlib import Path
import numpy as np
import tensorflow as tf

from dataset import GESTURES, load_dataset, save_normalization
from model import build_model
from quantize import estimate_ram, export_tflite, tflite_predict
from utils import save_evaluation, save_history, save_training_plot, seed_everything


def main():
    seed_everything(42)
    for directory in ("models", "plots", "results"):
        Path(directory).mkdir(exist_ok=True)
    data, normalization = load_dataset("dataset")
    save_normalization(normalization, "models/normalization.json")
    x_train, y_train, _ = data["train"]
    x_val, y_val, _ = data["validation"]
    x_test, y_test, _ = data["test"]
    y_train_cat = tf.keras.utils.to_categorical(y_train, len(GESTURES))
    y_val_cat = tf.keras.utils.to_categorical(y_val, len(GESTURES))

    model = build_model()
    model.compile(optimizer=tf.keras.optimizers.Adam(learning_rate=0.001), loss="categorical_crossentropy", metrics=["accuracy"])
    callbacks = [
        tf.keras.callbacks.EarlyStopping(monitor="val_loss", patience=15, restore_best_weights=True, verbose=1),
        tf.keras.callbacks.ReduceLROnPlateau(monitor="val_loss", factor=0.5, patience=5, min_lr=1e-6, verbose=1),
        tf.keras.callbacks.ModelCheckpoint("models/best_model.keras", monitor="val_loss", save_best_only=True, verbose=1),
    ]
    print("Dataset statistics: train={} validation={} test={} repetitions".format(len(x_train), len(x_val), len(x_test)))
    print("Samples per class: " + ", ".join(f"{name}={int((y_train == i).sum())}/{int((y_val == i).sum())}/{int((y_test == i).sum())}" for i, name in enumerate(GESTURES)) + " (train/validation/test)")
    history = model.fit(x_train, y_train_cat, validation_data=(x_val, y_val_cat), epochs=100, batch_size=32, shuffle=True, callbacks=callbacks, verbose=2)
    model.save("models/base_model.keras")
    save_history(history, "results/history.csv")
    save_training_plot(history, "plots/training.png")

    train_accuracy = model.evaluate(x_train, y_train_cat, verbose=0)[1]
    val_accuracy = model.evaluate(x_val, y_val_cat, verbose=0)[1]
    test_prob = model.predict(x_test, verbose=0)
    test_accuracy = float((np.argmax(test_prob, axis=1) == y_test).mean())
    matrix, report = save_evaluation(y_test, test_prob, GESTURES, "results/confusion_matrix.png", "results/classification_report.txt")
    fp_size, int8_size = export_tflite(model, x_train, "models/base_model.tflite", "models/base_model_int8.tflite")
    int8_prob, interpreter = tflite_predict("models/base_model_int8.tflite", x_test)
    int8_accuracy = float((np.argmax(int8_prob, axis=1) == y_test).mean())
    ram = estimate_ram(interpreter)
    print(f"Training accuracy: {train_accuracy:.4f}\nValidation accuracy: {val_accuracy:.4f}\nSession7 test accuracy: {test_accuracy:.4f}")
    print("Confusion matrix:\n", matrix, "\nClassification report:\n", report)
    print(f"TensorFlow Lite size: {fp_size:,} bytes ({fp_size / 1024:.1f} KiB)")
    print(f"INT8 size: {int8_size:,} bytes ({int8_size / 1024:.1f} KiB)")
    print(f"INT8 accuracy: {int8_accuracy:.4f}\nExpected inference RAM estimate: {ram:,} bytes ({ram / 1024:.1f} KiB)")
    print("ESP32 suitability: likely suitable on an ESP32 with adequate flash/RAM, but benchmark the target board; the 128-filter convolutions and LSTM recurrent operations are the main TinyML bottlenecks.")


if __name__ == "__main__":
    main()
