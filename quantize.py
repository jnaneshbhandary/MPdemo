"""TensorFlow Lite export, full INT8 quantization, and size/RAM estimates."""

from pathlib import Path
import numpy as np
import tensorflow as tf


def _write_bytes(model, path):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes(model)
    return len(model)


def export_tflite(keras_model, x_train, fp32_path, int8_path):
    converter = tf.lite.TFLiteConverter.from_keras_model(keras_model)
    fp32 = converter.convert()
    fp32_size = _write_bytes(fp32, fp32_path)

    converter = tf.lite.TFLiteConverter.from_keras_model(keras_model)
    converter.optimizations = [tf.lite.Optimize.DEFAULT]
    def representative_data():
        for sample in x_train:
            yield [sample[None, ...].astype(np.float32)]
    converter.representative_dataset = representative_data
    converter.target_spec.supported_ops = [tf.lite.OpsSet.TFLITE_BUILTINS_INT8]
    converter.inference_input_type = tf.int8
    converter.inference_output_type = tf.int8
    int8 = converter.convert()
    int8_size = _write_bytes(int8, int8_path)
    return fp32_size, int8_size


def tflite_predict(path, x):
    interpreter = tf.lite.Interpreter(model_path=str(path))
    interpreter.allocate_tensors()
    input_info = interpreter.get_input_details()[0]
    output_info = interpreter.get_output_details()[0]
    scale, zero = input_info["quantization"]
    predictions = []
    for sample in x:
        value = np.round(sample / scale + zero).clip(-128, 127).astype(np.int8) if scale else sample.astype(np.int8)
        interpreter.set_tensor(input_info["index"], value[None, ...])
        interpreter.invoke()
        output = interpreter.get_tensor(output_info["index"])
        out_scale, out_zero = output_info["quantization"]
        if out_scale: output = (output.astype(np.float32) - out_zero) * out_scale
        predictions.append(output[0])
    return np.asarray(predictions), interpreter


def estimate_ram(interpreter):
    total = 0
    for detail in interpreter.get_tensor_details():
        shape = detail["shape"]
        dtype_size = np.dtype(detail["dtype"]).itemsize
        total += int(np.prod(shape)) * dtype_size
    return total
