/*
 * AERIX-20x20 Betaflight target definition (RP2354A / RP2350A, QFN-60).
 *
 * This is written in the format used by the betaflight/config repo.
 * Pin names come from the fc-v1 schematic:
 *
 *   IMU ICM-40609-D : SCK GPIO10, MOSI GPIO11, MISO GPIO12, CS GPIO13, INT GPIO9
 *   Flash W25Q128   : SCK GPIO18, MOSI GPIO19, MISO GPIO20, CS GPIO21
 *   Baro DPS368     : SDA GPIO4,  SCL GPIO5
 *   VTX UART        : TX GPIO0 -> VTX_RX pad, RX GPIO1 -> VTX_TX pad
 *   ELRS UART       : TX GPIO26 -> ELRS_TX pad, RX GPIO27 -> ELRS_RX pad
 *   ESC telemetry   : GPIO3  -> ESC_TLM pad
 *   SmartAudio      : GPIO14 -> SMARTAUDIO pad
 *   Motors          : M1 GPIO22, M2 GPIO23, M3 GPIO24, M4 GPIO25
 *   LED strip       : GPIO8
 *   Status LED      : GPIO2
 *   Beeper gate     : GPIO17 (drives Q1, high = sound)
 *
 * The RP2354A has its 2 MB flash in the package and uses the same
 * RP2350A target; there is no external QSPI flash on this board.
 */

#pragma once

#define FC_TARGET_MCU     RP2350A
#define BOARD_NAME        AERIX_20X20
#define MANUFACTURER_ID   AERX

// Gyro / accelerometer
#define USE_GYRO
#define USE_ACC
#define USE_SPI_DEVICE_0
#define SPI0_SCK_PIN         PA10
#define SPI0_SDO_PIN         PA11
#define SPI0_SDI_PIN         PA12
#define GYRO_1_CS_PIN        PA13
#define GYRO_1_EXTI_PIN      PA9
#define GYRO_1_SPI_INSTANCE  SPI0

// Blackbox flash (W25Q128 on SPI1)
#define USE_FLASH
#define USE_FLASH_SPI
#define USE_FLASH_CHIP
#define USE_FLASH_W25Q128FV
#define FLASH_SPI_INSTANCE   SPI1
#define FLASH_CS_PIN         PA21
#define USE_SPI_DEVICE_1
#define SPI1_SCK_PIN         PA18
#define SPI1_SDO_PIN         PA19
#define SPI1_SDI_PIN         PA20
#define DEFAULT_BLACKBOX_DEVICE BLACKBOX_DEVICE_FLASH

// Barometer (DPS368, same driver as DPS310)
#define USE_BARO
#define USE_BARO_DPS310
#define I2C0_SDA_PIN         PA4
#define I2C0_SCL_PIN         PA5

// UARTs
#define UART0_TX_PIN         PA0   // VTX
#define UART0_RX_PIN         PA1
#define UART1_TX_PIN         PA26  // ELRS receiver
#define UART1_RX_PIN         PA27
#define PIOUART0_TX_PIN      PA14  // SmartAudio
#define PIOUART1_RX_PIN      PA3   // ESC telemetry
#define USE_RX_CRSF
#define DEFAULT_RX_FEATURE   FEATURE_RX_SERIAL
#define SERIALRX_PROVIDER    SERIALRX_CRSF
#define SERIALRX_UART        SERIAL_PORT_UART1

// Motors
#define MOTOR1_PIN           PA22
#define MOTOR2_PIN           PA23
#define MOTOR3_PIN           PA24
#define MOTOR4_PIN           PA25

// LEDs and beeper
#define LED0_PIN             PA2
#define LED_STRIP_PIN        PA8
#define USE_BEEPER
#define BEEPER_PIN           PA17
#define BEEPER_PWM_HZ        2730
