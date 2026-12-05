# QcomCamera

> [!CAUTION]
> **分发声明：请勿将本项目及其发布文件发布或转载至酷安，严禁使用任何中国的网盘进行分发。**

Qualcomm SM8550 Titan 780 CAMSS / CSIPHY / CCI MIPI CSI-2 AVStream dual-camera driver (`QcomCamera.inf`, v4.4.3) for Windows 11 ARM64 on Xiaomi Pad 6S Pro (`sheng`).

## Contents

- **AVStream Dual-Camera Driver** (`src/QcomCamera.c`, `src/camss_core.c`, `src/camss_hw_sm8550.h`, `src/camss_csiphy_sm8550_regs.h`, `src/camss_stream_sm8550.h`, `src/camss_sensor_tables.h`, `src/camss_raw10_debayer.h`):
  - Real hardware MIPI CSI-2 streaming verified with Windows Media Foundation: Rear 50 MP Samsung `S5KJN1` and Front 32 MP OmniVision `OV32D40`
  - Refcounted hardware power gating, clean MMIO unmap, and RAW10 software debayer pipeline
- **Host Unit Tests**: `tests/test_cam_host.c`

Part of [`SharkyWoA/SharkyWoA-sheng`](https://github.com/SharkyWoA/SharkyWoA-sheng).

## License

This project is free software: you can redistribute it and/or modify it under the terms of the **GNU Affero General Public License** as published by the Free Software Foundation, either **version 3** of the License, or (at your option) any later version (`AGPL-3.0-or-later`).

This program is distributed in the hope that it will be useful, but **WITHOUT ANY WARRANTY**; without even the implied warranty of **MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE**. See the [LICENSE](LICENSE) file for the full GNU Affero General Public License v3.0 text.
