---
title: "lp3"
github: "https://github.com/rosikur/lp3"
description: "sighs audibly \nmp3 player the looooooong way like a pinecil lol"
created_at: "2026-12-23"
total_time: "31h"
---

# December 24, 2026: Started the Scxhematic aka initial entry

<!-- fabricate:entry 7637 -->

I've started the schematic and we are using the ESP32 Super Mini C, the BQ2 4074, a LiPo pouch battery, TRRS headphone jack, TPA 6132A2 RTE, PCM 5102A, an SD card slot, and the 0.91 inch OLED. The funny thing I've noticed with the PCM5102A is that making the schematic is really annoying because the chip placement is really bad on the symbol. So I had to use a lot of net labels to make it outside of the chip so that you can still read it. At this point, I've only wired the PCM 5102A and the CPA 6132A2RTE and the audio jack. The only issue is that I haven't done the CPA 6132 fully, as I still need to set the gain and turn it on with EN input high, but that should take a second. I've also wired the OLED. An issue that we have is that we don't have enough GPIO for all the buttons, but we will instead use a resistance ladder so that we can have 5 buttons while still having the buttons without taking more GPIO pins.

![](https://fabricate.hackclub-assets.com/72c8dfcab2af89528f5f659c4c9292e083302ce433ca749301301752736c4473/image-png/image.png)

**Total time spent: 5h**

# December 24, 2026 (entry 2): almost done with the Schematic

<!-- fabricate:entry 7673 -->

Yo, we are almost done with the schematic. The only thing we need to add is the button ladder, so a resistor ladder with buttons on it. While making the schematic, I did a kinda annoying mistake. When I added the ESP32 Super Mini, I forgot that it doesn't have a 5V input, 5V output like a Raspberry Pi. So we had to add a power regulator, the AP211-2K, but that would be the last component we need to add onto the schematic. The only thing left to add is the, like I said, resistor ladder. The schematic was kinda annoying, especially the battery charger, but since I've made it before, it wasn't that hard. And yeah, like I've made a MP3 player before, it's not that hard, it's just very annoying with all that parts

![](https://fabricate.hackclub-assets.com/18dc027352516a5b9e4f02f8391d18eb7e5d06674d8f8b4e113296753dd93b74/image-png/image.png)

**Total time spent: 4h**

# December 24, 2026 (entry 3): finished the schematic and started organizing and routingpcb

<!-- fabricate:entry 7694 -->

So since we have the plan is to make something ultra compact, Routing to PCB is going to be a really big issue. So I've been sitting on the PCB for the last 4 hours. I've routed the ICs, but I still have to figure out how to fit them inside the PCB. update how it looks.
![](https://fabricate.hackclub-assets.com/75f8c12d3c837457c88e804a40fdfd03e646d37b84f64166b829ac7012503a20/image-png/image.png)
![](https://fabricate.hackclub-assets.com/1dcc73e4a6614acab096539dd049fa4a8f5c0bf0b9c95684db8daa9aa14812e7/image-png/image.png)

**Total time spent: 4h**

# December 25, 2026: (almost) finished the PCB

<!-- fabricate:entry 7785 -->

Yo
PCB routing is done . It was super Difficult but I got it Through ,as this was my 2nd experience making a Digital Audio Player I know what was going to follow me. Please listen to me do not do not do not make a DAP its hell on earth. Anyways were done but i will add some Silkscreen

![](https://fabricate.hackclub-assets.com/e3f834d4c197b5473da79582d04024d26e3ecc39af6302ec24746d684f7b8374/image-png/image.png)
![](https://fabricate.hackclub-assets.com/54546e0f3c4b8bce6d58d9e7d0240b190a581b65b1b28230a61c95ba417da8f9/image-png/image.png)
![](https://fabricate.hackclub-assets.com/32fb9a1a5ccad7bbe52d3b3bbf4d224182b014b201d43df9763ab91b525891ac/image-png/image.png)

Ill go work on the Silkscreen and then the Firmware and lastly the CAD.
xoxo
Oh fuck i need to add mounting holes too c ya ltr

**Total time spent: 7h**

# December 26, 2026: finished the firmware

<!-- fabricate:entry 7913 -->

Alright, so since yesterday evening I've been working on the software. The biggest issue was making the IDE which I work with the ESP32. My main issue was that the antivirus of Windows scanned everything, which made it so that it was really slow to compile by installing the dependencies. So I did a hard reset on my laptop, I cleared the cache, I plugged it out of the power, and I turned it off in the antivirus settings. So the firmware is now done. It was heavily inspired by AI, so I could now lie or something, but yeah, the software was influenced by AI. I prompted it what I wanted, it did what I wanted. I know what the software does, so I'm fine with that. BTW I MADE the Design in Lopaka!!! In the PCB I will add 4 corners so that we can attach it better. I was starting the cad now, but I saw the cad and I think it would be really hard to attach something like that. So I'm going to add 4 corners where we can add mounting brackets so that we can mount it easier in the case. And also I'm going to move the audio jack a little bit forward so that it looks better and it's easier to attach a case to it.
![](https://fabricate.hackclub-assets.com/40420cd2394513a726f5bffecad7a995e1a1bd3c0235188ed6e32e11fea13d8f/image-png/image.png)

**Total time spent: 5h**

# December 27, 2026: Cadded the Cad

<!-- fabricate:entry 8042 -->

Yo, so I made a cad now. The most difficult thing was that my iPad didn't have enough charge to keep working, but it happens, so we got through it. I did a commit on GitHub, but I kinda forgot to add the cad files into the GitHub repo, so I still have to do that. But once I'm done with that, I can easily work. Well, then I'd be pretty much done. I only have to write the me and the BOM.

![](https://cdn.hackclub.com/01a2b75c-8514-7bc6-b05d-f83e628321ff/img_2451.png)

**Total time spent: 3h**

# December 27, 2026 (entry 2): wrote the readme

<!-- fabricate:entry 8093 -->

wrote the readme tbf im at my local hackerspace so i got distracted a thousand times but im finally done so time to write the bom which I absolutley i hate with all my heart.

![](https://fabricate.hackclub-assets.com/3b2eff7569ec92a2e1c4eafa2c666beede29e7e202ac9be2fd5376cdd2c0784e/image-png/image.png)

**Total time spent: 2h**

# December 29, 2026: added the bom

<!-- fabricate:entry 8419 -->

bom has been written ,and readme was improved a tiny bit. To be honest i hate doing bom primarilly because my Laptop is really bad at Multitasking but that will change soon.

![](https://fabricate.hackclub-assets.com/3bac5f511a8de32b807f1778d7bdf881b48f827cb67c6dd221b2e2cd7737367b/image-png/image.png)

**Total time spent: 1h**
