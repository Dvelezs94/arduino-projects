# this script read data from serial port and writes them into a csv with timestamp

import serial
from datetime import datetime
import csv

# Adjust COM port and baud rate
#ser = serial.Serial('COM3', 9600, timeout=1)  # Windows example
ser = serial.Serial('/dev/ttyACM0', 9600, timeout=1)  # Linux example


# Open CSV file
with open("arduino_log.csv", "a", newline="") as f:
    writer = csv.writer(f)
    # Write header only if file is new/empty
    if f.tell() == 0:
        writer.writerow(["timestamp", "value"])

    while True:
        line = ser.readline().decode("utf-8").strip()
        if line:
            timestamp = datetime.now().isoformat()
            print(timestamp, line)
            writer.writerow([timestamp, line])
            f.flush()  # make sure data is saved