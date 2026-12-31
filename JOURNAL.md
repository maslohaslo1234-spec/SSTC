---
title: "SSTC"
github: "https://github.com/maslohaslo1234-spec/SSTC"
description: "My first tesla coil designed from scratch. It will be solid state tesla coil, running on 24-48V. I will design a custom PCB with full bridge and microcontroller interrupter. I am building it because I think tesla coils are really cool and I will probably learn a lot from this project."
created_at: "2026-12-11"
total_time: "32h 30m"
---

# SSTC Project Journal

Total time logged: **32h 30m** (7 entries)

---

# December 15, 2026: Defining the basic parameters of the project
<!-- fabricate:entry 6400 -->

I first established the voltage that the coil will operate at. I have a really good 24v power supply so that will be the main operating voltage, but I also have sk120 converter that can supply up to 36V so I am designing everything so I can also do test at those voltages. Next I determined the thickness of the wires that the secondary coil will be wound from. This was easy because I have a lot of 0.22mm enameled wire at home so I just figured why not use it for this project. I also decided that I will make cad model for the parts of this project and I will print them on my 3d printer. I also figured out the dimensions of the secondary coil. The coil bobbin won't be 3d printed because it would be hard to wound on the 3d printed bobbin because 3d printed surface is not smooth. I will probably make the coil bobbin from 50 mm diameter pvc pipe. Height of the secondary will be about 210-200 mm, I will use about half of my wire for that so if something goes wrong I can rebuild it. I also plan to 3d print a toroid that I will wrap with some metal foil to create a smooth surface of the top load.

![](https://fabricate.hackclub-assets.com/0abef156af6e94955ef4647b59508aef79623a0a62e3963ea70a8087ed1709f6/image-png/image.png)

**Total time spent: 1h 30m**

# December 18, 2026: Starting the schematic
<!-- fabricate:entry 6815 -->

Started the `SSTC_v1` schematic in KiCad and put together the first two functional blocks for the 24–36V half-bridge SSTC:

- **Power & regulation:** `J1` input with a `5A` fuse (`F1`), bulk decoupling (`1000 µF 63V` + `100 nF`), a header for the step-down converter (`J2`) to generate `+12V`, and an `L7805` (`U1`) with input/output decoupling (`100 nF` / `100 µF 25V`) for `+5V` logic.
- **Gate driver (`IR2184`):** Added `47 µF` + `100 nF` decoupling on `VCC`, pulled `/SD` up to `+5V` with `R1` (`10k`), routed `PWM` in, and wired the bootstrap path using a `0 Ω` resistor `R2`, `UF4007` diode (`D1`) and `C6` (`4.7 µF`) between `VB` and `VS` (`SW`), with `HO_DRV` and `LO_DRV` nets ready for the half-bridge.

Next up: verify `C6` value, add the MOSFET half-bridge (`TO-220` / `TO-247` candidates), gate resistors/diodes, and primary coupling capacitor.
![](https://fabricate.hackclub-assets.com/cea91543729b382d7624627075ae9979e4af055be74b9f79f4ddd8ef55bdd0ed/image-png/image.png)

**Total time spent: 1h 30m**

# December 27, 2026: CAD
<!-- fabricate:entry 8126 -->

In the last weeks I didn't do much for this project beacuse I was participating in the hack club advnt calendar but from now on I will try to lock in more on this project.

 Today I started the CAD because I didn't have acces to my main computer I was not able to continue the work on the schematic so I opened onshape on my laptop and started working.

 First I made the toroid for top load that I will later wrap in metal foil after it will be printed on my 3d printer. It has an outer diameter of 160mm and a tube diameter of 40mm. I also made a hole in the center for a screw that will help with connecting the end of the seconadry coil and possibly some breakout point later.
![](https://fabricate.hackclub-assets.com/d7cd04c55d7272430a61972f3ad5d8abad3c888b7505aca6eed021c8143b521a/image-png/image.png)
 I also added a monting spigot that the 50mm PVC pipe will slot onto.
![](https://fabricate.hackclub-assets.com/f4e18bec05daf488288b8ef2b05f806d08f7963340358e007763c80b38e1849e/image-png/image.png)

Then I created the primary coil former, I started with the mounting flange that has a diameter of 108mm and a thickness of 4mm. Next I added the former itself that has an inner dimater of 74mm and an outer dimater of 80mm. I added the slots for wire using helix with 7 turns and 4.5 pitch. So there is about 12mm of air gap betwen the primary and secondary windings. I also added holes for m3 screws in the flange and holes on the endings of the helix.
![](https://fabricate.hackclub-assets.com/405a1738dfaedc6db43e2da79ade93f96c187d1c67904e39feb179fe1fab946c/image-png/image.png)
Then I started the baseplate with holes for mounting the primary former and 4.2mm holes for mounting the whole assembly there is also another monting spigot for the pvc pipe to sit in. At the end I added a hole for the wires and added some fillet and chamfer to everything that needed it.
![](https://fabricate.hackclub-assets.com/d8c6d14f65f98d2947e245894c6e05bee9c3d832d31a4defc11e9d97d1f88da3/image-png/image.png)

I made a assmebly and also modeled the pvc pipe so it looks more complete:
![](https://fabricate.hackclub-assets.com/0ff21cf51e2e77631541b99bd66decbddc802b30c87c31d204f895dcf60acc4c/image-png/image.png)

**Total time spent: 4h**

# December 28, 2026: Big change
<!-- fabricate:entry 8252 -->

Yesterday I thought a lot about this project and I realized that the half bridge powered by 24V would give 12V on the coil with my current design that would give about 1-2cm sparks max. **Thats lame!** I think I can do better so I decided to change the driver architecture to **full bridge rectifier** ah sorry there is no rectifier (muscle memory). So it will use full bridge that itself would double the voltage of the old verison but I decided to **double the input voltage to 48V!** This means that I would have to buy a new power supply, but there will be 48V on the primary coil. This could produce **sparks even up to 10cm!** I know that will probably be harder but if I really lock in I think I can pull this off.

![](https://fabricate.hackclub-assets.com/7c9447c1aa2b1a7b9e44201c39839aea704cb00e41adcb69ac3642373253f668/image-jpeg/images.jfif)

**Total time spent: 30m**

# December 28, 2026 (entry 2): THE SHEMATIC
<!-- fabricate:entry 8339 -->

Today I started the schematic from scratch and I devided it to three main blocks:
1. Power supplying
2. Low current control
3. High current control

---

I started with the **Power supplying** section, first I added screw terminal `J1` for connecting the main power supply. I added 10A fuse for safety and two capcitors between those lines one is 1000uF/100V `C2` and the other one is 100nF/100V `C1`. I also placed 4.7k ohm resistor `R9` for dischargeing the big `C2` cap. There is also a P6KE68A `D1`, it will protect the circut from high voltage spikes that are above about 70V. Then I connected VBUS and GND to according lines and also added power flag there.
Next I pleced anothere conn `J2` for connecting the XL7015 buck converter that will safely lower the voltage to 12V. I choose XL7015 because it can take voltages up to 80V and thats needed because I incresed the input voltage to 48V, now I have a nice safety margin. I connected all of it's lines and added anothere pwr_flag.
After that I placed L7805 linear regulator `U1` and added four capcitor `C3-C6` that it needs and the power block is copleted!

![](https://fabricate.hackclub-assets.com/d648637dcdf0a28aad643f5f6ab53677b78144b1a81fc4e6cd0ff711f1555c27/image-png/image.png)

Then I started working on the **low current control** section I added an esp32 30pin symbol connected it to 3.3V, 5V and GND. I thought about the MOSFET drivers and decided to use **IR2181** `U3-U4`. I chose this driver because doesn't have dead time I will ganerated the dead time via the esp32 so I will have the chance to tune it well. So I connected HIN and LIN lines to the pins of the es32 as you can see in the schematic and added 10k ohm pull down resistor `R5-R8` to each one. I added capacitors `C7-C10` to the VCC on the drivers. Then I added the bootstrap circut to each driver. It consists of 3.3 ohm resitors from the VCC line and to it is connected the anode of a shottky diode and then the cathode is connected to VB of the driver. Then there are caps between VB and VS. Then I added 3 10k ohm potencjonometers for controling the rezonant frequency, duty cycle and BPS frequency. I also added a pin hader that can later be use for upgrading to DRSSTC.

![](https://fabricate.hackclub-assets.com/302868e7df943424404078d56a0bf3bcad1aebf8a871f97b99b38c1e2af8f97f/image-png/image.png)

And finally I started the High current control. I placed MOSFETs I chose IRFB4227PbF from what I read it seems like the best one for this project. I place labels as you can see on the schematic I added 10 ohm resistor a schottky diode and a 10k ohm rezitsor later I also added BZX55C15 there. and added a capacitors betwen vbus and gnd of each side.

![](https://fabricate.hackclub-assets.com/80d639134adf7495468cd3d1315f4e12d95c0ee4c4868a03c239c373836c8cfd/image-png/image.png)

I also made primary coil screw terminal connected the labels and added 3 capacitors but for now only one of those will be soldered in, the rest will be needed for the DRSSTC version.

![](https://fabricate.hackclub-assets.com/2f5a42b5171013c8c68e6af6e02b5d3cec9af72404f2e5e3270866c4fdf65ee8/image-png/image.png)

And when I finished the schematic I set all the footprints:

![](https://fabricate.hackclub-assets.com/77c19294f826234b40d0e2388f12f01a820629ba93233331d61c148c57309515/image-png/Zrzut%20ekranu%202026-12-28%20193639.png)

![](https://fabricate.hackclub-assets.com/60dfd90aae81782ec06e00b78b7bef46d98f4b06cb76f5a15b55b92b39724366/image-png/Zrzut%20ekranu%202026-12-28%20193650.png)

**Total time spent: 8h**

# December 29, 2026: Placement and routing
<!-- fabricate:entry 8461 -->

Today I spend almost my whole day for this project because I want to finish before 31.12 to get bonus scraps. So today I started with chosing how big the board will be, I chose **100-100mm** because this is the max size that fits to the lowest prize category for most manufacturers. I started placing all the components, it was by far the most chellenging part of this project for me but when I finished I landed on something like this:

![](https://fabricate.hackclub-assets.com/7497bb9ac1e688e0b7b8f3008f188f02bb6fb676a8019923f72cb419e668fca6/image-png/image.png)
I changed some of the components to SMD so they fit better on the back side.

Then I started routing traces, this was pretty enjoyable for me. When I connected everything and fixed some DRC errors it looked like this:
![](https://fabricate.hackclub-assets.com/cd3aeb560a6966419e2f1d91ac399d9fb97fc81fcdb9ac5fc3ea64bb7dcf0271/image-png/image.png)


Today I won't be discribing in as much detail because I am exausted from a whole day of working on this, I may write a bit more here later.

**Total time spent: 8h**

# December 31, 2026: BOM, readme, and final pulishes
<!-- fabricate:entry 8671 -->

Today and yesterday (30-31.12) I made the whole BOM.CSV I used AI to make a sketch and then I slowly filled it. While doing it I found ou a few things:
- IR2181PBF is not avalible anywhere so I decided to change to IRS2186STRPBF. Becuase of that I needed to change the footprint to SOIC 8 and rewire the driver part of the board. 
- I relized that the C_P capacitors were wrongly wired (series instead of parallel) on the schmetic as well as on the board so I fixed it.
- I also changed from 4 separete hetsinks to on big heat sink whitch I will drill hole to srew the mosfets into with insulating pads (TO220-SET-S).
![](https://fabricate.hackclub-assets.com/ea6d3d013c79532ed2498ca443207b03bcfe372f06b3d7cf0632cefea503b55a/image-png/image.png)
I exported the PCB as a .STEP file and added it to the onshape assmebly
I made a basic firmware using AI and I analised and tried to uderstand it. I think that I understood most of it. I am not counting the time spend on it.
Then I wrote the readme.md myself added all the nessesary files to the repo and made some screenshots that I added to the readme.

**Total time spent: 9h**
