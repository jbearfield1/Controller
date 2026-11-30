import serial

ser = serial.Serial('/dev/ttyACM0', 9600, timeout=1)
print("started")
while True:
    #data = ser.read(1)
    #print(data.decode("utf-8"), sep="", end="")
    if ser.in_waiting > 0:
        line = ser.readline().decode("utf-8").rstrip();
        print(line, flush=True)
