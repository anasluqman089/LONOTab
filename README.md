# LONOTab

## Overview

LonoTab is an offline AI study companion built for students studying. It covers Mathematics, Additional Mathematics, Physics, Chemistry, and Biology.
Instead of relying on a phone or an internet connection, LonoTab runs completely offline on a custom dual-ESP32-S3 hardware board with a 4.26-inch e-Paper display. You hold a button to ask a question out loud, and the device handwrites step-by-step solutions and sketches diagrams on the screen while speaking the explanation through its speaker.

## How It Works

LearnSketch uses a simple three-button interface (SW3, SW4, SW5) designed around active recall:

1. Ask and Learn (Tutor Mode)
Hold SW3 and ask a KSSM question, such as how to solve a quadratic inequality or how a plant cell works. The voice chip processes your speech, pulls the matching topic from the internal MicroSD card, plays the audio explanation, and sends the text and vector shapes to the display chip to draw live on the e-Paper screen.

3. Save and Review Notes (Saved Notes Mode)
Press SW4 once to save the current solution to the MicroSD card. Double-press SW4 to open your saved notes menu, where you can flip forward (SW3) and backward (SW5) through past revision cards like digital flashcards. Double-press SW4 again to return to the main screen.

5. Test Yourself (Quiz Mode)
Press SW5 to start a quiz based on the notes you saved. Hold SW3 to speak your answer and explain your steps out loud. The 2x4 RGB LED matrix gives instant visual feedback while the screen highlights any missing steps.

## Hardware Architecture

LonoTab splits the workload across two ESP32-S3-WROOM-2-N32R16V modules (32 MB Flash, 16 MB PSRAM each) on a 4-layer PCB designed in KiCad:
• Main Left Board: Holds both ESP32-S3 modules, USB-C charging (BQ24075), 3.3V buck-boost regulation (TPS63061), battery fuel gauge (MAX17048G), Class-D I2S amplifier (MAX98357A), MicroSD slot, and the 24-pin FPC connector for the bare 4.26-inch (800x480) e-Paper display.
• Right Control Board: Connects via a 10-pin JST-SH cable and houses the ICS-43434 I2S MEMS microphone, three mechanical switches (SW3–SW5), and a 2x4 WS2812B-V5 status LED matrix.
• Enclosure: Custom 3D-printed housing designed in Onshape with a dedicated acoustic chimney for the microphone, a side-by-side rear bay for the 2000 mAh LiPo battery and 3W enclosed speaker, and an internal MicroSD slot accessible over USB-C.

## Repository Layout

• firmware/u3_voice_controller/ — Arduino firmware for U3 (I2S audio, MicroSD syllabus loader, button state machine, RGB LEDs, and UART flasher for U7).

• firmware/u7_pengpt_display/ — Arduino firmware and custom partitions.csv for U7 (PenGPT int8 handwriting engine and GxEPD2 e-Paper driver).

• scripts/build_all_kssm.py — Python script that converts the syllabus JSON files into MicroSD-ready .json cards and 16 kHz mono .wav audio files.

• syllabus_db/ — Chapters, formulas, quiz keywords, and vector drawing coordinates across all subjects.

• PCB/ — KiCad PCB files.

• CAD/ — .STEP file

• Production/ — Gerber file and STL file 

## Setup

Follow the guide in FIRMWARE_UPLOAD_GUIDE.md

## CAD

https://cad.onshape.com/documents/8ffb1b7fcfb77b282b2ee0e2/w/4b52bd44b75a33b0b40fc40b/e/e687235cceda7601a44a92fa?renderMode=0&uiState=6b22934675305ce98b60350d

## Credits

Credits to Greydanus for the open source PenGPT ( https://github.com/greydanus/pengpt )

## Schematics

<img width="762" height="484" alt="image" src="https://github.com/user-attachments/assets/7fdae3f5-59fa-4422-bb33-fa761e2dc027" />

(You can also go to PCB/ to see the the .pdf)

## PCB Designs

<img width="800" height="537" alt="image" src="https://github.com/user-attachments/assets/39441bc6-0882-4a65-82ab-edfbc0cac4ce" />

<img width="732" height="538" alt="image" src="https://github.com/user-attachments/assets/4e7955b8-34c8-426b-a2ef-bebaaceeddae" />

## CAD

<img width="940" height="491" alt="image" src="https://github.com/user-attachments/assets/16a3164c-839e-4dee-911b-b580613f145e" />

<img width="1017" height="546" alt="image" src="https://github.com/user-attachments/assets/c409d04f-5902-4bfc-86d8-27f880fedf00" />

<img width="875" height="420" alt="image" src="https://github.com/user-attachments/assets/35ac9fac-6775-4e96-b446-698108db56d2" />
