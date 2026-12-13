# LonoTab Firmware & Syllabus Setup Guide

LearnSketch is an offline, dual-chip AI study companion for student.

- **`U3` (`ESP32-S3-WROOM-2-N32R16V`):** Handles USB-C (`J1`), `ICS-43434` I2S mic, `MAX98357A` speaker, `MAX17048G` fuel gauge, MicroSD card (`J5`), `2×4` RGB LEDs, buttons (`SW3–SW5`), and flashes `U7`.
- **`U7` (`ESP32-S3-WROOM-2-N32R16V`):** Loads `int8` PenGPT handwriting weights into `16 MB` PSRAM and drives the bare `4.26"` (`800×480` `GDEQ0426T82`) e-Paper display with live handwriting and vector diagrams.

---

## 1. Repository Structure

```text
LonoTab/
├── Firmware/
│   ├── u3_voice_controller/
│   │   └── u3_voice_controller.ino
│   └── u7_pengpt_display/
│       ├── u7_pengpt_display.ino
│       └── partitions.csv
├── scripts/
│   └── build_all_kssm.py
├── syllabus_db/
│   ├── 01_mathematics_f4_f5.json
│   ├── 02_addmath_f4_f5.json
│   ├── 03_science_f4_f5.json
│   ├── 04_addscience_f4_f5.json
│   ├── 05_physics_f4_f5.json
│   ├── 06_chemistry_f4_f5.json
│   └── 07_biology_f4_f5.json
└── FIRMWARE_UPLOAD_GUIDE.md
```

---

## 2. Step 1: Build the MicroSD Card KSSM Syllabus (`./sdcard/`)

1. Install Python dependencies and `ffmpeg` on your PC or GitHub Codespaces:
   ```bash
   sudo apt-get update && sudo apt-get install -y ffmpeg
   pip install gTTS
   ```
2. Run the master syllabus builder script to generate all **119 KSSM Form 4 & Form 5 chapters** (`.json` formulas, `"draw"` vector diagrams, and `16 kHz` mono `.wav` explanations):
   ```bash
   python scripts/build_all_kssm.py
   ```
3. Format your MicroSD card as **FAT32** and copy the contents of `./sdcard/` onto the root of the card:
   ```text
   E:\ (MicroSD Card Root)
   ├── kssm/
   │   ├── index.json
   │   └── *.json
   ├── audio/
   │   └── *.wav
   ├── saved_notes/
   └── firmware_u7/
       ├── u7_pengpt.bin
       └── pengpt_weights.bin
   ```

---

## 3. Step 2: Arduino IDE 2.x Board & Library Setup

1. Install **ESP32 Board Support (`v3.0+`)** via **Boards Manager** (`esp32` by Espressif Systems).
2. Install the following libraries via **Library Manager**:
   - `GxEPD2` (by Jean-Marc Zingg)
   - `Adafruit NeoPixel` (by Adafruit)
   - `ArduinoJson` (`v7+`, by Benoit Blanchon)
   - `esp-serial-flasher` (by Espressif)
3. Select the exact board settings for **both** `U3` and `U7`:
   - **Board:** `ESP32S3 Dev Module`
   - **Flash Size:** `32MB (256Mb)`
   - **Flash Mode:** `OPI 80MHz` *(Required for WROOM-2 Octal Flash)*
   - **PSRAM:** `OPI PSRAM` *(Required for 16MB Octal PSRAM)*
   - **USB CDC On Boot:** `Enabled`

---

## 4. Step 3: Compile `U7` Binary (`PenGPT + E-Paper`)

1. Open `firmware/u7_pengpt_display/u7_pengpt_display.ino` in Arduino IDE (make sure `partitions.csv` is inside the same folder).
2. Go to **Sketch → Export Compiled Binary (`Ctrl + Alt + S`)**.
3. Copy the exported `.bin` file onto your MicroSD card at:
   `/firmware_u7/u7_pengpt.bin`
4. Copy your quantized `int8` PenGPT weights file (`~6 MB`) onto your MicroSD card at:
   `/firmware_u7/pengpt_weights.bin`
5. Insert the MicroSD card into **`J5`** on the Left PCB.

---

## 5. Step 4: Flash `U3` Over USB-C (`J1`)

1. Connect the **10-pin `1-to-1` JST cable** between **`J6`** (Left PCB) and **`J7`** (Right PCB).
2. Connect your `3.7V` LiPo battery (`JST-PH 2.0mm`) to **`J3`** (verify `+` red / `-` black polarity first) and your `4Ω 3W` speaker to **`J4`**.
3. Slide the main power switch **`SW15` ON** (`LED_3V3` lights up green).
4. Plug a USB-C cable from your PC into **`J1`**.
5. **Enter Bootloader Mode on `U3`:**
   - Hold **`SW2` (`BOOT` / `IO0`)**.
   - Press and release **`SW1` (`RST` / `EN`)**.
   - Release **`SW2` (`BOOT`)**.
6. Select the ESP32-S3 COM port in Arduino IDE and click **Upload**.

---

## 6. Step 5: Automatic `U7` Flashing Over Internal UART

Once `U3` finishes uploading and reboots:
1. `U3` detects `/firmware_u7/u7_pengpt.bin` on the MicroSD card and turns the `2×4` LED matrix **Blue**.
2. `U3` pulls `U7_IO0` (`IO18`) **LOW** and pulses `U7_EN` (`IO17`) **LOW → HIGH** to put `U7` into ROM download mode.
3. `U3` flashes `u7_pengpt.bin` to `0x10000` and `pengpt_weights.bin` to `0x410000` at `921600` baud, then renames them to `.done` so it doesn't re-flash on every boot.
4. `U7` automatically resets and renders `"LearnSketch Ready!"` on the `4.26"` e-Paper screen.

---

## 7. Button Controls & LED Matrix Reference

| Mode | `SW3` (Left) | `SW4` (Middle) | `SW5` (Right) | `2×4` LED Color |
| :--- | :--- | :--- | :--- | :--- |
| **Tutor Mode** | **Hold:** Speak KSSM question | **Single Press:** Save note<br>**Double Press:** Saved Notes | **Single Press:** Start Quiz | **Cyan** (Idle)<br>**Green** (Listening)<br>**White** (Writing) |
| **Saved Notes** | **Single Press:** Next note (`→`) | **Double Press:** Exit to Tutor | **Single Press:** Prev note (`←`) | **Amber / Gold** |
| **Quiz Mode** | **Hold:** Speak quiz answer | **Double Press:** Exit to Tutor | **Single Press:** Reveal / Next | **Purple** |

---

## 8. Hardware Diagnostic LEDs

| LED | Rail / Signal | Expected Behavior |
| :--- | :--- | :--- |
| **`LED_VBUS`** | USB `5V` Input | Solid ON when USB-C cable is plugged into `J1` |
| **`LED_PG`** | `BQ24075` Power Good | Solid ON when valid `5V` USB power is detected |
| **`LED_CHG`** | `BQ24075` Charge Status | Solid ON while charging LiPo; turns OFF when battery is full |
| **`LED_3V3`** | `TPS63061` `3.3V` Output | Solid ON whenever `SW15` is switched ON |
