<!-- boardrepo-badge:v1 -->
[![View on BoardRepo](https://boardrepo.com/badge/github.svg?v=2)](https://boardrepo.com/b/c47d0162-3a41-4751-b778-ff9b64e300f1?ref=github-readme)
<!-- /boardrepo-badge/v1 -->

# **AERIX**

![AERIX 3D render](images/aerix-board-render.png)

i wanted to design my own flight controller for fpv racing, so i made aerix. it fits a 20×20 mm stack and runs on an rp2354a with an icm-40609-d gyro.

i went with solder pads for the esc, receiver and vtx to keep the board small. the 8 rgb leds around the corners are there because they look cool af.

## front and back

| front | back |
| :---: | :---: |
| ![Front of AERIX](images/aerix-front-render.png) | ![Back of AERIX](images/aerix-back-render.png) |

## copper layers

![All four AERIX copper layers](images/layers/aerix-copper-layers.png)

<details>
<summary>see each layer up close</summary>

| front copper | inner copper 1 |
| :---: | :---: |
| ![Front copper](images/layers/01-front-copper.png) | ![Inner copper 1](images/layers/02-inner-copper-1.png) |

| inner copper 2 | back copper |
| :---: | :---: |
| ![Inner copper 2](images/layers/03-inner-copper-2.png) | ![Back copper](images/layers/04-back-copper.png) |

</details>

## files

- [kicad project](hardware/fc-v1/fc-v1.kicad_pro)
- [full board step model](cad/AERIX-20x20.step)
- [gerbers and drill files](hardware/production/fc-v1/fc-v1.zip)
- [interactive BOM](hardware/production/fc-v1/ibom.html) (download and open in a browser)
- [bill of materials](BOM.csv)
- [firmware and betaflight config](firmware/)

## assembly

all the parts are on the front side so its one pass:

1. stencil the paste through the 0.12 mm frameless stencil. pitch is small so wipe the stencil between boards.
2. place the rp2354a, the icm-40609-d, the w25q128 and the buck/ldo first, then the passives, then the usb-c and the leds last.
3. reflow with hot air, keep the air moving over the whole board instead of sitting on one spot.
4. check the qfn and lga pads under magnification, mainly the rp2354a ground pad and the corners of the gyro.
5. dont put it on the stack until the rails check out.

### first power up

1. plug in usb-c with no esc or vtx attached. the buck should make 5v and the ldo should make 3.3v.
2. check 3.3v on TP5 (3V3_MAIN) and check that 3V3_IMU is there at the gyro.
3. put it on a bench supply on VBAT, bring it up slowly and check the 5v buck again before connecting anything else.
4. only then fit it to the stack and solder the esc, receiver and vtx pads.

## firmware and flashing

it runs betaflight. the target config and pin map are in
[firmware/betaflight/config.h](firmware/betaflight/config.h) and the steps
are in [firmware/README.md](firmware/README.md).

1. build the target from `firmware/betaflight/config.h` (or flash the
   `PICO2_2350A` target and remap pins with the cli).
2. unplug usb, hold the BOOT button (SW1) and plug usb back in. the rp2354a
   shows up as a `RPI-RP2` drive.
3. drag the `.uf2` onto that drive and check in the betaflight app that the
   gyro (icm-40609-d), baro (dps368) and the flash show up.
4. apply [firmware/betaflight/cli.txt](firmware/betaflight/cli.txt) for the
   receiver and motor settings. receiver is elrs (crsf) on the elrs pads.

swd test points are there for debugging: TP1 SWCLK, TP2 SWDIO, TP3 RUN,
TP4 GND, TP5 3V3.

### about the osd

this board has no analog osd chip and no video in/out pads so theres nothing
wired for a max7456 style osd or the new betaflight rp2350 pixel osd. right
now the osd only works with a digital vtx that takes msp displayport on uart0
(the vtx pads). for analog osd i have to add the video circuit on the next
revision.

also there is no battery voltage divider on this board yet, so betaflight
cant show pack voltage as it stands.

## bill of materials

[BOM.csv](BOM.csv) is the full list of everything i buy for this project: the pcb fabrication, the solder paste stencil, shipping and every component that goes on the board with its own part link. it comes to about **$70** including shipping to india.

all the passives are exact lcsc parts instead of kits now, so the odd values like 27R, 52.3k and the 10pf/10nf caps are the right parts and not a guess.

the board is 4 layers and 31 × 31 mm with a 20 × 20 mm mounting pattern, so it goes out as a 4-layer order with ENIG and a 0.12 mm frameless stencil. i place the parts by hand and reflow with hot air, so there is no pcb assembly service in that total.

| part | qty | price (usd) | link |
|---|---:|---:|---|
| PCB fabrication - 4 layer, 31 x 31 mm, 1.6 mm, blue mask, ENIG, 5 pcs | 5 | $21.10 | [buy](https://jlcpcb.com/) |
| Frameless solder paste stencil - 100 x 100 mm, 0.12 mm | 1 | $3.10 | [buy](https://jlcpcb.com/pcb-stencil) |
| Shipping - DHL, PCB + stencil to India | 1 | $25.00 | [buy](https://jlcpcb.com/help/article/shipping) |
| RP2354A - microcontroller, QFN-60 7x7 mm | 1 | $1.19 | [buy](https://www.lcsc.com/product-detail/C41378174.html) |
| ICM-40609-D - gyro + accelerometer, LGA-24 | 1 | $5.54 | [buy](https://www.mouser.in/en/ProductDetail/TDK-InvenSense/ICM-40609-D) |
| W25Q128JVPIQ - 16 MB blackbox flash, WSON-8 | 1 | $1.94 | [buy](https://www.lcsc.com/product-detail/C190862.html) |
| MP9943GQ-Z - 5 V 3 A buck, QFN-8 | 1 | $3.04 | [buy](https://www.lcsc.com/product-detail/C477821.html) |
| TLV75533PDQNR - 3.3 V LDO, X2SON-4 | 1 | $0.25 | [buy](https://www.lcsc.com/product-detail/C2861882.html) |
| LP5907MFX-3.3/NOPB - 3.3 V low-noise LDO, SOT-23-5 | 1 | $0.45 | [buy](https://www.lcsc.com/product-detail/C80670.html) |
| DPS368XTSA1 - barometer, LGA-8 | 1 | $4.03 | [buy](https://www.lcsc.com/product-detail/C3232508.html) |
| TPD2EUSB30ADRTR - USB ESD protection, SOT-9X3-3 | 1 | $0.20 | [buy](https://www.lcsc.com/product-detail/C94934.html) |
| PMEG4010CEH,115 - 40 V 1 A Schottky, SOD-123F | 2 | $0.15 | [buy](https://www.lcsc.com/product-detail/C193342.html) |
| BAT54WS - 40 V Schottky, SOD-323 | 1 | $0.03 | [buy](https://www.lcsc.com/product-detail/C3040452.html) |
| 2N7002BK,215 - N-MOSFET, SOT-23 | 1 | $0.05 | [buy](https://www.lcsc.com/product-detail/C282405.html) |
| WS2812B-2020-V6 - addressable RGB LED, 2x2 mm | 8 | $0.96 | [buy](https://www.lcsc.com/product-detail/C52917434.html) |
| LTST-C191KRKT - red 0603 status LED | 1 | $0.05 | [buy](https://www.lcsc.com/product-detail/C125099.html) |
| ABM10-167-12.000MHZ-T3 - 12 MHz crystal, 2.5x2.0 mm | 1 | $0.70 | [buy](https://www.digikey.in/en/products/detail/abracon-llc/ABM10-167-12-000MHZ-T3/6140264) |
| AOTA-B201610S3R3-101-T - 3.3 uH inductor, 2.0x1.6 mm | 1 | $0.20 | [buy](https://www.lcsc.com/product-detail/C42411119.html) |
| ANR4020T100M - 10 uH 1 A inductor, 4x4x1.8 mm | 1 | $0.15 | [buy](https://www.lcsc.com/product-detail/C6808085.html) |
| USB4105-GF-A - USB-C receptacle, 16P | 1 | $0.80 | [buy](https://www.digikey.in/en/products/detail/gct/USB4105-GF-A/11198441) |
| LS128C3D-T - tactile switch 4.2 x 3.2 x 2.5 mm (BOOT) | 1 | $0.10 | [buy](https://www.lcsc.com/product-detail/C962546.html) |
| 0402 4.7 uF 6.3 V X5R capacitor (C307423) - C1, C11, C12 | 3 | $0.03 | [buy](https://www.lcsc.com/product-detail/C307423.html) |
| 0402 100 nF 16 V X7R capacitor (C1525) - C9 C10 C13 C14 C18 C20-C24 C42-C49 | 25 | $0.25 | [buy](https://www.lcsc.com/product-detail/C1525.html) |
| 0402 10 pF 50 V C0G capacitor (C106199) - C15, C16 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C106199.html) |
| 0402 10 nF 50 V X7R capacitor (C15195) - C19 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C15195.html) |
| 0603 2.2 uF 10 V X5R capacitor (C23630) - C17 C30-C33 | 5 | $0.05 | [buy](https://www.lcsc.com/product-detail/C23630.html) |
| 0603 1 uF 50 V X7R capacitor (C29936) - C27 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C29936.html) |
| 0805 22 uF 10 V X5R capacitor (C29277) - C28, C29 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C29277.html) |
| 1210 10 uF 50 V X7R capacitor (C138687) - C25, C26 | 2 | $0.10 | [buy](https://www.lcsc.com/product-detail/C138687.html) |
| 0402 33 ohm 1% resistor (C25105) - R1 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C25105.html) |
| 0402 1 kohm 1% resistor (C11702) - R2, R3 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C11702.html) |
| 0402 4.7 kohm 1% resistor (C25900) - R4, R5 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C25900.html) |
| 0402 1 Mohm 1% resistor (C26083) - R6 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C26083.html) |
| 0402 52.3 kohm 1% resistor (C26982) - R7 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C26982.html) |
| 0402 10 kohm 1% resistor (C25744) - R8 R25 R28-R31 | 6 | $0.06 | [buy](https://www.lcsc.com/product-detail/C25744.html) |
| 0402 20 ohm 1% resistor (C25089) - R9 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C25089.html) |
| 0402 100 ohm 1% resistor (C25076) - R19 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C25076.html) |
| 0402 100 kohm 1% resistor (C25741) - R20 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C25741.html) |
| 0402 5.1 kohm 1% resistor (C25905) - R21, R22 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C25905.html) |
| 0402 27 ohm 1% resistor (C25100) - R23, R24 | 2 | $0.02 | [buy](https://www.lcsc.com/product-detail/C25100.html) |
| 0402 330 ohm 1% resistor (C25104) - R32 | 1 | $0.01 | [buy](https://www.lcsc.com/product-detail/C25104.html) |
| **total** | | **$69.73** | |
