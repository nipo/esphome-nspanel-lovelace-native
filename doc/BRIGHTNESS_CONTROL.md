# Display Brightness Control

This document describes how to control the NSPanel display brightness both statically (via YAML config) and dynamically (via Home Assistant services or ESPHome lambdas).

## Overview

The NSPanel supports two brightness levels:
- **Active Brightness**: Brightness when the screen is actively being used (touched/showing content)
- **Inactive Brightness**: Dimmed brightness after the sleep timeout expires

Both can be controlled statically via configuration or dynamically at runtime.

## Static Configuration

Configure default brightness levels in your YAML configuration. These values are applied once during initialization:

```yaml
nspanel_lovelace:
  id: nspanel
  display:
    active_brightness: 100      # 0-100%, default: 100
    inactive_brightness: 50     # 0-100%, default: 50
```

**Example with custom values:**

```yaml
nspanel_lovelace:
  id: nspanel
  sleep_timeout: 20
  default_card: screensaver

  display:
    active_brightness: 80       # Slightly dimmed for normal use
    inactive_brightness: 30     # Dimmer when inactive
```

### Brightness Value Constraints

- **Range**: 0-100 (percentage)
- **Inactive < Active**: The inactive brightness must be less than active brightness (enforced automatically)

## Dynamic Control via Lambda

You can dynamically adjust brightness using C++ lambdas in your ESPHome configuration.

### Available Methods

```cpp
void set_display_active_dim(uint8_t active);           // Set active brightness only
void set_display_inactive_dim(uint8_t inactive);       // Set inactive brightness only
void set_display_dim(uint8_t inactive, uint8_t active); // Set both at once
```

### Example: Sensor-Based Brightness

Adjust display brightness based on an ambient light sensor:

```yaml
sensor:
  - platform: adc
    pin: GPIO36
    name: "Ambient Light"
    id: ambient_light
    update_interval: 30s
    filters:
      - lambda: |-
          // Convert raw ADC to lux (adjust for your sensor)
          return x * 1000.0;
    on_value:
      then:
        - lambda: |-
            auto lux = id(ambient_light).state;
            uint8_t active = 100;
            uint8_t inactive = 50;

            // Adjust brightness based on ambient light
            if (lux < 10) {
              // Very dark: dim the display
              active = 30;
              inactive = 5;
            } else if (lux < 100) {
              // Low light: moderate brightness
              active = 60;
              inactive = 20;
            } else if (lux < 500) {
              // Normal room lighting
              active = 80;
              inactive = 30;
            } else {
              // Bright conditions: max brightness
              active = 100;
              inactive = 50;
            }

            id(nspanel)->set_display_dim(inactive, active);
```

### Example: Time-Based Brightness

Automatically dim the display at night:

```yaml
time:
  - platform: homeassistant
    id: homeassistant_time
    on_time:
      # Bright during day (6 AM - 10 PM)
      - hours: 6
        minutes: 0
        then:
          - lambda: |-
              id(nspanel)->set_display_dim(50, 100);

      # Dim at night (10 PM - 6 AM)
      - hours: 22
        minutes: 0
        then:
          - lambda: |-
              id(nspanel)->set_display_dim(5, 30);
```

### Example: Scene-Based Brightness

Adjust display based on Home Assistant scenes:

```yaml
binary_sensor:
  - platform: homeassistant
    name: "Movie Mode"
    entity_id: input_boolean.movie_mode
    on_state:
      then:
        - lambda: |-
            if (x) {
              // Movie mode: very dim
              id(nspanel)->set_display_dim(1, 10);
            } else {
              // Normal mode
              id(nspanel)->set_display_dim(50, 100);
            }
```

## Dynamic Control via Actions

The `nspanel_lovelace.set_display_brightness` action allows you to dynamically change brightness levels from ESPHome automations or Home Assistant.

### Using the Action in ESPHome

You can use the action in any ESPHome automation, trigger, or script:

```yaml
# Example: Button to adjust brightness
button:
  - platform: template
    name: "Bright Mode"
    on_press:
      - nspanel_lovelace.set_display_brightness:
          id: nspanel
          active: 100
          inactive: 50

  - platform: template
    name: "Dim Mode"
    on_press:
      - nspanel_lovelace.set_display_brightness:
          id: nspanel
          active: 30
          inactive: 5
```

### Parameters

Both parameters are optional - you can set either or both:

- `active`: Active brightness (0-100%) - brightness when screen is being used
- `inactive`: Inactive brightness (0-100%) - brightness after sleep timeout

**Example: Set only active brightness:**

```yaml
on_press:
  - nspanel_lovelace.set_display_brightness:
      id: nspanel
      active: 80
```

**Example: Set only inactive brightness:**

```yaml
on_press:
  - nspanel_lovelace.set_display_brightness:
      id: nspanel
      inactive: 10
```

### Calling from Home Assistant

Once deployed, the action is available as a service in Home Assistant:

```yaml
# In Home Assistant automation
automation:
  - alias: "Adjust NSPanel Brightness"
    trigger:
      - platform: numeric_state
        entity_id: sensor.living_room_illuminance
        above: 500
    action:
      - service: esphome.baie_new_set_display_brightness
        data:
          active: 100
          inactive: 50
```

**Note**: The service name follows the pattern `esphome.<device_name>_set_display_brightness`

## Technical Details

### HMI Protocol Command

When brightness is changed, ESPHome sends:

```
dimmode~<inactive>~<active>~6371
```

Where:
- `<inactive>`: 0-100 (dimmed brightness percentage)
- `<active>`: 0-100 (active brightness percentage)
- `6371`: Background color when active (fixed)

### Validation

The code enforces that inactive brightness must be less than active:

```cpp
if (inactive >= active) {
  // inactive must be less than active otherwise the Nextion display breaks
  inactive = active - 1;
}
```

## Use Cases

### 1. Ambient Light Adaptation
Monitor room brightness and automatically adjust display to match lighting conditions for optimal visibility and reduced eye strain.

### 2. Energy Saving
Significantly dim the display during nighttime or when away to save power while maintaining visibility when approached.

### 3. Movie/Theater Mode
Automatically dim to minimum brightness when watching movies or when specific scenes are active in Home Assistant.

### 4. Circadian Rhythm
Gradually adjust brightness throughout the day to match natural light patterns and support healthy sleep cycles.

### 5. Presence-Based
Dim when room is empty (detected via motion sensors), brighten when occupied.

### 6. Weather-Based
Increase brightness on sunny days when glare might be an issue, decrease on overcast days or at night.

## Example: Complete Adaptive Brightness System

```yaml
sensor:
  # Ambient light sensor
  - platform: homeassistant
    name: "Room Illuminance"
    entity_id: sensor.living_room_lux
    id: room_lux
    on_value:
      then:
        - lambda: |-
            auto lux = id(room_lux).state;
            auto time = id(homeassistant_time).now();
            uint8_t active = 100;
            uint8_t inactive = 50;

            // Night mode (10 PM - 6 AM)
            if (time.hour >= 22 || time.hour < 6) {
              active = 20;
              inactive = 2;
            }
            // Daytime - adjust by ambient light
            else {
              if (lux < 50) {
                active = 40;
                inactive = 10;
              } else if (lux < 200) {
                active = 70;
                inactive = 25;
              } else {
                active = 100;
                inactive = 40;
              }
            }

            id(nspanel)->set_display_dim(inactive, active);

binary_sensor:
  # Override for movie mode
  - platform: homeassistant
    name: "Movie Mode Active"
    entity_id: input_boolean.movie_mode
    on_state:
      then:
        - if:
            condition:
              lambda: 'return x;'
            then:
              - lambda: |-
                  id(nspanel)->set_display_dim(1, 5);
            else:
              - lambda: |-
                  // Re-trigger ambient light adjustment
                  id(room_lux).publish_state(id(room_lux).state);
```

## Troubleshooting

### Display Too Bright/Dim
- Check that values are in 0-100 range
- Verify inactive < active constraint
- Check logs for `dimmode` command being sent

### Unexpected Behavior
- Enable debug logging to see dimmode commands:
  ```yaml
  logger:
    level: DEBUG
  ```
- Look for `[D][nspanel_lovelace:XXXX]: TFT CMD OUT: dimmode~...`

## See Also

- [Configuration Reference](02-configuration-reference.md) - Main configuration options
- [Lambda Expressions](04-lambda-expressions.md) - Advanced lambda usage
- [HMI Interface](HMI_INTERFACE.md) - Low-level HMI protocol details
