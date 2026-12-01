import serial
from datetime import datetime

#This code run in the virtual environment venv_fastapi in Git window or any other with pip serial installed. 
#Delete the file sensor_readings.csv before running the code. The code will create a new file
#and append the data to it.

# Open the serial port
ser = serial.Serial(
    port='COM29',      # Change to your COM port
    baudrate=57600,    # Must match the device baud rate
    timeout=30
)

print("Listening...")

while True:
    if ser.in_waiting > 0:
        #data = ser.readline().decode('utf-8', errors='ignore').strip()
        data = ser.read(9)#.decode('utf-8', errors='ignore').strip()
        print(data.hex())  # Print the raw data in hexadecimal format
        date_=datetime.now()
        with open('sensor_readings.csv', 'a') as file:
            file.write(f"{date_},{data.hex()}\n")