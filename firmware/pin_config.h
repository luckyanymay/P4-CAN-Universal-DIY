#pragma once
// WCS / HuiQin ESP32-P4 CB V3.2 system board (SCH 2026-07-23)
// Verified against "ESP32-P4 CB V3.2_SCH.pdf" pages 1, 2 and 5.
//
// CAN1 = onboard U11 TJA1050  : P4 GPIO33 (TXD) / GPIO34 (RXD)
// CAN2 = external 3.3V xcvr   : P4 GPIO22 (TXD) / GPIO23 (RXD)
// CAN3 = external 3.3V xcvr   : P4 GPIO26 (TXD) / GPIO27 (RXD)
//
// C6 = ESP-Hosted over SDIO (P4 SDMMC slot 1, GPIO matrix):
//   CLK=54 CMD=53 D0=49 D1=50 D2=51 D3=52  EN/RESET=19
//   C6 BOOT is strapping GPIO8/9 on the C6 module, NOT controlled by P4.
//   HOSTED_C6_BOOT is only used as pinMode(INPUT) by p4_network.h;
//   GPIO6 is I2S0_LRCK (audio unused by this firmware).
#define CAN_BODY_TX 33
#define CAN_BODY_RX 34
#define CAN_CHASSIS_TX 22
#define CAN_CHASSIS_RX 23
#define CAN_PARTY_TX 26
#define CAN_PARTY_RX 27

#define HOSTED_CLK 54
#define HOSTED_CMD 53
#define HOSTED_D0 49
#define HOSTED_D1 50
#define HOSTED_D2 51
#define HOSTED_D3 52
#define HOSTED_RESET 19
#define HOSTED_C6_BOOT 6
