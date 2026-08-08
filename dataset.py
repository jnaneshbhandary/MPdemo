"""Session-aware CSV loading and train-only normalization."""

import csv
import json
import re
from pathlib import Path

import numpy as np


GESTURES = ["Rest", "Open", "LightFist", "StrongFist"]
SESSION_SPLIT = {"train": range(1, 6), "validation": [6], "test": [7]}
SAMPLES_PER_REPETITION = 600


def _read_session(path):
    with path.open(newline="") as handle:
        rows = list(csv.DictReader(handle))
    required = {"adc_ch1", "rep"}
    if not rows or not required.issubset(rows[0]):
        raise ValueError(f"{path} must contain columns {sorted(required)}")
    grouped = {}
    for row in rows:
        try:
            rep = int(row["rep"])
            value = float(row["adc_ch1"])
        except (TypeError, ValueError) as exc:
            raise ValueError(f"Invalid adc_ch1/rep in {path}: {row}") from exc
        grouped.setdefault(rep, []).append(value)
    if sorted(grouped) != list(range(1, 16)):
        raise ValueError(f"{path} must contain repetitions 1..15; found {sorted(grouped)}")
    samples = []
    for rep in range(1, 16):
        if len(grouped[rep]) != SAMPLES_PER_REPETITION:
            raise ValueError(f"{path}, repetition {rep} has {len(grouped[rep])} samples; expected 600")
        samples.append(grouped[rep])
    return np.asarray(samples, dtype=np.float32)[..., None]


def _load_split(root, sessions):
    x_parts, y_parts, session_ids = [], [], []
    for label, gesture in enumerate(GESTURES):
        for session in sessions:
            path = Path(root) / gesture / f"Session{session}.csv"
            if not path.exists():
                raise FileNotFoundError(path)
            block = _read_session(path)
            x_parts.append(block)
            y_parts.extend([label] * len(block))
            session_ids.extend([session] * len(block))
    return np.concatenate(x_parts), np.asarray(y_parts, dtype=np.int64), np.asarray(session_ids)


def load_dataset(root="dataset"):
    loaded = {name: _load_split(root, sessions) for name, sessions in SESSION_SPLIT.items()}
    train_x = loaded["train"][0]
    mean = float(train_x.mean())
    std = float(train_x.std())
    if std < 1e-12:
        std = 1.0
    for name, (x, y, sessions) in loaded.items():
        loaded[name] = (((x - mean) / std).astype(np.float32), y, sessions)
    normalization = {"feature": "adc_ch1", "mean": mean, "std": std, "samples_per_repetition": 600}
    return loaded, normalization


def save_normalization(params, path):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text(json.dumps(params, indent=2) + "\n", encoding="utf-8")
