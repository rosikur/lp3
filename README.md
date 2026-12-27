# lp3

A Small Cheap and Compact Audio Player based on the ESP32 C3 , the PCM5102A and the TPA6132A2 Chips. With a 900 mAh Battery, an Micro SD Card Slot, an OLED and A TRRS Jack. Running on the BQ24074 and AP2112K-3.3. In cased in Transparent PETG
The Software is written in C++ and the OLEDs Design made in Lopaka. Claude by Antphropic has aided me in writing it.
Currently the Software is very rudamentary it makes volume and pause work . When turning on it shuffels the playlist and selects a random song. It supports .AAC .OPUS .FLAC and ofc .mp3 unforunatly .m4a files wont work you may have to chsnge them to .aac files since their Codec is the same via ffpeg.

For the Software I am PLannig to add Snake and a File Selector and LYRICS but take it with a grain of Salt it will take a couple of months for my Project to get approved , ordered Soldered you know the spiel. Enough Chit Chat lets do those important things.

## Features

- Digital Audio Player
- Open Source Software
- reallly cool case
  Basically it reads your sd card and plays it for you :sob:

## Pictures

## ASSembley

# PCB

Order it off JLCPCB via the Gerbers and selct leaded HASL with a Purple PCB Color(optioal more expensive but cute) also get a stencil top and bottom
![alt text](https://cdn.hackclub.com/01a2b79a-9de8-7789-ad3c-728746d2f604/image.png)

Also get some Solder Paste! And buy all the parts off the BOM and Solder everything with a hotplate if you dont have one your local Hackerspace probably does (Shoutout C3PB)
Once Soldered flash the firmware with ESP tool with

```Bash
pip install  esptool
python -m esptool --chip esp32c3 --port COMx write_flash 0x0 firmware.bin
```

# 3d Print
