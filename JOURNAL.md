---
title: "LonoTab"
github: "https://github.com/anasluqman089/LonoTab"
description: "A custom offline tablet that explains how math and science works using open source AI model and two ESP32 S3 Wroom-2 with a speaker, mic and an e ink display."
created_at: "2026-12-13"
total_time: "3h 18m"
---

# December 13, 2026: Entry 1 - Introduction

## Introduction

_Hello Everyone!_

Today I have designed the schematics for the PCB. But first, here some introduction. LonoTab is a smart tablet that can help you with your studies. For now Im planning to include mathemathics and science! This project also conatined _[PenGPT](https://github.com/greydanus/pengpt)_ , an open source project under the Apache License 2.0 by greydanus! 

> "_PenGPT_  is a small transformer that holds a pen. It emits pen strokes one token at a time, the way a language model emits words, and the same code trained on different data gives two models." - greydanus

So how does it work? It uses 2x **ESP32 S3 Wroom-2 N32R16** module. One will work with all the peripherals and containing a text to speech/speech to text model. The other one will contained _[PenGPT](https://github.com/greydanus/pengpt)_ . The penGPT will draw on a **4.26" e-paper display** by Waveshare.

You pressed and hold a _button_ and talk on a mic (**ICS-4343**). The speech to text model will take the speech and turned it into text and the **1st ESP32 S3** will take the text and fetch it with a topic with the most similarity from the **microSD card** and give it to the **2nd ESP32 S3** will then makes the _PenGPT_ write the _formula/diagram_ on the **e-paper display** while the **text to speech ** on the **1st ESP32 S3** will also explain it through a speaker using a **speaker driver** (**MAX98537A**).

That is the rough idea. There is also more thing but then this entry gonna be long

![](https://fabricate.hackclub-assets.com/23b05dee01690528197e8d35fe0db3b91f93b9750e65ba7a4d7dfb626c68bf2a/image-png/image.png)


also check out the _[PenGPT](https://github.com/greydanus/pengpt)_ repo

**Total time spent: 6m**

# December 14, 2026: Entry 2 - Designed the Schematics

_Hello Everyone!_

Today I have designed the schematics and I also add extra features too!

---

## Power

![](https://fabricate.hackclub-assets.com/1cc7c05457f9478bb0ade5a3d3164c641069c007854c908d8fc3eecc5399ee76/image-png/image.png)

So it uses a **16 pin usb-c connector** and I also added a USBLC6-2SC6 for protection. I uses a **TPS63061** as its 3.3V LDO because it give over 2 amps and I also added a switch so you can turned it off/on easily.

![](https://fabricate.hackclub-assets.com/eec49e968cdd4b9f2b7224631e2b64f198292d8cd026ecb48fdbc4994d439c9a/image-png/image.png)

A **BQ24075RGT** is used for charging the lipo battery and a **MAX17048G_T10** is for checking the battery voltage

---

## Microcontrollers

![](https://fabricate.hackclub-assets.com/65c2ba2339fbe38b365acc994b46384ec4ae22ee4a12065f87f47649fd761f0e/image-png/image.png)

As stated before the LonoTab uses 2x **ESP32 S3 Wroom-2 N32R16V module**. As you can see the first mcu mostly controll all the peripherals while the second mcu only control the e-paper display. For communications across the module, I uses UART but I may use SPI because its faster

---

## E-Paper Display

![](https://fabricate.hackclub-assets.com/efc778554dc60601f6e3c595e831fd70047e2d100e233a0e3ceadf9391ec9186/image-png/image.png)

So for the E-paper display I moslty copied from the **offical waveshare 4.26 E-paper display module schematics** on the wiki.

## Microphone & Speaker

![](https://fabricate.hackclub-assets.com/fbb1626e2c2739f442eb100c087f2f2317495ea100ce8f3658825c8604f02e03/image-png/image.png)

For the microphone, I uses** ICS-43434** and uses I2S for communication while I uses a** MAX98357A** as the speaker and also uses I2S as communication.

---

## External Storage

![](https://fabricate.hackclub-assets.com/8c4850f81f7ecd0aad0d9d49e2c20f2bb1437ca99454e1917623a5cc57c43e4e/image-png/image.png)

I uses an SD card for external storage, it will contain all the files about the topics. It uses 1-bit communication

---

That is all for me today!

**Total time spent: 36m**

# December 15, 2026: Entry 3 - Add new features and routed the PCB

_Hello everyone!_

![](https://fabricate.hackclub-assets.com/2ed06da8cdea1505c32f15cb6c24db9c4e5df62c6c4f57b890905984cea03e87/image-png/image.png)


Today, I have add new features and routed the PCB!

## New Features

### 2x4 status LED

![](https://fabricate.hackclub-assets.com/f1eee8268eb54c052b8885f1e93f1be49dbdca96d106a4999fe6c15d2ddde84e/image-png/image.png)

Added a 8x ** WS2812B** led for a 2x4s status LED. It will show whether it is charging, there is an error and etc.

## PCB 

SO I decided to make ** two in one PCB**. The first PCB will be all the main things like the charging circuit, ESP32 and etc while the second PCB will be all the user interfaces like the mic, buttons and status led! It can be separated using a mousebite.

![](https://fabricate.hackclub-assets.com/5e552875ab741f65e871e535d616553f4aba795f2ad322d82e526a62f7ae3af6/image-png/image.png)

The PCB are connected by a 10 pin JST SH connector. The battery and the speaker is connected uisng a 2 pin JST PH connector.

This is one of the best PCB design ever made. My other PCB design is not that great. It is more arranged.

That is all from me today!

**Total time spent: 1h 12m**

# December 16, 2026: Entry 4 - Enclosure Design

_Hello everyone!_

Today, I have designed the **enclosure** but I think its too big and maybe too bulky.

## Overview

The design is very simple. Its a 10.9cm (height) x 22.7cm (widht) rectangle with a 2.7cm thickness.

![](https://fabricate.hackclub-assets.com/740d38e35c4152426ad29e74fae5838a58a3dfc5cc75dfb156260d2f1bf9c7ff/image-png/image.png)

![](https://fabricate.hackclub-assets.com/b743fc5f9e9df57cc9d09907c064d0ba762aadafa9f57c6b1188c39bb2b2c5a2/image-png/image.png)


There is slot for the speaker and microphone. There is also slot for airway so heat can escaped. There are a usb-c slot and a switch to turn it on and off. They are 6 M2 slot to hold part 1 and part together

-----

## E Paper Display

The display will be inserted under part 2 and will held by tape

![](https://fabricate.hackclub-assets.com/bec59d93421fa859afd7a3a516bb5799d7642c5083a730a1678dbdb83cd52551/image-png/image.png)

![](https://fabricate.hackclub-assets.com/36b078612c8f907ab4f9765823b62b2ffc907025a82e374e26ff33c3c4fbe394/image-png/image.png)
It will be inserted through here

This is just a temporary. I know there is a better way but this is the best I can think of.

-----

## Mounting

![](https://fabricate.hackclub-assets.com/01809c7d746aebd2b79d8fa7b3aa807aece88fddd2a8c1fd4f47b5a7ebab343d/image-png/image.png)

As you can see the PCB and the speaker will be mounted using M2 screw.

The big blue box is the battery.

-----

## Flaw

They are many design flaw of this. It may be too big and bulky to carry for everyday used. There are so many unused spaces.

----- 

That is all from me for today!

**Total time spent: 1h 24m**
