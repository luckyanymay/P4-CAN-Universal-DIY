# BOM / 采购清单

> 参考购物车截图（2026-11-30，淘宝），价格仅为当时参考价，不含运费；与商家无关联。

![Taobao shopping list](https://raw.githubusercontent.com/luckyanymay/P4-CAN-Universal-DIY/main/docs/taobao-shopping-list.jpg)

| 项目 | 数量 | 参考价 | 说明 |
|---|---:|---:|---|
| 慧勤智远 ESP32-P4 CB V3.2 开发板（LVGL 基础套餐） | 1 | ¥99.80 | 16 MB Flash / 32 MB PSRAM / ESP32-C6 |
| SN65HVD230 CAN 收发器模块 | 3 | ¥4.20/个 | 3.3 V；板载 1 路 TJA1050 + 外置 2 路；买 3 个可全外置 |
| 杜邦线 2.54 mm 母对母 10 cm 10 色 | 2 排 | ¥1.37/排 | P6 排针 ↔ 收发器模块 |
| 杜邦线 2.54 mm 公对母 10 cm 10 色 | 1 排 | ¥1.54/排 | 调试/测试点 |
| **合计** | | **约 ¥116.68** | 不含运费 |

## 数量说明

- **CAN2 / CAN3 必须各 1 个外置收发器**，所以最少买 **2 个**。
- 第 3 个建议买：板载 U11 TJA1050 由 5 V 供电，RXD 直连 P4 GPIO34；如果实测高电平 >3.6 V，
  最稳妥的做法是 **CAN1 也用外置 3.3 V 收发器**，板载 J1 不接。买 3 个可覆盖这种情况，也多一个备件。
- 杜邦线是 **2.54 mm** 间距、10 cm；P6 排针和常见 SN65HVD230 模块都兼容。

## 购物车里没有、但上车还需要

- **12 V → 5 V DC-DC，≥ 2 A**（车上取电）
- **保险丝 1–2 A** + 保险丝座
- 双绞线/端子、热缩管、扎带
- 可选：USB-C 数据线（基础套餐通常含一条）

## 上车前

- 外置模块：`VCC → 3.3V`，`GND → GND`，`CTX → P4 TX`，`CRX → P4 RX`，`Rs → GND`，**拆 120 Ω**。
- 板载 **R3 120 Ω 建议拆**；整车两端已有终端。
- **12 V 绝不接 CAN 端子**；CANH/CANL 用双绞线。

## 机器可读清单

- [BOM.csv](https://github.com/luckyanymay/P4-CAN-Universal-DIY/blob/main/docs/BOM.csv)

