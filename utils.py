"""Reporting, plots, and small reproducibility helpers."""

import csv
import os
import random

import matplotlib.pyplot as plt
import numpy as np
from sklearn.metrics import classification_report, confusion_matrix, ConfusionMatrixDisplay
import tensorflow as tf


def seed_everything(seed=42):
    os.environ.setdefault("TF_DETERMINISTIC_OPS", "1")
    random.seed(seed)
    np.random.seed(seed)
    tf.random.set_seed(seed)


def save_history(history, path):
    keys = list(history.history)
    with open(path, "w", newline="") as handle:
        writer = csv.writer(handle)
        writer.writerow(["epoch"] + keys)
        for i, values in enumerate(zip(*(history.history[k] for k in keys)), 1):
            writer.writerow([i] + list(values))


def save_training_plot(history, path):
    plt.figure(figsize=(9, 5))
    h = history.history
    plt.plot(h["accuracy"], label="train accuracy")
    plt.plot(h["val_accuracy"], label="validation accuracy")
    plt.plot(h["loss"], "--", label="train loss")
    plt.plot(h["val_loss"], "--", label="validation loss")
    plt.xlabel("Epoch"); plt.grid(alpha=0.25); plt.legend(); plt.tight_layout()
    plt.savefig(path, dpi=150); plt.close()


def save_evaluation(y_true, probabilities, labels, plot_path, report_path):
    predictions = np.argmax(probabilities, axis=1)
    matrix = confusion_matrix(y_true, predictions, labels=np.arange(len(labels)))
    disp = ConfusionMatrixDisplay(matrix, display_labels=labels)
    disp.plot(cmap="Blues", values_format="d", xticks_rotation=30)
    plt.tight_layout(); plt.savefig(plot_path, dpi=150); plt.close()
    report = classification_report(y_true, predictions, labels=np.arange(len(labels)), target_names=labels, digits=4, zero_division=0)
    with open(report_path, "w", encoding="utf-8") as handle:
        handle.write(report)
    return matrix, report
