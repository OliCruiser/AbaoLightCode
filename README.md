# Abao Spectrum & Lighting Firmware

基于 STM32F103 的音频频谱与灯效控制工程。

代码包含 ADC/DMA 采样、256 点 FFT、MAX7219 点阵显示、OLED 和 WS2812 灯效相关模块。

## 工程入口

| 路径 | 内容 |
| --- | --- |
| `STM32F103C8-SpectrumLight.ioc` | STM32CubeMX 外设配置 |
| `MDK-ARM/STM32F103C8-SpectrumLight.uvprojx` | Keil MDK 工程 |
| `Src/main.c` | 初始化、采样与显示控制主程序 |
| `Src/`、`Inc/` | 外设与显示驱动源码、头文件 |
| `Drivers/` | STM32 驱动依赖 |

## 开发

使用 Keil MDK 打开现有工程，或通过 STM32CubeMX 检查 `.ioc` 配置。具体引脚、时钟和外设连接以工程配置为准，移植到其他控制板时需要重新核对。

第三方驱动与库保留各文件中的原有版权和许可说明。
