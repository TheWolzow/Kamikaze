
import serial
import time

PORT = "COM5"  # Замени на свой COM-порт
BAUDRATE = 115200

with serial.Serial(PORT, BAUDRATE, timeout=1) as ser:
    time.sleep(2)

    # В конце должно быть \n.
    message = '{"type":"PING","request_id":42}\n'

    ser.write(message.encode("utf-8"))
    print("Отправлено:", message.strip())

    response = ser.readline().decode("utf-8", errors="replace").strip()

    print("Ответ ESP32:", response)
