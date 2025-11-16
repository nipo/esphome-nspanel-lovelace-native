# NSPanel Lovelace Native - Complete Documentation

A native ESPHome component for controlling Sonoff NSPanel with Home Assistant integration.

## Table of Contents

1. [Getting Started](01-getting-started.md) - Initial setup and basic configuration
2. [Configuration Reference](02-configuration-reference.md) - Complete YAML schema reference
3. [Card Types](03-card-types.md) - All available card types with examples
4. [Lambda Expressions](04-lambda-expressions.md) - Dynamic values and multi-entity dependencies
5. [Colors and Icons](05-colors-and-icons.md) - Color constants, conversions, and icon reference
6. [Helper Functions](06-helper-functions.md) - Utility functions available in lambdas
7. [Examples](07-examples.md) - Real-world configuration examples
8. [Brightness Control](BRIGHTNESS_CONTROL.md) - Static and dynamic display brightness control
9. [HMI Interface](HMI_INTERFACE.md) - Low-level HMI protocol documentation

## Quick Links

- [Basic Boilerplate Configuration](01-getting-started.md#boilerplate-configuration)
- [Display Brightness Configuration](02-configuration-reference.md#display-settings)
- [Brightness Control Action](02-configuration-reference.md#set-display-brightness)
- [Screensaver Configuration](03-card-types.md#screensaver2)
- [Multi-Entity Dependencies](04-lambda-expressions.md#multi-entity-dependencies)
- [Color Reference](05-colors-and-icons.md#color-constants)
- [Icon Reference](05-colors-and-icons.md#icon-reference)

## Features

- **Native ESPHome Integration** - No AppDaemon or additional services required
- **Multiple Card Types** - Entities, Grid, Media, Thermostat, QR, Alarm cards
- **Advanced Screensavers** - Two screensaver types with customizable layouts
- **Display Brightness Control** - Static YAML configuration and dynamic runtime adjustment
- **Lambda Support** - Dynamic values using C++ lambda expressions
- **Multi-Entity Dependencies** - React to changes from multiple entities
- **Rich Icon Library** - 118+ built-in Material Design icons
- **Color Helpers** - RGB565 format with named constants and conversion utilities
- **Touch Navigation** - Swipe between pages, touch to wake, double-tap unlock
- **Automation Actions** - Notify on screensaver, set brightness, and more

## Supported NSPanel Models

- **EU Model** (`eu`) - European version
- **US Landscape** (`us-l`) - US landscape orientation
- **US Portrait** (`us-p`) - US portrait orientation

## Requirements

- ESPHome 2023.x or later
- Home Assistant with API integration
- Sonoff NSPanel with custom TFT firmware

## Quick Start

See [Getting Started Guide](01-getting-started.md) for complete setup instructions.

## Support

For issues, feature requests, or contributions, please visit the project repository.
