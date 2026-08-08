import serial
import csv
import os
import time

# ---------------- CONFIG ----------------

PORT = "COM5"
BAUD = 115200

GESTURES = [
    "Rest",
    "Open",
    "LightFist",
    "StrongFist"
]

NUM_SESSIONS = 7

REPETITIONS = 15

SAMPLE_RATE = 200

HOLD_SAMPLES = 300
REST_SAMPLES = 300

DATASET = "dataset"

# ----------------------------------------

os.makedirs(DATASET, exist_ok=True)

for g in GESTURES:
    os.makedirs(os.path.join(DATASET, g), exist_ok=True)

print("Opening Serial...")

ser = serial.Serial(PORT, BAUD, timeout=2)

time.sleep(3)

ser.reset_input_buffer()

print("Connected!\n")


def get_sample():

    while True:

        line = ser.readline().decode(errors="ignore").strip()

        if line == "":
            continue

        try:
            return int(line)

        except:
            continue


for gesture in GESTURES:

    print("\n===================================")
    print("NEXT GESTURE:", gesture.upper())
    print("===================================")

    input("Press ENTER when ready...")

    for session in range(1, NUM_SESSIONS + 1):

        filename = os.path.join(
            DATASET,
            gesture,
            f"Session{session}.csv"
        )

        print(f"\nSession {session}/{NUM_SESSIONS}")

        print("\nStarting in...")

        for i in [3,2,1]:
            print(i)
            time.sleep(1)

        print("GO!\n")

        with open(filename,"w",newline="") as f:

            writer = csv.writer(f)

            writer.writerow([
                "ms",
                "adc_ch1",
                "volt_ch1",
                "rep"
            ])

            start_ms = time.perf_counter()

            for rep in range(1, REPETITIONS + 1):

                print(f"Rep {rep}/{REPETITIONS}")

                print(">>> HOLD",gesture.upper())

                for i in range(HOLD_SAMPLES):

                    adc = get_sample()

                    volts = adc * 3.3 / 4095.0

                    ms = int((time.perf_counter()-start_ms)*1000)

                    writer.writerow([
                        ms,
                        adc,
                        volts,
                        rep
                    ])

                f.flush()

                print("REST")

                for i in range(REST_SAMPLES):

                    adc = get_sample()

                    volts = adc * 3.3 / 4095.0

                    ms = int((time.perf_counter()-start_ms)*1000)

                    writer.writerow([
                        ms,
                        adc,
                        volts,
                        rep
                    ])

                f.flush()

        print("Saved:",filename)

        time.sleep(3)

print("\nDataset Complete!")

ser.close()