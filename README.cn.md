# 1.85inch Touch LCD Module

[English](./README.en.md) | 中文

## 简介

本仓库提供微雪 1.85inch Touch LCD Module 的 ESP-IDF 示例、出厂固件、原理图和结构尺寸文件，可用于快速验证显示与触摸功能，并作为 LVGL 应用开发参考。

## 硬件概览

| 项目 | 说明 |
| :--- | :--- |
| 屏幕 | 1.85 英寸 IPS LCD，360 × 360 分辨率 |
| LCD 驱动 | ST77916 |
| 触摸芯片 | CST816S |
| 显示接口 | QSPI |
| 触摸接口 | I2C |
| 触摸类型 | 电容触摸 |
| 连接器 | 15PIN GH、18PIN FFC |
| 示例主控 | ESP32-S3-DEV-KIT-N16R8-M、ESP32-S3-AUDIO-Board |
| 图形库 | LVGL 8.3 |

## 目录结构

```text
.
├── dimensions/             # PDF、DXF、STEP 结构尺寸文件
├── example/
│   └── ESP-IDF/            # ESP-IDF 示例
├── Firmware/               # 出厂测试固件
├── schematic/              # 原理图
├── README.cn.md
└── README.en.md
```

## ESP-IDF 示例

| 示例 | 连接方式 | 功能 |
| :--- | :--- | :--- |
| [`1.85-S3-test`](./example/ESP-IDF/1.85-S3-test/) | 15PIN GH 转杜邦线连接 ESP32-S3 开发板 | 初始化 QSPI 显示、I2C 触摸和 LVGL；显示两张 360 × 360 图片，支持左右滑动循环切换 |
| [`1.85-S3-audio-board-test`](./example/ESP-IDF/1.85-S3-audio-board-test/) | 18PIN FFC 排线连接 ESP32-S3-AUDIO-Board | 依次显示红、绿、蓝、黄纯色画面，随后运行 LVGL Widgets；保留 Music Demo 切换入口 |

## 快速开始

推荐环境：

- ESP-IDF v5.5.4
- 目标芯片：ESP32-S3
- 16 MB Flash、8 MB Octal PSRAM

进入需要运行的示例目录，然后执行：

```powershell
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

示例已通过 `sdkconfig.defaults` 固化 Flash、PSRAM 和自定义分区表配置。首次构建时 ESP-IDF Component Manager 会自动下载声明的组件。

## 出厂固件

```text
Firmware/1.85_Touch_LCD_S3-Audio_Board.bin
```

该固件用于 ESP32-S3-AUDIO-Board 连接方案的功能验证。烧录前请确认目标芯片、Flash 参数和烧录地址。

## 开发注意事项

- 15PIN GH 示例使用杜邦线连接 ESP32-S3 开发板；18PIN FFC 示例使用排线连接 ESP32-S3-AUDIO-Board。
- 图片资源由 LVGL Image Converter 转换为 RGB565 C 数组，尺寸必须与屏幕分辨率 360 × 360 匹配。
- 修改图片资源后，需要同步更新 `main/CMakeLists.txt` 中的源文件列表。
- LCD 使用 QSPI，触摸使用 I2C；排查问题时应分别检查两条总线。
- `LCD_RST`、`TP_RST` 和 `TP_INT` 在当前开发板示例中配置为 NC。

## 获取仓库

仓库中的固件、PDF、DXF 和 STEP 文件建议使用 Git LFS 管理：

```bash
git lfs install
git clone <repository-url>
git lfs pull
```

## 许可证

发布到 GitHub 前，请根据项目发布策略补充许可证文件。

