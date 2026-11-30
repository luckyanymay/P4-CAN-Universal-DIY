# NOTICE / ATTRIBUTIONS

## Upstream

P4-CAN Universal v3.35.3
Copyright (c) 06066060606060 and contributors
https://github.com/06066060606060/T-Unleash_APP
Licensed under the GNU General Public License v3.0 or later (see LICENSE).

This repository is a board-adaptation fork for the 慧勤智远 ESP32-P4 CB V3.2 system board.
Board-level changes: pin_config.h, can_gpio_pure.h, 16 MB build configuration, wiring documentation.

## Board vendor

慧勤智远 / WCS ESP32-P4 CB V3.2 is a product of its respective manufacturer.
The vendor schematic and board position PDFs are NOT included in this repository.
Board names and trademarks belong to their owners.

## Third-party components retained in firmware/

- TinyCrypt — see firmware/P4-CAN-Universal-v3.35.3/third_party/tinycrypt/LICENSE-ESP-IDF
- automatic_shift (from kl79613/P4Can-automatic-shifting) —
  see firmware/P4-CAN-Universal-v3.35.3/automatic_shift/LICENSE and UPSTREAM.json
- Arduino-ESP32 core (LGPL-2.1) is an external build dependency, not vendored here.

## Trademarks

Tesla is a trademark of Tesla, Inc. This project is not affiliated with, endorsed by, or sponsored by Tesla.
Use at your own risk; CAN injection may violate vehicle warranty, local law, or safety requirements.
