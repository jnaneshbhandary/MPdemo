"""CNN+LSTM model used by the EMG training pipeline."""

import tensorflow as tf


def build_model(input_shape=(600, 1), num_classes=4):
    """Build the requested 3-block 1-D CNN followed by an LSTM."""
    inputs = tf.keras.Input(shape=input_shape, name="emg")
    x = tf.keras.layers.Conv1D(32, 5, padding="same", name="conv1d_32")(inputs)
    x = tf.keras.layers.BatchNormalization(name="batch_norm_1")(x)
    x = tf.keras.layers.ReLU(name="relu_1")(x)
    x = tf.keras.layers.MaxPooling1D(pool_size=2, name="max_pool_1")(x)

    x = tf.keras.layers.Conv1D(64, 5, padding="same", name="conv1d_64")(x)
    x = tf.keras.layers.BatchNormalization(name="batch_norm_2")(x)
    x = tf.keras.layers.ReLU(name="relu_2")(x)
    x = tf.keras.layers.MaxPooling1D(pool_size=2, name="max_pool_2")(x)

    x = tf.keras.layers.Conv1D(128, 5, padding="same", name="conv1d_128")(x)
    x = tf.keras.layers.BatchNormalization(name="batch_norm_3")(x)
    x = tf.keras.layers.ReLU(name="relu_3")(x)
    x = tf.keras.layers.MaxPooling1D(pool_size=2, name="max_pool_3")(x)

    x = tf.keras.layers.LSTM(64, name="lstm_64")(x)
    x = tf.keras.layers.Dense(32, name="dense_32")(x)
    x = tf.keras.layers.Dropout(0.3, name="dropout")(x)
    outputs = tf.keras.layers.Dense(num_classes, activation="softmax", name="classifier")(x)
    return tf.keras.Model(inputs, outputs, name="emg_cnn_lstm")
