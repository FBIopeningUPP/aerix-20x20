<!-- boardrepo-badge:v1 -->
[![View on BoardRepo](https://boardrepo.com/badge/github.svg?v=2)](https://boardrepo.com/b/c47d0162-3a41-4751-b778-ff9b64e300f1?ref=github-readme)
<!-- /boardrepo-badge:v1 -->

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
- [gerbers and drill files](hardware/production/fc-v1/fc-v1.zip)
- [interactive BOM](hardware/production/fc-v1/ibom.html) (download and open in a browser)
- [bill of materials](BOM.csv)

## bill of materials

[BOM.csv](BOM.csv) is the full list of everything i actually buy for this project: the pcb fabrication, the solder paste stencil, the paste, flux, wick and tape i use to assemble it at home, and every component that goes on the board. it comes to about **$150** including shipping to india.

the board is 4 layers and 31 × 31 mm with a 20 × 20 mm mounting pattern, so it goes out as a 4-layer order with ENIG and a 0.12 mm frameless stencil. i place the parts by hand and reflow with hot air, so there is no pcb assembly service in that total.

| main parts | qty |
| --- | ---: |
| RP2354A microcontroller (QFN-60) | 1 |
| ICM-40609-D gyro + accelerometer (LGA-24) | 1 |
| W25Q128 16 MB blackbox flash | 1 |
| MP9943 5 V buck, TLV75533 and LP5907 3.3 V LDOs | 3 |
| DPS368 barometer (optional) | 1 |
| WS2812B-2020 RGB LEDs | 8 |
| USB4105 USB-C receptacle | 1 |
| 0402 / 0603 / 0805 / 1210 passives | 62 |
