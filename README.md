# Flow2 Dashboard (Local)

This workspace contains the Arduino sketch `Flow2.ino`, a Python bridge that reads JSON telemetry from the Arduino over serial and a simple web dashboard.

Quick start (Windows):

1. Install Python 3.10+ and create a venv:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
pip install -r bridge/requirements.txt
```

2. Configure serial port in `.env` (create in `bridge/`):

```
SERIAL_PORT=COM3
BAUD=9600
BRIDGE_HOST=0.0.0.0
BRIDGE_PORT=5000
```

3. Run the bridge:

```powershell
python bridge/bridge.py
```

4. Open the dashboard in your browser:

```
http://localhost:5000/
```

Notes:
- `Flow2.ino` was modified to emit JSON telemetry lines. If you prefer the original human-readable prints, revert the patch.
- For headless deployment or persistent logging, you can run the bridge on a Raspberry Pi.
