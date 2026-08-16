import os
import json
import time
from threading import Thread
from dotenv import load_dotenv
from flask import Flask, send_from_directory
from flask_socketio import SocketIO, emit
import serial

load_dotenv()

SERIAL_PORT = os.getenv('SERIAL_PORT', 'COM3')
BAUD = int(os.getenv('BAUD', '9600'))
BRIDGE_HOST = os.getenv('BRIDGE_HOST', '0.0.0.0')
BRIDGE_PORT = int(os.getenv('BRIDGE_PORT', '5000'))

app = Flask(__name__, static_folder='../dashboard')
socketio = SocketIO(app, cors_allowed_origins='*')

ser = None
running = True


def serial_thread():
    global ser, running
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD, timeout=1)
    except Exception as e:
        print('Failed to open serial port', SERIAL_PORT, e)
        return

    print('Serial port opened', SERIAL_PORT)
    while running:
        try:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if not line:
                continue
            # Try to parse JSON; otherwise ignore
            try:
                msg = json.loads(line)
            except Exception:
                # If line starts with '{' try to fix common Arduino number formatting
                try:
                    # crude fallback: replace single quotes etc
                    fixed = line.replace("\"ts\":", '"ts":')
                    msg = json.loads(fixed)
                except Exception:
                    print('Unparsed line:', line)
                    continue
            # Add host receive timestamp
            msg['recv_ts'] = int(time.time()*1000)
            socketio.emit('telemetry', msg)
        except Exception as e:
            print('Serial read error', e)
            time.sleep(1)


@app.route('/')
def index():
    return send_from_directory(app.static_folder, 'index.html')


@socketio.on('connect')
def on_connect():
    print('Client connected')


@socketio.on('disconnect')
def on_disconnect():
    print('Client disconnected')


if __name__ == '__main__':
    t = Thread(target=serial_thread, daemon=True)
    t.start()
    print(f'Starting bridge on http://{BRIDGE_HOST}:{BRIDGE_PORT}')
    socketio.run(app, host=BRIDGE_HOST, port=BRIDGE_PORT)
