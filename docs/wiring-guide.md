# Wiring Guide

🇬🇧 English · **🇹🇷 [Türkçe](baglanti-rehberi.md)**

This guide shows you, step by step, how to connect two joysticks to an ESP32 on a breadboard. No soldering is needed, and it takes about 10-15 minutes.

![Wiring diagram](wiring-diagram.svg)

---

## Contents

1. [Parts](#1-parts)
2. [Before you start: safety](#2-before-you-start-safety)
3. [Getting to know the parts](#3-getting-to-know-the-parts)
4. [Wiring table](#4-wiring-table)
5. [Step-by-step wiring](#5-step-by-step-wiring)
6. [Testing the connections](#6-testing-the-connections)
7. [Joystick orientation and axis settings](#7-joystick-orientation-and-axis-settings)
8. [Troubleshooting](#8-troubleshooting)

---

## 1. Parts

| Qty | Part | Note |
|-----|------|------|
| 1 | ESP32 development board | ESP32 DevKit V1 (30-pin) or DevKitC (38-pin) |
| 2 | Analog joystick module | KY-023 or similar, 5 pins (GND, +5V, VRx, VRy, SW) |
| 1 | Breadboard | A full-size 830-hole board is recommended |
| ~14 | Jumper wires | **Female-to-male** for the joysticks, **male-to-male** on the breadboard |
| 1 | USB cable | It **must carry data**. Some cables only charge |

**Suggested wire colors.** Optional, but they make mistakes much less likely:

| Color | Used for |
|-------|----------|
| 🔴 Red | 3V3 (power) |
| ⚫ Black | GND (ground) |
| 🟠 Orange / yellow | VRx (X axis) |
| 🔵 Blue / green | VRy (Y axis) |
| 🟣 Purple / white | SW (button) |

---

## 2. Before you start: safety

> ⚠️ **Connect each joystick's `+5V` pin to the ESP32's `3V3` pin. Do not connect it to the ESP32's `5V` or `VIN` pin!**
>
> A joystick powered from 5V outputs signals of up to 5V. The ESP32's inputs can only handle 3.3V, so this can damage the board. The joystick modules work fine on 3.3V, even though the pin is labeled "+5V".

- **Unplug the USB cable** while you add or remove wires.
- Never connect 3V3 directly to GND. That is a short circuit.
- When you finish wiring, go through the [checklist](#55-final-checklist) before you plug in the USB cable.

---

## 3. Getting to know the parts

### Joystick module

The module has 5 pins along one edge. They are usually in this order, but **always read the labels printed on your module**:

```
   ┌────────────────────┐
   │                    │──  GND    → ground
   │      ╭──────╮      │──  +5V    → power (we connect it to 3V3)
   │      │  ●   │      │──  VRx    → X axis (left/right)
   │      ╰──────╯      │──  VRy    → Y axis (up/down)
   │                    │──  SW     → button, pressed by pushing the stick down
   └────────────────────┘
```

- **VRx / VRy:** Output a voltage between 0 and 3.3V depending on the stick position. The ESP32 turns this into a number from 0 to 4095. At the center you get roughly 1900-2100.
- **SW:** Connects to GND when you press the stick down. The ESP32's internal pull-up resistor is used, so **no extra resistor is needed**.

### ESP32 board

Each pin's name is printed next to it on the board (`D34`, `GND`, `3V3`, etc.). Some boards print just `34` without the `D`. Both mean the same pin.

Pinout of the **ESP32 DevKit V1 (30-pin)**, seen from the top with the USB port at the bottom and the antenna at the top:

```
              ┌─── antenna ───┐
         EN ─┤                ├─ D23
         VP ─┤                ├─ D22
         VN ─┤                ├─ TX0
   ★    D34 ─┤                ├─ RX0
   ★    D35 ─┤                ├─ D21
   ★    D32 ─┤                ├─ D19
   ★    D33 ─┤     ESP32      ├─ D18
   ★    D25 ─┤                ├─ D5
   ★    D26 ─┤                ├─ TX2
        D27 ─┤                ├─ RX2
        D14 ─┤                ├─ D4
        D12 ─┤                ├─ D2
        D13 ─┤                ├─ D15
   ★    GND ─┤                ├─ GND
        VIN ─┤                ├─ 3V3   ★
              └───── USB ─────┘
                              ★ = pins used in this project
```

All 6 signal pins we use sit **next to each other on the same side** of the board, which makes the wiring quite easy.

> 📌 On a **38-pin DevKitC**, the pins are in different places but have the same names. Wire them **by the label on the pin, not by their position** in the diagram. On the 38-pin board, `3V3` is in the top-left corner.

> ℹ️ **Why these pins?** GPIO 32-39 belong to the ESP32's **ADC1** group. ADC2 pins can't do analog reads while WiFi is on. Because we use ADC1, the project keeps working even if it moves to WiFi later. GPIO 34 and 35 are input-only pins, which is ideal for reading a joystick.

---

## 4. Wiring table

| Joystick | Joystick pin | ESP32 pin | Wire color |
|----------|--------------|-----------|------------|
| **Left** | GND | GND | ⚫ black |
| **Left** | +5V | **3V3** | 🔴 red |
| **Left** | VRx | **D34** (GPIO 34) | 🟠 orange |
| **Left** | VRy | **D35** (GPIO 35) | 🔵 blue |
| **Left** | SW | **D25** (GPIO 25) | 🟣 purple |
| **Right** | GND | GND | ⚫ black |
| **Right** | +5V | **3V3** | 🔴 red |
| **Right** | VRx | **D32** (GPIO 32) | 🟠 orange |
| **Right** | VRy | **D33** (GPIO 33) | 🔵 blue |
| **Right** | SW | **D26** (GPIO 26) | 🟣 purple |

In total, **10 wires** come from the joysticks and **2 wires** run from the ESP32 to the power rails.

---

## 5. Step-by-step wiring

### 5.1 Understand the breadboard

```
 +  ─────────────────────────────────  ← power rail (red line): connected along its length
 −  ─────────────────────────────────  ← ground rail (blue/black line): connected along its length

    a b c d e │ f g h i j
 1  ● ● ● ● ● │ ● ● ● ● ●   ← holes a-e in each row are connected
 2  ● ● ● ● ● │ ● ● ● ● ●     holes f-j are connected to each other too
 …            │                the center channel separates the two sides

 +  ─────────────────────────────────
 −  ─────────────────────────────────
```

- The long **rails** along the edges (`+` and `−`) are connected end to end. We'll use them to distribute power.
- On some breadboards the rails are **split in the middle** (the red line has a gap). If so, join the two halves with a short wire.
- The top and bottom rails are **not** connected to each other. If you use both, link them with wires.

### 5.2 Place the ESP32

1. Place the ESP32 **across the center channel** of the breadboard, with one row of pins on each side.
2. Press down gently and evenly on both sides so the pins seat fully.
3. Point the USB port away from the breadboard so the cable is easy to plug in.

> 💡 The ESP32 DevKit is quite wide. On a standard breadboard, only **1 row** of free holes is left on one side of the board. That's normal. Place it so the free holes are on the side with the joystick signal pins (D34-D26). From the other side you only need `3V3`. If there's no free hole there, plug a female-to-male wire straight onto the pin.
>
> Alternative: Put two breadboards side by side and bridge the ESP32 across them. This leaves plenty of holes on both sides.

### 5.3 Set up the power rails

1. 🔴 Run a wire from the row of the ESP32's **3V3** pin to the breadboard's **`+` rail**.
2. ⚫ Run a wire from the row of the ESP32's **GND** pin to the breadboard's **`−` rail**.
3. If you place the joysticks on different sides of the breadboard, also link the top and bottom rails: `+` to `+`, `−` to `−`.

### 5.4 Connect the joysticks

The joystick pins are male, so use **female-to-male** jumpers: the female end goes on the joystick, the male end into the breadboard.

**Left joystick:**

1. ⚫ `GND` → `−` rail
2. 🔴 `+5V` → `+` rail (3V3)
3. 🟠 `VRx` → row of ESP32 **D34**
4. 🔵 `VRy` → row of ESP32 **D35**
5. 🟣 `SW` → row of ESP32 **D25**

**Right joystick:**

1. ⚫ `GND` → `−` rail
2. 🔴 `+5V` → `+` rail (3V3)
3. 🟠 `VRx` → row of ESP32 **D32**
4. 🔵 `VRy` → row of ESP32 **D33**
5. 🟣 `SW` → row of ESP32 **D26**

> 💡 "Row of an ESP32 pin": whichever breadboard row (e.g. row 12) an ESP32 pin sits in, plug the wire into a **free hole in that same row**. Holes in the same row are connected.

### 5.5 Final checklist

Check each item before you plug in the USB cable:

- [ ] The joysticks' `+5V` pins go to **3V3**, **not** to 5V or VIN
- [ ] ESP32 `3V3` → `+` rail, ESP32 `GND` → `−` rail
- [ ] There is **no** wire directly between the `+` and `−` rails
- [ ] On a breadboard with split rails, the two halves are linked
- [ ] Left: VRx→D34, VRy→D35, SW→D25
- [ ] Right: VRx→D32, VRy→D33, SW→D26
- [ ] No wire ends are loose; every wire is fully seated in its hole

### 5.6 Example circuit photos

Below is a working circuit built with this guide. The wire colors differ from the suggested ones. What matters is the **pins**, not the colors.

| From above | Angled |
|------------|--------|
| ![Circuit from above](foto/devre-ustten.jpg) | ![Circuit angled](foto/devre-acili.jpg) |

| From behind | Joysticks in front |
|-------------|--------------------|
| ![Circuit from behind](foto/devre-arkadan.jpg) | ![Joysticks](foto/devre-joystickler.jpg) |

![Circuit from the side](foto/devre-yandan.jpg)

A few details worth noting in this build:

- The ESP32 sits at the edge of the breadboard, so one row of its pins is outside the board. The joystick wires (female ends) plug **straight onto** those pins. This is a handy trick when you run out of breadboard space.
- The joysticks sit in front of the breadboard with their pins facing it. This rotates the axes by 90°, so the game is played with the **X↔Y** boxes ticked (see [Section 7](#7-joystick-orientation-and-axis-settings)).

---

## 6. Testing the connections

1. Plug the ESP32 into your computer with the USB cable. The red power LED on the board should light up.
2. Upload [`esp32_kumanda.ino`](../esp32_kumanda/esp32_kumanda.ino) from the Arduino IDE (details in the [README](../README.md#2-uploading-the-code-to-the-esp32)).
3. Open *Tools → Serial Monitor* and select **115200 baud**.
4. You should see lines like this:

```
J,1954,1953,1946,2020,0,0
   │    │    │    │   │ └─ right button
   │    │    │    │   └─── left button
   │    │    │    └─────── right Y
   │    │    └──────────── right X
   │    └───────────────── left Y
   └────────────────────── left X
```

### Expected values

| Situation | What you should see |
|-----------|---------------------|
| Joysticks untouched | All four axes around **1800-2200** |
| Push an axis all the way in one direction | That value is **close to 0** |
| Push the same axis the other way | That value is **close to 4095** |
| Press the joystick down | The matching button reads **1** |

Push each joystick in all four directions and check that the right column changes. If everything matches, your wiring is done. 🎉

> ⚠️ **Close the Serial Monitor** after testing. If it stays open, the game can't connect to the board.

---

## 7. Joystick orientation and axis settings

Depending on how you place the joysticks on the breadboard, the axes may behave differently. This is not a wiring mistake, and you can fix it in the game **without touching any wires**.

The settings are in the left panel. If the game opens in Turkish, click **🌐 English** to switch the language.

| Symptom | Fix in the game |
|---------|-----------------|
| Pushing the stick right makes the vehicle climb (X and Y swapped) | Tick **Left X↔Y** or **Right X↔Y** in the left panel |
| One direction is reversed (e.g. pushing up makes it descend) | Toggle the **invert** box next to that axis |

Settings are saved in the browser. The drone and the A380 have separate settings.

> 💡 If you hold the joystick module with its pins pointing **down or sideways**, the X and Y axes swap. That's why the X↔Y boxes exist.

---

## 8. Troubleshooting

| Symptom | Likely cause | Fix |
|---------|--------------|-----|
| An axis always reads **0** | The VRx/VRy wire touches GND, or the joystick's power wire isn't connected | Check that joystick's `+5V` wire and the signal wire |
| An axis always reads **4095** | The signal wire touches 3V3, or the joystick's GND isn't connected | Check that joystick's `GND` wire |
| Values jump around randomly | Loose wire or wrong row, so the pin is floating | Unplug the wire and plug it back into **exactly the same row** as the ESP32 pin |
| Two axes change together | VRx and VRy wires are swapped or in the same row | Check each pin against the table |
| Button always reads **1** | The SW wire touches GND | Make sure the SW wire is in the correct GPIO row |
| Button never reads **1** | The SW wire isn't connected or is on the wrong pin | SW → D25 (left) / D26 (right) |
| Joystick doesn't respond at all | The power rail is split, or the top and bottom rails aren't linked | Link the rail halves and the top/bottom rails with wires |
| The computer doesn't see the board | Charge-only USB cable, or a missing driver | Try another cable; install the CP210x/CH340 driver if needed |
| Upload gets stuck at "Connecting…" | The board didn't enter upload mode | Hold the **BOOT** button on the board and release it once the upload starts |
| The board gets hot or its LED goes out | **Short circuit!** | Unplug the USB cable right away and check the 3V3 and GND wires |

Still stuck? Open an **issue** with your Serial Monitor output and a photo of your circuit.
