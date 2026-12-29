# lp3

A small, cheap, and compact audio player based on the ESP32-C3, PCM5102A, and TPA6132A2 chips. It has a 900 mAh battery, a microSD card slot, an OLED, and a TRRS jack. It runs on the BQ24074 and AP2112K-3.3 and is encased in transparent PETG.
The software is written in C++, and the OLED design was made in Lopaka. Claude by Anthropic aided in writing it.
Currently, the software is very rudimentary: it makes volume and pause work. When turned on, it shuffles the playlist and selects a random song. It supports AAC, OPUS, FLAC, and MP3 files. Unfortunately, M4A files do not work; you may have to change them to AAC files since their codec is the same via FFmpeg.

For the software, I am planning to add Snake, a file selector, and lyrics, but take it with a grain of salt. It will take a couple of months for my project to get approved, ordered, and soldered, as you know. Enough chit-chat; let's do the important things.

![alt text](https://user-cdn.hackclub-assets.com/01a2b7f7-fe06-7d56-8997-01a56f9de040/untitled.jpg)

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

## AI Declaration

Claude Sonnet 5.5 & 5.6 were used in double checking my Schematic. It also has helped me in creating the firmware. The design in the Software was created by myself. It has also helped in creating the BOM.

For the nerds like me:

[![View PCB on KiCanvas](https://hack.club/pcb-badge)](https://kicanvas.org/?repo=https://github.com/rosikur/lp3/blob/main/pcb/lp3.kicad_pcb)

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

# Bill of Materials

| Qty | Size     | Type                  | Value / part                            | Unit USD | Total USD | Price basis      | Link                                                           |
| --: | -------- | --------------------- | --------------------------------------- | -------: | --------: | ---------------- | -------------------------------------------------------------- |
|   4 | 0603 SMD | Capacitor             | 100nF                                   |     0.02 |      0.08 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=CL10B104KB8NNNC)  |
|   8 | 0603 SMD | Capacitor             | 1uF                                     |     0.03 |      0.24 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=CL10B105KA8NNNC)  |
|   6 | 0603 SMD | Capacitor             | 2.2uF                                   |     0.05 |      0.30 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=CL10B225KO8NNNC)  |
|   2 | 0603 SMD | Capacitor             | 4.7uF                                   |     0.06 |      0.12 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=CL10A475KO8NNNC)  |
|   5 | 0603 SMD | Capacitor             | 10uF                                    |     0.08 |      0.40 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=CL10A106KP8NNNC)  |
|   3 | 0603 SMD | Resistor              | 1.5k                                    |     0.01 |      0.03 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-071K5L)  |
|   1 | 0603 SMD | Resistor              | 2k (charge current)                     |     0.01 |      0.01 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-072KL)   |
|   1 | 0603 SMD | Resistor              | 2.2k                                    |     0.01 |      0.01 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-072K2L)  |
|   3 | 0603 SMD | Resistor              | 4.7k                                    |     0.01 |      0.03 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-074K7L)  |
|   9 | 0603 SMD | Resistor              | 10k                                     |     0.01 |      0.09 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-0710KL)  |
|   1 | 0603 SMD | Resistor              | 22k                                     |     0.01 |      0.01 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-0722KL)  |
|   1 | 0603 SMD | Resistor              | 100k                                    |     0.01 |      0.01 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=RC0603FR-07100KL) |
|   2 | 0805 SMD | LED                   | any colour                              |     0.10 |      0.20 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=LED%200805)       |
|   1 | -        | Charger IC            | BQ24074                                 |     2.86 |      2.86 | TME (RGTT, 1 pc) | [Link](https://www.tme.eu/en/katalog/?search=BQ24074RGTT)      |
|   1 | -        | DAC IC                | PCM5102A                                |     3.50 |      3.50 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=PCM5102APWR)      |
|   1 | -        | Headphone amp IC      | TPA6132A2                               |     2.00 |      2.00 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=TPA6132A2RTER)    |
|   1 | -        | 3.3V regulator        | AP2112K-3.3                             |     0.40 |      0.40 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=AP2112K-3.3TRG1)  |
|   1 | -        | microSD socket        | Molex 47219-2001                        |     2.00 |      2.00 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=47219-2001)       |
|   1 | -        | 3.5mm jack            | PJ-320D-4A                              |     0.50 |      0.50 | estimate         | [Link](https://a.aliexpress.com/_bMjBiY6C)                     |
|   1 | -        | Battery connector     | JST PH 2-pin angled                     |     0.15 |      0.15 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=S2B-PH-K-S)       |
|   5 | -        | Push button           | PTS810                                  |     0.20 |      1.00 | estimate         | [Link](https://www.tme.eu/en/katalog/?search=PTS810)           |
|   1 | -        | Microcontroller board | ESP32-C3 SuperMini                      |     3.00 |      3.00 | estimate         | [Link](https://a.aliexpress.com/_bMYE5Gao)                     |
|   1 | 0.91"    | OLED display          | 128x32 I2C SSD1306                      |     2.50 |      2.50 | estimate         | [Link](https://a.aliexpress.com/_bNqur700)                     |
|   1 | -        | Battery               | LiPo 3.7V 900mAh, protected, JST PH 2.0 |     8.00 |      8.00 | estimate         | [Link](https://a.aliexpress.com/_bM24Duwg)                     |
|   1 | -        | PCB                   | JLCPCB order                            |    42.00 |     42.00 | your price       | -                                                              |

**Subtotal: $69.44**
