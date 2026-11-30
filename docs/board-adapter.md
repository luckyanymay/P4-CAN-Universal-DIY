# P4-CAN Universal v3.35.3 — 慧勤智远 ESP32-P4 CB V3.2 DIY

本目录是 **P4-CAN Universal v3.35.3** 针对 **慧勤智远 ESP32-P4 CB V3.2** 系统板的 DIY 适配版。

## 目录

- `firmware\P4-CAN-Universal-v3.35.3\` — 固件源码（Arduino sketch，文件夹名与 .ino 同名）
- `Final-Build\English` / `Final-Build\Chinese` — 已编译的 OTA / 整片烧录 bin
- `Final-Build\build-logs` — 编译日志
- `ESP32-P4 CB V3.2_SCH.pdf` — 原理图（6 页）
- `ESP32-P4+CB+V3.2_正面位号图.pdf` / `背面位号图.pdf`
- `接线图_P4-CAN_三路.png` — 三路 CAN 接线图
- `P6_排针引脚图.png` — P6 2×20 排针脚位与 GPIO 对应
- `X179-20pin-接线原理图.png` / `X179-26pin-接线原理图.png`

> 已用 arduino-cli 1.6.0 + esp32 core 3.3.12 编译完成（postv3 / 16MB），固件在 `Final-Build\English` 和 `Final-Build\Chinese`。
> 源码保留在 `firmware\P4-CAN-Universal-v3.35.3`，可按下面 FQBN 重新编译。

## 原理图确认的关键引脚

| 功能 | P4 GPIO | 板上位置 |
|---|---|---|
| CAN1 TX / RX（板载 U11 TJA1050） | 33 / 34 | J1 端子；P6-20 / P6-17 仅测试点 |
| CAN2 TX / RX（外置 #2） | 22 / 23 | P6-33 / P6-35（丝印 22 / 23） |
| CAN3 TX / RX（外置 #3） | 26 / 27 | P6-37 / P6-38（丝印 26 / 同列下排） |
| C6 SDIO CLK/CMD/D0-D3 | 54 / 53 / 49 / 50 / 51 / 52 | 板内已接 |
| C6 EN / RESET | 19 | 板内已接 |
| C6 WKUP | 12 | 板内已接，勿占用 |
| USB-C JTAG | 24 / 25 | 烧录 + 日志 |
| UART0（CH343P） | 37 / 38 | 备用串口 |

## 已做的代码修改

1. `pin_config.h`：CAN1=33/34，CAN2=22/23，CAN3=26/27；`HOSTED_*` 改为 54/53/49/50/51/52，EN=19。
2. `can_gpio_pure.h`：
   - 默认引脚改为 `{{33,22,26},{34,23,27}}`；
   - 保留脚新增 `12`（C6 WKUP）。
3. `Compile-P4-Variants.ps1`：`FlashSize=32M` → `FlashSize=16M`。
4. `README.md`：Flash 16MB、分区名修正。

## 编译产物（已编译，postv3 / 16MB）

| 版本 | OTA（网页升级） | 整片烧录 | app 大小 |
|---|---|---|---|
| English | `Final-Build\English\P4-CAN-Universal-v3.35.3.OTA.REV3.X.bin` | `Final-Build\English\P4-CAN-Universal-v3.35.3.FULLFLASH.REV3.X.merged.bin` | 1,554,048 B |
| 中文 | `Final-Build\Chinese\P4-CAN-Universal-v3.35.3.zh-CN.OTA.REV3.X.bin` | `Final-Build\Chinese\P4-CAN-Universal-v3.35.3.zh-CN.FULLFLASH.REV3.X.merged.bin` | 1,558,896 B |

- 两个都是 **postv3 + 16MB + app3M_fat9M_16MB**；Sketch 占用 49%（3MB app 余量充足）。
- SHA256 见各自目录的 `SHA256SUMS.txt`。
- **首次整片烧录**（USB-C JTAG）：

```powershell
esptool.py --chip esp32p4 -p COMx -b 460800 write_flash 0x0 "Final-Build\Chinese\P4-CAN-Universal-v3.35.3.zh-CN.FULLFLASH.REV3.X.merged.bin"
```

- **后续 OTA**：网页 Dashboard → Firmware Update，选对应 `.OTA.REV3.X.bin`。
- 中文版使用 `zh-CN` 仪表盘；CAN 逻辑、引脚与 English 版完全相同。

## 接线

| 通道 | 收发器 | 板端 TX/RX | 车上 X179 |
|---|---|---|---|
| CAN1 BODY | 板载 U11 TJA1050 | J1 H/L（GPIO33/34） | 20孔 9/10；26孔 18/19 |
| CAN2 CHASSIS | 外置 SN65HVD230 #2 | P6-33/P6-35（GPIO22/23） | 13/14 |
| CAN3 PARTY | 外置 SN65HVD230 #3 | P6-37/P6-38（GPIO26/27） | 20孔 2/3；26孔待查 |

- 外置模块：VCC → P6-3/4（3.3V），GND → P6-5/6；CTX → P4 TX，CRX → P4 RX；Rs → GND；拆模块 120Ω。
- 供电：X179 15（+12V）→ F1 2A → 12V→5V ≥2A → P6-1/2（SYS_5V）；GND 与 X179 20/26 共地。
- 板载 R3 120Ω 建议拆；整车两端已有终端。
- **12V 绝不接 CAN 端子**；CANH/CANL 双绞。

## 重新编译（可选）

```text
esp32:esp32:esp32p4:ChipVariant=postv3,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=enabled,USBMode=hwcdc,CDCOnBoot=cdc,FlashMode=qio
```

```powershell
cd "firmware\P4-CAN-Universal-v3.35.3"
arduino-cli compile --fqbn "esp32:esp32:esp32p4:ChipVariant=postv3,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB,PSRAM=enabled,USBMode=hwcdc,CDCOnBoot=cdc,FlashMode=qio" --output-dir .\build_16M .
```

- 烧录/日志用 **USB-C JTAG**（GPIO24/25），115200。
- 首次整片烧录用 `*.merged.bin` 写到 `0x0`；后续可 OTA。
- app 分区 3MB；若编译超出，改成 4MB app ×2 的自定义分区（见下方）。

```text
# 4MB app x2 + 7.9MB FAT (16MB)
nvs,      data, nvs,     0x9000,   0x5000
otadata,  data, ota,     0xE000,   0x2000
app0,     app,  ota_0,   0x10000,  0x400000
app1,     app,  ota_1,   0x410000, 0x400000
ffat,     data, fat,     0x810000, 0x7E0000
coredump, data, coredump,0xFF0000, 0x10000
```

## 上电前检查

1. **板载 TJA1050 的 VCC 是 SYS_5V**，RXD 经 33R 直连 P4 GPIO34；先量 GPIO34 高电平。>3.6V 时加分压/电平转换，或改用外置 3.3V 收发器。
2. C6 必须跑 **ESP-Hosted slave** 固件；否则 WiFi 会报 `HOSTED_WIFI_FAILED`。C6 IO 排针（3.3V/TX/RX/GND/RST/IO13/IO12/IO9）可烧录/调试。
3. 首次启动先进 AP（`P4-CAN-XXXX` / `12345678`），在网页 Settings → CAN GPIO 确认 33/34、22/23、26/27，再选车型。
4. 台架先 `LOGGER START PASSIVE` 只监听，确认三路 RX 正常再上车。

## 免责声明

CAN 注入会影响车辆行为，仅限封闭场地测试，风险自担。
