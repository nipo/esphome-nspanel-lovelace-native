# Getting Started

This guide will help you set up the NSPanel Lovelace Native component from scratch.

## Prerequisites

1. **ESPHome** version 2023.x or later installed
2. **Home Assistant** with API integration configured
3. **Sonoff NSPanel** hardware
4. Custom TFT firmware flashed to the NSPanel display

## Installation

### 1. Clone or Download the Component

Place the component in your ESPHome configuration directory:

```bash
git clone https://github.com/your-repo/esphome-nspanel-lovelace-native.git
```

Or download and extract to your ESPHome custom_components directory.

### 2. Component Directory Structure

```
your-esphome-config/
├── esphome-nspanel-lovelace-native/
│   └── components/
│       └── nspanel_lovelace/
│           ├── __init__.py
│           ├── *.h
│           └── *.cpp
└── your-nspanel.yaml
```

## Boilerplate Configuration

Create a base configuration file (e.g., `nspanel-base.yaml`) with the NSPanel hardware setup:

```yaml
# ESP32 Configuration
esp32:
  board: esp32dev
  framework:
    type: esp-idf

# WiFi Configuration
wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password
  fast_connect: true

# External Components
external_components:
  - source:
      type: local
      path: esphome-nspanel-lovelace-native/components
    components: [nspanel_lovelace]

# Logging
logger:

# OTA Updates
ota:
  - platform: esphome
    password: !secret ota_password

# UART for Nextion Display
uart:
  id: uart_nextion
  tx_pin: 16
  rx_pin: 17
  baud_rate: 115200

# Time Component (required for screensaver)
time:
  - platform: homeassistant
    id: homeassistant_time
    timezone: Europe/Paris  # Change to your timezone

# Home Assistant API
api:
  id: api_server
  encryption:
    key: !secret api_key
  reboot_timeout: 0s

# WiFi Signal Sensor
sensor:
  - platform: wifi_signal
    name: "NSPanel WiFi Signal"
    update_interval: 60s
    internal: true

  # NTC Temperature Sensor
  - platform: ntc
    id: temperature
    sensor: resistance_sensor
    calibration:
      b_constant: 3950
      reference_temperature: 25°C
      reference_resistance: 10kOhm
    name: "NSPanel Temperature"

  - platform: resistance
    id: resistance_sensor
    sensor: ntc_source
    configuration: DOWNSTREAM
    resistor: 11.2kOhm
    internal: true

  - platform: adc
    id: ntc_source
    pin: 38
    update_interval: 10s
    attenuation: 11db
    internal: true

# Physical Buttons
binary_sensor:
  - platform: gpio
    name: "NSPanel Left Button"
    pin:
      number: 14
      inverted: true
    filters:
      - delayed_on: 10ms
      - delayed_off: 10ms

  - platform: gpio
    name: "NSPanel Right Button"
    pin:
      number: 27
      inverted: true
    filters:
      - delayed_on: 10ms
      - delayed_off: 10ms

# Restart Button
button:
  - platform: restart
    id: restart_switch
    name: "NSPanel Restart"

# Relays
switch:
  - platform: gpio
    name: "NSPanel Relay 1"
    id: relay_1
    pin:
      number: 22

  - platform: gpio
    name: "NSPanel Relay 2"
    id: relay_2
    pin:
      number: 19

# Buzzer Output
output:
  - platform: ledc
    id: buzzer_out
    pin: 21

  # Screen Power Control
  - platform: gpio
    id: screen_power
    pin:
      number: 4
      inverted: true

# RTTTL Buzzer
rtttl:
  id: buzzer
  output: buzzer_out

# Screen Power Cycle Script
script:
  - id: screen_powercycle
    mode: parallel
    then:
      - lambda: |-
          id(screen_power).turn_off();
      - delay: 300ms
      - lambda: |-
          id(screen_power).turn_on();
```

## Basic NSPanel Configuration

Create your main configuration file (e.g., `my-nspanel.yaml`):

```yaml
esphome:
  name: my_nspanel
  comment: "My NSPanel Controller"
  on_boot:
    then:
      - script.execute: screen_powercycle

# Include the boilerplate
<<: !include nspanel-base.yaml

# NSPanel Lovelace Configuration
nspanel_lovelace:
  id: nspanel

  # Display timeout in seconds (0-120, default 10)
  sleep_timeout: 20

  # Default card to show on startup
  default_card: home

  # Panel model: eu, us-l, or us-p
  model: eu

  # Language and locale
  locale:
    language: en
    temperature_unit: celsius  # or fahrenheit

  # Define your cards
  cards:
    # Simple screensaver
    screensaver:
      type: screensaver2
      time_id: homeassistant_time
      wake_target: home  # Card to show when waking up
      double_tap_to_unlock: false

      # Optional time/date formats (strftime)
      time_format: '%H:%M'
      date_format: '%A, %d. %B %Y'

    # Home card
    home:
      type: cardEntities
      title: "Home"
      entities:
        - entity_id: light.living_room
          name: "Living Room"

        - entity_id: climate.bedroom
          name: "Bedroom"

        - entity_id: switch.kitchen
          name: "Kitchen"
```

## Compiling and Uploading

### First Upload (Serial)

For the initial upload, connect the NSPanel via USB serial adapter:

```bash
esphome run my-nspanel.yaml
```

### OTA Updates

After the initial upload, you can update wirelessly:

```bash
esphome run my-nspanel.yaml --device my_nspanel.local
```

## Verification

After uploading:

1. The screen should power on and show the screensaver
2. Touch the screen to wake and show the home card
3. Check ESPHome logs for any errors:
   ```bash
   esphome logs my-nspanel.yaml
   ```

## Next Steps

- [Configuration Reference](02-configuration-reference.md) - Learn all configuration options
- [Card Types](03-card-types.md) - Explore different card types
- [Lambda Expressions](04-lambda-expressions.md) - Add dynamic behavior
- [Examples](07-examples.md) - See real-world configurations

## Troubleshooting

### Screen Not Responding

1. Check UART pin configuration (TX: 16, RX: 17)
2. Verify baud rate is 115200
3. Try executing the screen_powercycle script

### Entities Not Updating

1. Verify Home Assistant API connection
2. Check entity IDs are correct and exist in Home Assistant
3. Review ESPHome logs for connection errors

### Compilation Errors

1. Ensure ESPHome version is 2023.x or later
2. Check external_components path is correct
3. Verify all required components are in the boilerplate

## Hardware Pinout Reference

| Component | Pin | Notes |
|-----------|-----|-------|
| UART TX | GPIO 16 | To Nextion display |
| UART RX | GPIO 17 | From Nextion display |
| Screen Power | GPIO 4 | Inverted (active low) |
| Left Button | GPIO 14 | Inverted |
| Right Button | GPIO 27 | Inverted |
| Relay 1 | GPIO 22 | |
| Relay 2 | GPIO 19 | |
| Buzzer | GPIO 21 | PWM/LEDC |
| NTC Sensor | GPIO 38 | ADC for temperature |
