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

| Qty ordered | Size | Type | Value / part | Unit USD | Total USD | Note | Link |
| ----------: | --- | --- | --- | ---: | ---: | --- | --- |
| 100 | 0603 SMD | Capacitor | 100nF | 0.039 | 3.94 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=0603B104J500CT) |
| 100 | 0603 SMD | Capacitor | 1uF 6.3V | 0.040 | 3.97 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=CL10A105KQ8NNNC) |
| 100 | 0603 SMD | Capacitor | 2.2uF | 0.042 | 4.22 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=CC0603KRX5R6BB225) |
| 100 | 0603 SMD | Capacitor | 4.7uF | 0.044 | 4.38 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=LMK107BJ475KA-T) |
| 50 | 0603 SMD | Capacitor | 10uF | 0.132 | 6.59 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=CL10A106KP8NNNC) |
| 250 | 0603 SMD | Resistor | 1.5k | 0.005 | 1.27 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=WR06X1501FTL) |
| 100 | 0603 SMD | Resistor | 2k | 0.020 | 1.96 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=ERJ3EKF2001V) |
| 100 | 0603 SMD | Resistor | 2.2k | 0.004 | 0.45 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=WR06X2201FTL) |
| 100 | 0603 SMD | Resistor | 4.7k | 0.019 | 1.87 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=ERJ3EKF4701V) |
| 300 | 0603 SMD | Resistor | 10k | 0.010 | 2.96 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=ERJ3EKF1002V) |
| 500 | 0603 SMD | Resistor | 22k | 0.003 | 1.49 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=WR06X2202FTL) |
| 100 | 0603 SMD | Resistor | 100k | 0.009 | 0.92 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=ERJ3EKF1003V) |
| 10 | 0805 SMD | LED | Green | 0.088 | 0.88 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=OF-SMD2012G) |
| 10 | 0805 SMD | LED | Red | 0.073 | 0.73 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=OF-SMD2012R) |
| 2 | - | Charger IC | BQ24075RGTT | 3.873 | 7.75 | TME incl. 19% VAT - WRONG PART: design uses BQ24074 | [Link](https://www.tme.eu/en/katalog/?search=BQ24075RGTT) |
| 25 | - | 3.3V regulator | AP2112K-3.3 | 0.176 | 4.40 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=AP2112K-3.3TRG1) |
| 3 | - | microSD socket | Molex 47219-2001 | 1.897 | 5.69 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=MX-47219-2001) |
| 25 | - | Push button | PTS810 | 0.496 | 12.41 | TME incl. 19% VAT | [Link](https://www.tme.eu/en/katalog/?search=PTS810SJM250SMTRLF) |
| 1 | - | Shipping | TME transport | 10.058 | 10.06 | TME incl. 19% VAT | - |
| 1 | - | Battery | LiPo 3.7V 900mAh 703040 (4-pack) | 12.85 | 12.85 | AliExpress - link is a search, not the exact listing | [Link](https://www.aliexpress.com/wholesale?SearchText=703040%20900mAh%20lipo%204pcs) |
| 2 | - | Microcontroller board | ESP32-C3 SuperMini | 3.69 | 7.38 | AliExpress - link is a search, not the exact listing | [Link](https://www.aliexpress.com/wholesale?SearchText=ESP32-C3%20SuperMini) |
| 2 | - | OLED display | 128x32 I2C | 2.58 | 5.16 | AliExpress - link is a search, not the exact listing | [Link](https://www.aliexpress.com/wholesale?SearchText=0.91%20OLED%20128x32%20I2C) |
| 1 | - | Audio jack | 3.5mm (PJ-320D type) | 5.53 | 5.53 | AliExpress - link is a search, not the exact listing | [Link](https://www.aliexpress.com/wholesale?SearchText=PJ-320D) |
| 1 | - | Shipping | AliExpress battery shipping | 11.10 | 11.10 | AliExpress | - |
| 1 | - | Import charges | Import tax and fees | 18.66 | 18.66 | AliExpress | - |
| 5 | - | PCB | JLCPCB prototype (5 pcs) | 2.60 | 13.00 | JLCPCB | - |
| 1 | - | Stencil | JLCPCB SMT stencil | 7.22 | 7.22 | JLCPCB | [Link](https://jlcpcb.com/pcb-stencil) |
| 1 | - | Shipping | JLCPCB estimate | 22.04 | 22.04 | JLCPCB | - |
| 1 | - | DAC IC | PCM5102APWR | 3.50 | 3.50 | NOT ORDERED YET - estimate | [Link](https://www.mouser.de/en/ProductDetail/Texas-Instruments/PCM5102APWR?qs=E2%2FxqS9xjzrfECkwEYoiyg%3D%3D) |
| 1 | - | Headphone amp IC | TPA6132A2RTER | 2.00 | 2.00 | NOT ORDERED YET - estimate | [Link](https://www.tme.eu/en/katalog/?search=TPA6132A2RTER) |
| 1 | - | Battery connector | JST S2B-PH-K-S | 0.15 | 0.15 | NOT ORDERED YET - estimate | [Link](https://www.tme.eu/en/katalog/?search=S2B-PH-K-S) |

| Cost summary | Total USD | Note |
| --- | ---: | --- |
| TME total | 75.93 | Paid in EUR, converted at 1.07 |
| AliExpress total | 60.25 | After $0.43 coin discount |
| JLCPCB total | 42.26 | - |
| Carts total | 178.44 | - |
| **Grand total** | **184.09** | - |
