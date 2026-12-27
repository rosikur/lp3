# lp3

A small, cheap, and compact audio player based on the ESP32-C3, PCM5102A, and TPA6132A2 chips. It has a 900 mAh battery, a microSD card slot, an OLED, and a TRRS jack. It runs on the BQ24074 and AP2112K-3.3 and is encased in transparent PETG.
The software is written in C++, and the OLED design was made in Lopaka. Claude by Anthropic aided in writing it.
Currently, the software is very rudimentary: it makes volume and pause work. When turned on, it shuffles the playlist and selects a random song. It supports AAC, OPUS, FLAC, and MP3 files. Unfortunately, M4A files do not work; you may have to change them to AAC files since their codec is the same via FFmpeg.

For the software, I am planning to add Snake, a file selector, and lyrics, but take it with a grain of salt. It will take a couple of months for my project to get approved, ordered, and soldered, as you know. Enough chit-chat; let's do the important things.

## Features

- Digital audio player
- Open-source software
- Really cool case
  Basically, it reads your SD card and plays it for you :sob:

## Tech Stack

- KiCad
- PlatformIO
- Shapr3D
- C++

## Assembly

# PCB

Order it from JLCPCB using the Gerbers and select leaded HASL with a purple PCB color (optional, more expensive, but cute). Also get both a top and bottom stencil.
![alt text](https://cdn.hackclub.com/01a2b79a-9de8-7789-ad3c-728746d2f604/image.png)

Also get some solder paste and buy all the parts from the BOM. Solder everything with a hot plate; if you don't have one, your local hackerspace probably does (shoutout C3PB).
Once soldered, flash the firmware with esptool:

```bash
pip install esptool
python -m esptool --chip esp32c3 --port COMx write_flash 0x0 firmware.bin
```

# 3D Print

I haven't decided the 3D print settings because I will only print it once the PCB arrives. I don't own my own 3D printer and have to use the one at my hackerspace. To slice it yourself, take the STL files and put them into your slicer. I recommend using see-through filament, as it looks great (see the render).
I have added the PCB render file so that you can make your own, as engineering is all about creativity.
To put everything together, take some M3 bolts and nuts and make it snug.
Have fun with your new digital audio player.

For the nerds like me:

## My Experience Making This

# Schematic

Oh boy, making this was annoying, to say the least. I hate reading schematics because they hurt my eyes at 2 AM, but we got through it until I forgot the mounting holes and a power regulator. Not the first time that's happened to me :sob:, but I powered through it, and it looks good and works more or less. Here it is; if you find an issue, please open a pull request and let me know.
![alt text](https://cdn.hackclub.com/01a2b835-3c2d-748d-91f7-3b98a4bb555b/image.png)

# PCB

Horror, never again will I do an audio project. It is so difficult, but we got it done. See the PCB card above to see how it looks once you order it.
![alt text](https://cdn.hackclub.com/01a2b875-abcd-7194-a35e-7131151c547d/image.png)

# Firmware

To be honest, without Claude I couldn't have done this step. The design is made with that one web app that I already mentioned, so now it's AI slop here :D

# CAD

What should I say? CAD is CAD, and it stays the same.
OK bye!
