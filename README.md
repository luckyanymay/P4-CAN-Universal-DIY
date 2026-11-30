# P4-CAN Universal — WCS ESP32-P4 CB V3.2 DIY

Board adaptation of **[P4-CAN Universal v3.35.3](https://github.com/06066060606060/T-Unleash_APP)** for the
**慧勤智远 (HuiQin) ESP32-P4 CB V3.2** system board (ESP32-P4NRW32 + ESP32-C6, 16 MB flash).

> **GPL-3.0-or-later. Research / off-road use only. No warranty.**
> CAN injection can affect vehicle behaviour and may be illegal in your jurisdiction.
> You are responsible for how you use this firmware.

---

## What this is

The upstream project targets the Waveshare ESP32-P4-WIFI6 board. This fork keeps the upstream application
(web dashboard, OTA, BLE, NVS, three TWAI buses) and changes only the board-level configuration:

| Item | Upstream (Waveshare) | This board (WCS P4 CB V3.2) |
|---|---|---|
| CAN1 TX / RX | GPIO20 / 21 | **GPIO33 / 34** (onboard U11 TJA1050) |
| CAN2 TX / RX | GPIO22 / 23 | **GPIO22 / 23** (external transceiver) |
| CAN3 TX / RX | GPIO26 / 27 | **GPIO26 / 27** (external transceiver) |
| C6 SDIO CLK/CMD/D0-D3 | 18 / 19 / 14-17 | **54 / 53 / 49 / 50 / 51 / 52** |
| C6 EN / RESET | GPIO54 | **GPIO19** |
| Flash | 32 MB build | **16 MB build** (`app3M_fat9M_16MB`) |

The board has **one** onboard CAN channel (U11 TJA1050). Two external **3.3 V** CAN transceivers
(SN65HVD230 / TJA1051T/3) are required for CAN2/CAN3.

## Hardware

- 慧勤智远 ESP32-P4 CB V3.2 (16 MB QSPI flash, 32 MB PSRAM, ESP32-C6) × 1
- **3 × SN65HVD230** (or TJA1051T/3) 3.3 V CAN transceivers — 2 required; the 3rd allows an all-external
  setup (recommended if the onboard TJA1050 RXD is 5 V)
- 2.54 mm Dupont wires: female-female × 2, male-female × 1 (10 cm)
- 12 V → 5 V DC-DC, ≥ 2 A, fused (1–2 A)
- USB-C JTAG cable (native USB, GPIO24/25)
### BOM (Taobao reference, 2026-11-30)

| Item | Qty | Unit (CNY) | Subtotal |
|---|---:|---:|---:|
| 慧勤智远 ESP32-P4 CB V3.2 LVGL basic kit | 1 | 99.80 | 99.80 |
| SN65HVD230 CAN module | 3 | 4.20 | 12.60 |
| Dupont 2.54 mm F-F 10 cm (10 colors) | 2 | 1.37 | 2.74 |
| Dupont 2.54 mm M-F 10 cm (10 colors) | 1 | 1.54 | 1.54 |
| **Total** | | | **116.68** |

Prices exclude shipping. Full notes: [docs/BOM.md](docs/BOM.md) · [CSV](docs/BOM.csv).

## Pin map

| Function | P4 GPIO | Board location |
|---|---|---|
| CAN1 TX / RX (onboard U11) | 33 / 34 | J1 terminal; P6-20 / P6-17 are test points |
| CAN2 TX / RX | 22 / 23 | P6-33 / P6-35 (silkscreen 22 / 23) |
| CAN3 TX / RX | 26 / 27 | P6-37 / P6-38 (silkscreen 26 / same-column lower pin) |
| C6 SDIO CLK/CMD/D0-D3 | 54 / 53 / 49 / 50 / 51 / 52 | onboard, no external wiring |
| C6 EN | 19 | onboard |
| C6 WKUP | 12 | onboard, reserve |
| USB-C JTAG | 24 / 25 | flashing + serial log |
| UART0 (CH343P) | 37 / 38 | spare serial |

![Three-channel CAN wiring](docs/wiring-3can.png)

P6 2×20 header detail: [docs/p6-header.png](docs/p6-header.png)

## Wiring summary

| Channel | Transceiver | P4 TX/RX | Tesla X179 |
|---|---|---|---|
| CAN1 BODY | onboard U11 TJA1050 | 33 / 34 (J1) | 20-pin 9/10; 26-pin 18/19 |
| CAN2 CHASSIS | external #2 | 22 / 23 (P6-33/35) | 13/14 |
| CAN3 PARTY | external #3 | 26 / 27 (P6-37/38) | 20-pin 2/3; 26-pin TBD |

- External transceiver: `VCC → P6-3/4 (3V3)`, `GND → P6-5/6`, `CTX → P4 TX`, `CRX → P4 RX`,
  `Rs → GND`, **remove the 120 Ω termination on the module**.
- Remove onboard **R3 120 Ω** for a vehicle installation (the car bus is already terminated at both ends).
- Power: X179 15 (+12 V) → fuse → 12 V→5 V ≥ 2 A → P6-1/2 (SYS_5V); common ground with X179 20/26.
- **Never connect 12 V to a CAN terminal.** Use twisted pair for CANH/CANL.

## Build

Requirements: **Arduino-ESP32 core 3.3.12**, `arduino-cli`.

```bash
arduino-cli core install esp32:esp32@3.3.12

arduino-cli compile \
  --fqbn "esp32:esp32:esp32p4:ChipVariant=postv3,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=enabled,USBMode=hwcdc,CDCOnBoot=cdc,FlashMode=qio" \
  --output-dir build \
  firmware/P4-CAN-Universal-v3.35.3
```

The sketch uses about **1.55 MB (49%)** of the 3 MB application partition.

## Flash

USB-C JTAG, 115200 baud.

```bash
# full image (bootloader + partition table + app), first install
esptool.py --chip esp32p4 -p COMx -b 460800 write_flash 0x0 P4-CAN-Universal-v3.35.3.FULLFLASH.REV3.X.merged.bin

# later: OTA via the web dashboard (Firmware Update) using the .OTA.REV3.X.bin
```

Prebuilt English and Chinese (zh-CN) OTA/full images are attached to
[Releases](https://github.com/luckyanymay/P4-CAN-Universal-DIY/releases/tag/v3.35.3-wcs.1).

## Important checks before first power-up

1. **5 V risk on the onboard CAN receiver**: U11 TJA1050 is powered from SYS_5V and its RXD goes through
   33 Ω to P4 GPIO34. Measure GPIO34's high level. If it exceeds 3.6 V, add a divider/level shifter or use an
   external 3.3 V transceiver instead of the onboard channel.
2. **C6 firmware**: the C6 must run an **ESP-Hosted slave** image. If it still runs a vendor demo/ESP-AT,
   `WiFi.mode(WIFI_AP)` fails (`HOSTED_WIFI_FAILED`). The C6 IO header exposes 3.3V/TX/RX/GND/RST/IO13/IO12/IO9
   for flashing/debugging.
3. **NVS**: on first boot the firmware enters `PROFILE SETUP MODE`. Connect to `P4-CAN-XXXX` (password
   `12345678`), open `http://192.168.4.1`, verify Settings → CAN GPIO = 33/34, 22/23, 26/27, then select the
   vehicle profile.
4. **Bench test**: use `LOGGER START PASSIVE` on the USB CDC console to listen only before enabling injection.

## Not included

The vendor schematic and board position PDFs are **not redistributed** in this repository (copyright of the
board vendor). Request them from 慧勤智远 if you need them. The pin map above was verified against
`ESP32-P4 CB V3.2_SCH.pdf` (2026-07-23).

## License and attribution

This project is a derivative work of **P4-CAN Universal v3.35.3**:
<https://github.com/06066060606060/T-Unleash_APP> — GPL-3.0-or-later.

- `LICENSE` — GNU GPL v3.0 full text.
- `NOTICE.md` — upstream, vendor and third-party attributions.
- `firmware/.../automatic_shift/LICENSE` and `firmware/.../third_party/tinycrypt/LICENSE-ESP-IDF` are retained.

Tesla is a trademark of Tesla, Inc. This project is not affiliated with or endorsed by Tesla or 慧勤智远.

## 中文简介

这是 **P4-CAN Universal v3.35.3** 针对 **慧勤智远 ESP32-P4 CB V3.2** 的板级适配版，遵循 GPL-3.0-or-later。

- 板载 CAN1：P4 **GPIO33/34**（U11 TJA1050，J1 端子）
- 外置 CAN2：**GPIO22/23**（P6-33/P6-35）
- 外置 CAN3：**GPIO26/27**（P6-37/P6-38）
- C6 SDIO：**54/53/49/50/51/52**，EN=**19**
- Flash 必须按 **16MB** 编译（`app3M_fat9M_16MB`）

上车前务必先量 U11 RXD（GPIO34）高电平，>3.6V 要处理；并确认 C6 已烧 ESP-Hosted slave。
仅供研究/封闭场地使用，风险自担。



