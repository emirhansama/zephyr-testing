# Zephyr Testing Projects

A collection of embedded systems experiments and peripheral testing applications developed using Zephyr RTOS.

## Projects

| Project | Description |
|---|---|
| 000_zp_blinky | GPIO and multithreading |
| 001_zp_pwm | PWM control and SPI accelerometer communication |
| 002_zp_can | CAN bus and sensor communication |
| 003_zp_ethping | Ethernet connectivity and ICMP ping |

## Hardware Platforms

- STM32F407 Discovery
- STM32F746ZG Nucleo

## Development Environment

- Zephyr RTOS
- Zephyr SDK
- West
- CMake
- Visual Studio Code

## Design Principles

- Hardware-independent application code
- Devicetree-based hardware configuration
- Kconfig-based software configuration
- Standard Zephyr driver APIs
- Modular and portable software architecture