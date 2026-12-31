# SSTC
My first tesla coil designed from scratch. It's a solid state tesla coli, running on 48V. I designed a custom PCB with full bridge and microcontroller interrupter, 3d models to print on a 3d printer and custom code for this project. I am building it because I thing tesla coils are really cool and I will probably learn and already lernt a lot from this project.

### Full 3D Assembly (CAD + PCB)
![Full 3D Assembly](images/assembly.png)

### PCB Design
![PCB 3D](images/pcb_3d.png)

![PCB 3D](images/pcb_2d.png)

### Schematic
![Schematic](images/schematic.png)

### Wiring Diagram
![Wiring Diagram](PCB/wiring_diagram.png)

## Key Specs & Design Notes
- Secondary coil: ~205mm pvc pipe, 0.22mm wire
- Primary coil: 3d printed coil former max 7 loops expected 3-4 loops, 1.5-2.5mm wire
- C_P3, C13–C16, R1–R4 for now do not place components they will be used for otional snubbers and they also make future upadate to DRSSTC posiible on the same PCB.
- The borad is 100mmx100mm and was routed by hand

OnShape link: 
https://cad.onshape.com/documents/3bd4a68f9c01cefcf3bf6e76/w/c9c36473a01a78889dd8403e/e/2bfe88f258e5b12638b85558

## Repository structure
- `/bom.csv` — complete BOM with links and shipping information
- `/hardware/` — KiCad files, gerbers.zip, schematic PDF, wiring_diagram
- `/cad/` — full assembly file (Assembly.step) + individual component .step files + STL files to print
- `/firmware/SSTC/SSTC.ino` — Code made using AI not tested but compiles and I checked it with my (small) knowledge abou coding
- `/images/` — scrennshots of the desing

## BOM
Full spreadsheet with descriptions and footprints: [`BOM.csv`](BOM.csv)

| Part | Qty | Store | PLN | USD | Link | Notes |
|---|---:|---|---:|---:|---|---|
| SK68-75SA (heatsink) | 1 | TME | 34.60 | 8.26 | [link](https://www.tme.eu/pl/details/sk68-75sa/radiatory/fischer-elektronik/) | shared heatsink Q1-Q4 |
| RK09D1130C2P (10k pot) | 3 | TME | 20.15 | 4.81 | [link](https://www.tme.eu/pl/details/rk09d1130c2p/potencjometry-jednoobrotowe-weglowe/alps/) | FREQ / DUTY / BPS |
| MKDS1.5/2-5.08 | 2 | TME | 9.31 | 2.22 | [link](https://www.tme.eu/pl/details/mkds1.5_2-5.08/listwy-zaciskowe-do-druku/phoenix-contact/1715721/) | J1 power in + J5 primary |
| MOF1WS-4K7 (4.7k 1W) | 20 | TME | 5.15 | 1.23 | [link](https://www.tme.eu/pl/details/mof1ws-4k7/rezystory-tht/sr-passives/) | MOQ 20, need 1 (bleeder) |
| RCA120610R0FKEA (10R 1206) | 10 | TME | 3.25 | 0.78 | [link](https://www.tme.eu/pl/details/rca120610r0fkea/rezystory-smd/vishay/) | MOQ 10, need 4 (R_G) |
| WR12W3R30FGL (3.3R 1206) | 10 | TME | 3.30 | 0.79 | [link](https://www.tme.eu/pl/details/wr12w3r30fgl/rezystory-smd/walsin/) | MOQ 10, need 2 (R_BS) |
| ERJ6ENF2201V (2.2k 0805) | 4 | TME | 2.07 | 0.49 | [link](https://www.tme.eu/pl/details/erj6enf2201v/rezystory-smd/panasonic/) | MOQ 4, need 1 (R11) |
| WR08X1002FTL (10k 0805) | 10 | TME | 0.73 | 0.17 | [link](https://www.tme.eu/pl/details/wr08x1002ftl/rezystory-smd/walsin/) | MOQ 10, need 8 |
| MPP-470NR15/400 (470nF MKP) | 10 | TME | 6.85 | 1.63 | [link](https://www.tme.eu/pl/details/mpp-470nr15_400/kondensatory-foliowe-tht/sr-passives/) | C_HF1/2 + C_P1\|\|C_P2 |
| ECEA1EKA470I (47uF 25V) | 2 | TME | 2.90 | 0.69 | [link](https://www.tme.eu/pl/details/ecea1eka470i/kondensatory-elektrolityczne-tht/panasonic/) | driver VCC |
| CE-100/25PHT-Y (100uF 25V) | 20 | TME | 6.83 | 1.63 | [link](https://www.tme.eu/pl/details/ce-100_25pht-y/kondensatory-elektrolityczne-tht/aishi/ewh1ev101e11ot/) | MOQ 20, need 2 (L7805) |
| UPW2A102MHD (1000uF 100V) | 1 | TME | 10.64 | 2.54 | [link](https://www.tme.eu/pl/details/upw2a102mhd/kondensatory-elektrolityczne-tht/nichicon/) | VBUS bulk cap |
| GRM31CR71H475KA12L (4.7uF 50V) | 3 | TME | 9.58 | 2.29 | [link](https://www.tme.eu/pl/details/grm31cr71h475ka12l/kondensatory-mlcc-smd/murata/) | bootstrap (2+1 spare) |
| CL21B104KCFSFNG (100nF 100V) | 10 | TME | 2.55 | 0.61 | [link](https://www.tme.eu/pl/details/cl21b104kcfsfng/kondensatory-mlcc-smd/samsung/) | MOQ 10, need 7 |
| SS14-DC (40V 1A SMA) | 25 | TME | 4.75 | 1.13 | [link](https://www.tme.eu/pl/details/ss14-dc/diody-schottky-smd/dc-components/ss14/) | MOQ 25, need 4 (D_G) |
| SS110-TSC (100V 1A SMA) | 3 | TME | 5.00 | 1.19 | [link](https://www.tme.eu/pl/details/ss110-tsc/diody-schottky-smd/taiwan-semiconductor/ss110/) | bootstrap (2+1 spare) |
| BAT54S-DIO (SOT-23) | 2 | TME | 1.01 | 0.24 | [link](https://www.tme.eu/pl/details/bat54s-dio/diody-schottky-smd/diotec-semiconductor/bat54s/) | GPIO19 clamp |
| BZT52C15-E3-08 (15V SOD-123) | 5 | TME | 4.51 | 1.08 | [link](https://www.tme.eu/pl/details/bzt52c15-e3-08/diody-zenera-smd/vishay/) | gate clamp |
| P6KE68A-DIO (TVS 68V) | 1 | TME | 1.36 | 0.32 | [link](https://www.tme.eu/pl/details/p6ke68a-dio/diody-tvs-tht-jednokierunkowe/diotec-semiconductor/p6ke68a/) | VBUS surge clamp |
| 006710054 (T6.3A 250VDC) | 1 | TME | 4.70 | 1.12 | [link](https://www.tme.eu/pl/details/006710054/bezpieczniki-5x20mm-zwloczne/eti-polam/) | 5x20mm ceramic fuse |
| KEYS3518P (fuse clips) | 2 | TME | 3.35 | 0.80 | [link](https://www.tme.eu/pl/details/keys3518p/gniazda-bezpiecznikowe-pcb/keystone/3518p/) | 2 clips for F1 |
| L7805CV (5V reg) | 1 | TME | 3.83 | 0.91 | [link](https://www.tme.eu/pl/details/l7805cv/stabilizatory-napiecia-nieregulowane/stmicroelectronics/) | +5V logic rail |
| IRS2186STRPBF (SOIC-8) | 4 | TME | 39.06 | 9.32 | [link](https://www.tme.eu/pl/details/irs2186strpbf/drivery-mosfet-igbt/infineon-technologies/) | gate drivers (2+2 spare) |
| IRFB4227PBF (TO-220) | 5 | TME | 40.96 | 9.78 | [link](https://www.tme.eu/pl/details/irfb4227pbf/tranzystory-z-kanalem-n-tht/infineon-technologies/) | 4 used + 1 spare |
| TO220-SET-S | 10 | TME | 19.68 | 4.70 | [link](https://www.tme.eu/pl/details/to220-set-s/radiatory-osprzet/stonecold/) | isolation Q1-Q4 (4+6 spare) |
| Female header 1x40 2.54mm | 1 | Allegro | 5.89 | 1.41 | [link](https://allegro.pl/produkt/gniazdo-kolkowe-goldpin-1x40-pin-zenskie-proste-2-54mm-489d880d-2048-49db-98ee-d922033e7c3c?offerId=16823106162) | already own |
| 290-2AB (L7805 heatsink) | 1 | TME | 2.31 | 0.55 | [link](https://www.tme.eu/pl/details/290-2ab/radiatory/wakefield-thermal/) | already own |
| XL7015 (5-80V buck) | 1 | Allegro | 6.71 | 1.60 | [link](https://allegro.pl/produkt/przetwornica-eleking-modul-step-down-xl7015-5-80v-arduino-7eede599-6b74-496e-afb3-98c4ae09f4a4?offerId=14284996873) | 48V -> 12V |
| ESP32 DevKit 30-pin | 1 | Allegro | 25.49 | 6.08 | [link](https://allegro.pl/oferta/imz-plytka-deweloperska-esp32-30pin-cp2102-usb-c-17560009677) | USB-C CP2102 |
| M3 hardware + wire + alu tape | 1 | local store | 20.00 | 4.77 | local store | mounting & wiring |
| 50mm PVC pipe (~25cm) | 1 | local store | 10.00 | 2.39 | local store | secondary former |
| 230V AC power cord | 1 | local store | 15.00 | 3.58 | local store | already own |
| DN2E 0.22mm wire (100g) | 1 | Allegro | 45.99 | 10.98 | [link](https://allegro.pl/oferta/drut-nawojowy-miedziany-dn2e-0-22mm-100g-285m-11357094198) | already own (~130m) |
| PETG filament (275g / 1kg) | 1 | 3dit | 8.22 | 1.96 | [link](https://sklep.3dit.pl/produkt/filament-prof-lab-petg-purple-1-75mm-1kg/) | already own, pro-rated |
| JLCPCB 2-layer PCB (5pcs) | 1 | JLCPCB | 10.31 | 2.46 | [link](https://cart.jlcpcb.com/quote) | 100x100mm HASL |
| Mean Well LRS-350-48 | 1 | StepperOnline | 93.33 | 22.27 | [link](https://www.stepperonline.pl/lrs-350-48-mean-well-350w-48vdc-7-3a-115-230vac-zasilacz-impulsowy-w-obudowie-lrs-350-48) | main 48V PSU |
| Shipping (JLCPCB) | 1 | JLCPCB | 32.60 | 7.78 | N/A | Global Standard |
| Shipping (TME) | 1 | TME | 17.10 | 4.08 | N/A | courier |
| Shipping (Allegro) | 1 | Allegro | 10.49 | 2.50 | N/A | delivery |
| Shipping (StepperOnline) | 1 | StepperOnline | 39.66 | 9.47 | N/A | DHL Paket (EU) |
| **Total including shipping** | — | **ALL** | **589.22** | **140.61** | — | To buy: 511.81 PLN ($122.13), Already own: 77.41 PLN ($18.48) |
