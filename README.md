# LonoTab

LearnSketch

LearnSketch is an offline AI study companion built for Malaysian secondary school students studying the KSSM Form 4 and Form 5 syllabus. It covers Mathematics, Additional Mathematics, Science, Additional Science, Physics, Chemistry, and Biology.
Instead of relying on a phone or an internet connection, LearnSketch runs completely offline on a custom dual-ESP32-S3 hardware board with a 4.26-inch e-Paper display. You hold a button to ask a question out loud, and the device handwrites step-by-step solutions and sketches diagrams on the screen while speaking the explanation through its speaker.
Built by Anas Luqman for Coolest Projects Malaysia 2027.

How It Works

LearnSketch uses a simple three-button interface (SW3, SW4, SW5) designed around active recall:
1. Ask and Learn (Tutor Mode)
Hold SW3 and ask a KSSM question, such as how to solve a quadratic inequality or how a plant cell works. The voice chip processes your speech, pulls the matching topic from the internal MicroSD card, plays the audio explanation, and sends the text and vector shapes to the display chip to draw live on the e-Paper screen.
2. Save and Review Notes (Saved Notes Mode)
Press SW4 once to save the current solution to the MicroSD card. Double-press SW4 to open your saved notes menu, where you can flip forward (SW3) and backward (SW5) through past revision cards like digital flashcards. Double-press SW4 again to return to the main screen.
3. Test Yourself (Quiz Mode)
Press SW5 to start a quiz based on the notes you saved. Hold SW3 to speak your answer and explain your steps out loud. The 2x4 RGB LED matrix gives instant visual feedback while the screen highlights any missing steps.

Hardware Architecture

LearnSketch splits the workload across two ESP32-S3-WROOM-2-N32R16V modules (32 MB Flash, 16 MB PSRAM each) on a custom 4-layer PCB designed in KiCad:
• Main Left Board: Holds both ESP32-S3 modules, USB-C charging (BQ24075), 3.3V buck-boost regulation (TPS63061), battery fuel gauge (MAX17048G), Class-D I2S amplifier (MAX98357A), MicroSD slot, and the 24-pin FPC connector for the bare 4.26-inch (800x480) e-Paper display.
• Right Control Board: Connects via a 10-pin JST-SH cable and houses the ICS-43434 I2S MEMS microphone, three mechanical switches (SW3–SW5), and a 2x4 WS2812B-V5 status LED matrix.
• Enclosure: Custom 3D-printed housing designed in Onshape with a dedicated acoustic chimney for the microphone, a side-by-side rear bay for the 2000 mAh LiPo battery and 3W enclosed speaker, and an internal MicroSD slot accessible over USB-C.

Repository Layout

• firmware/u3_voice_controller/ — Arduino firmware for U3 (I2S audio, MicroSD syllabus loader, button state machine, RGB LEDs, and UART flasher for U7).
• firmware/u7_pengpt_display/ — Arduino firmware and custom partitions.csv for U7 (PenGPT int8 handwriting engine and GxEPD2 e-Paper driver).
• scripts/build_all_kssm.py — Python script that converts the syllabus JSON files into MicroSD-ready .json cards and 16 kHz mono .wav audio files.
• syllabus_db/ — Form 4 and Form 5 KSSM chapters, formulas, quiz keywords, and vector drawing coordinates across all 7 subjects.
• hardware/ — KiCad PCB files, JLCPCB BOM/CPL, and Onshape STEP/STL enclosure models.

Quick Setup

1. Generate the SD Card Files
Install ffmpeg and gTTS, then run the syllabus builder:
bash
pip install gTTS
python scripts/build_all_kssm.py
Use code with caution.
Copy the generated sdcard/kssm and sdcard/audio folders onto a FAT32-formatted MicroSD card.
2. Flash the Firmware
Open both .ino sketches in Arduino IDE with ESP32S3 Dev Module, 32MB Flash, OPI 80MHz, and OPI PSRAM selected. Export the compiled binary for U7 onto /firmware_u7/u7_pengpt.bin on the MicroSD card, then upload the U3 sketch over USB-C. U3 will automatically flash U7 over the internal UART link on first boot.

License and Credits

• Firmware and Python scripts are licensed under the MIT License.
• KiCad PCB designs and 3D enclosure files are licensed under CERN-OHL-P v2.
• Handwriting synthesis is inspired by PenGPT by Sam Greydanus (MIT License).