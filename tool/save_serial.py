import serial
import csv
import sys
import time

if len(sys.argv) < 4:
    print("Cach dung:")
    print("python save_serial.py COMx ten_file.csv so_mau")
    print("Vi du:")
    print("python save_serial.py COM5 normal.csv 5000")
    sys.exit(1)

port = sys.argv[1]
filename = sys.argv[2]
num_samples = int(sys.argv[3])

baudrate = 115200

print(f"Dang mo cong {port}...")
ser = serial.Serial(port, baudrate, timeout=1)
time.sleep(2)

count = 0

with open(filename, mode="w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["ax", "ay", "az"])

    print(f"Dang ghi {num_samples} mau vao {filename}...")

    while count < num_samples:
        line = ser.readline().decode(errors="ignore").strip()

        if not line:
            continue

        if line == "ax,ay,az":
            continue

        parts = line.split(",")

        if len(parts) != 3:
            continue

        try:
            ax = float(parts[0])
            ay = float(parts[1])
            az = float(parts[2])
        except ValueError:
            continue

        writer.writerow([ax, ay, az])
        count += 1

        if count % 500 == 0:
            print(f"Da ghi {count}/{num_samples} mau")

ser.close()

print("Hoan tat!")
print(f"File da luu: {filename}")