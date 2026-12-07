# Drone Pilot 🚁✈️

🇬🇧 English · **🇹🇷 [Türkçe](README.tr.md)**

A 3D flight game that runs in your browser and is played with a homemade controller built from an **ESP32** and **two joysticks**. Nothing to install.

- **Drone mode:** Fly through a 12-ring course in the city as fast as you can and beat your best time.
- **A380 mode:** Take off in an Airbus A380, fly over the city and make a smooth landing.
- A second A380 takes off and lands at the airport on its own. Try not to hit it!

![Example circuit](docs/foto/devre-acili.jpg)

The ESP32 sends the joystick readings over USB 50 times per second, and the game reads them with the browser's **Web Serial API**. No controller? The game also works with a keyboard.

> ℹ️ The in-game interface is in Turkish. The few on-screen words you need are translated in this README.

## Requirements

| Hardware | Software |
|----------|----------|
| ESP32 development board (ESP32 Dev Module) | [Arduino IDE](https://www.arduino.cc/en/software) + ESP32 board package (Espressif) |
| 2 × analog joystick modules (KY-023 or similar) | Chrome or Edge (Firefox does not support Web Serial) |
| Breadboard and jumper wires | Internet connection (Three.js is loaded from a CDN) |
| USB cable that carries data | |

## Project structure

```
esp32-drone-pilot/
├── esp32_kumanda/
│   └── esp32_kumanda.ino   → controller code for the ESP32
├── oyun/
│   └── index.html          → the whole 3D game (single file)
├── docs/
│   ├── wiring-guide.md     → step-by-step wiring guide
│   ├── wiring-diagram.svg  → wiring diagram
│   ├── baglanti-rehberi.md → wiring guide (Turkish)
│   ├── baglanti-semasi.svg → wiring diagram (Turkish)
│   └── foto/               → photos of an example circuit
├── README.md               → English README (this file)
└── README.tr.md            → Turkish README
```

## 1. Wiring

> 📘 For a detailed walkthrough with testing steps, example photos and troubleshooting, see the **[Wiring Guide](docs/wiring-guide.md)**.

![Wiring diagram](docs/wiring-diagram.svg)

> ⚠️ Connect the joystick's VCC (`+5V`) pin to the ESP32's **3.3V** pin. Connecting it to 5V can damage the ESP32's analog inputs.

| Joystick pin | Left joystick | Right joystick |
|--------------|---------------|----------------|
| GND          | GND           | GND            |
| +5V / VCC    | **3V3**       | **3V3**        |
| VRx          | GPIO 34       | GPIO 32        |
| VRy          | GPIO 35       | GPIO 33        |
| SW (button)  | GPIO 25       | GPIO 26        |

These pins belong to the ESP32's ADC1 group, so they keep working even if you turn on WiFi later.

## 2. Uploading the code to the ESP32

1. Open `esp32_kumanda/esp32_kumanda.ino` in the Arduino IDE.
2. Under *Tools → Board*, select **ESP32 Dev Module**. Under *Port*, select your board's COM port.
3. Click **Upload**. If it gets stuck at "Connecting...", hold down the **BOOT** button on the board.
4. Open the *Serial Monitor* at **115200 baud**. You should see lines like `J,1954,1953,1946,2020,0,0`.
5. **Close the Serial Monitor** when you are done. If it stays open, the game can't connect to the board.

If you prefer the command line:

```bash
arduino-cli compile --upload -p COM5 --fqbn esp32:esp32:esp32 esp32_kumanda
```

## 3. Running the game

1. Open `oyun/index.html` in Chrome or Edge.
2. Click **ESP32'ye Bağlan** ("Connect to ESP32") and pick your board. It shows up as "CP210x" or "CH340".
3. Don't touch the joysticks for 1-2 seconds while the center position is calibrated automatically.
4. The bars in the left panel show the joystick axes. If an axis is reversed, tick the **ters** ("invert") box next to it.
   - If your joysticks are mounted sideways, the X and Y axes are swapped. Fix it with the **X↔Y** boxes.
   - The drone and the A380 have separate invert settings, saved in the browser.
   - **Kalibre Et** ("Calibrate") re-centers the joysticks.

If the connection doesn't work when you open the file directly, serve it locally:

```bash
python -m http.server 8765 -d oyun
```

Then open `http://localhost:8765` in your browser.

## Controls

The left joystick button (or **C**) switches the camera: chase, FPV/cockpit, top-down, and a camera following the autonomous A380.

Right joystick button:
- **Short press** (or **R**): restart
- **Hold for ~1 second** (or **V**): switch between the drone and the A380

### Drone

| Action | Joystick | Keyboard |
|--------|----------|----------|
| Climb / descend | Left stick up / down | W / S |
| Turn left / right | Left stick left / right | A / D |
| Forward / backward | Right stick up / down | ↑ / ↓ |
| Strafe left / right | Right stick left / right | ← / → |

With the sticks centered, the drone hovers in place. The **yellow** ring is your next target. The timer starts at takeoff and your best time is saved as a record.

### A380 (red tail)

| Action | Joystick | Keyboard |
|--------|----------|----------|
| Throttle up / down (stays where you leave it) | Left stick up / down | W / S |
| Rudder (steers the nose wheel on the ground) | Left stick right / left | D / A |
| Pitch up / down | Right stick pull back / push forward | ↓ / ↑ |
| Bank (the further you push, the more it banks) | Right stick right / left | → / ← |

- **Takeoff:** Full throttle. Once you pass **202 km/h**, gently pull back on the right stick.
- **Turning:** Bank the wings. Steep turns lose altitude, so keep the nose slightly up.
- **Stall:** If you fly too slowly, the nose drops. Add throttle and lower the nose to recover.
- **Landing:** Reduce throttle to about 10%, line up with the runway and descend gently. You get ⭐⭐⭐ / ⭐⭐ / ⭐ depending on your vertical speed.
- **You crash if you:** land off the runway, land too hard, land with the wings banked, or hit a building or the other A380.

## Tuning

You can change how the game feels with these constants in `oyun/index.html`:

| Constant | What it does |
|----------|--------------|
| `YATAY_IVME`, `DIKEY_HIZ`, `DONUS_HIZI` | Drone speed and agility |
| `ITKI`, `VR`, `STALL` | A380 engine thrust, takeoff speed and stall speed |
| `DONUS_CARPANI`, `MAX_YATIS` | How sharply the A380 turns |
| `OLU_BOLGE` | Dead zone around the joystick center |

## Serial data format

The ESP32 sends one line every 20 ms (115200 baud):

```
J,leftX,leftY,rightX,rightY,leftButton,rightButton
```

Axes range from 0 to 4095, and buttons are 1 while pressed. Any other board (Arduino, Pico, etc.) that sends the same format works with the game.

## Troubleshooting

- **The board doesn't show up in the port list:** Your cable may be charge-only, so try one that carries data. If needed, install the CP210x or CH340 driver.
- **"Failed to open serial port":** The Arduino Serial Monitor may still be open. Close it.
- **The vehicle drifts on its own:** Center the joysticks and click **Kalibre Et** ("Calibrate").
- **An axis doesn't move at all:** Check that axis's wire and GPIO number.
- **The scene is empty and only the panels show:** Check your internet connection, because Three.js is loaded from a CDN.
