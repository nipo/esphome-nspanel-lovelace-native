# Lambda Expressions

Lambda expressions enable dynamic values and conditional logic in your NSPanel configuration using C++ code.

## Overview

Lambdas are C++ code snippets executed at runtime to generate dynamic values for:
- Entity names
- Display values
- Icon selection
- Colors

Use the `!lambda` YAML tag followed by C++ code:

```yaml
value: !lambda |-
  if (x == "on") return std::string("Active");
  return std::string("Inactive");
```

## Lambda Syntax

### Basic Structure

```yaml
# Single line (rare)
value: !lambda 'return std::string("Hello");'

# Multi-line (recommended)
value: !lambda |-
  // C++ code here
  if (condition) {
    return std::string("Value A");
  }
  return std::string("Value B");
```

### Return Types

Lambda return types must match the field:

| Field | Return Type | Example |
|-------|-------------|---------|
| `name` | `std::string` | `return std::string("Name");` |
| `value` | `std::string` | `return std::string("42");` |
| `icon` | `const char*` or icon constant | `return icon::lightbulb;` |
| `color` | `uint16_t` (RGB565) | `return color::red;` |

## Available Variables

### Entity State

```cpp
auto x              // Current entity state (std::string)
auto state          // Alias for x
```

**Example:**
```yaml
value: !lambda |-
  if (x == "on") return std::string("Running");
  if (x == "off") return std::string("Stopped");
  return x;  // Return actual state for unknown values
```

### Entity Object

```cpp
auto entity         // Entity object with methods
```

**Entity Methods:**

```cpp
entity->get_state()                      // Get current state (std::string)
entity->get_entity_id()                  // Get entity ID (std::string)
entity->get_attribute(attr_type, default) // Get attribute value
```

### Attribute Helper Function

```cpp
auto attr = [&](ha_attr_type type, const std::string& default_val = "")
  -> const std::string&
```

**Example:**
```yaml
value: !lambda |-
  auto temp = attr(ha_attr_type::temperature, "");
  if (!temp.empty()) return temp + "°C";
  return std::string("--");
```

### Other Entity Access

```cpp
auto other_entity = [](const std::string& entity_id) -> Entity*
```

Access any entity by its entity_id:

**Example:**
```yaml
value: !lambda |-
  auto outdoor = other_entity("sensor.outdoor_temp");
  if (outdoor != nullptr) {
    return outdoor->get_state() + "°C";
  }
  return std::string("N/A");
```

## Common Patterns

### Conditional Display

```yaml
value: !lambda |-
  if (x == "on") return std::string("Active");
  if (x == "off") return std::string("Inactive");
  return std::string("Unknown");
```

### Temperature Display

```yaml
value: !lambda |-
  auto temp = attr(ha_attr_type::current_temperature, "");
  if (!temp.empty()) {
    return temp + "°C";
  }
  return std::string("--");
```

### Brightness Percentage

```yaml
value: !lambda |-
  if (x == "off") return std::string("Off");

  auto brightness = attr(ha_attr_type::brightness, "");
  if (!brightness.empty()) {
    int value = value_or_default(brightness, 0);
    int percent = (value * 100) / 255;
    return std::to_string(percent) + "%";
  }

  return std::string("On");
```

### Dynamic Icon Selection

```yaml
icon: !lambda |-
  if (x == "on") return icon::lightbulb;
  return icon::lightbulb_outline;
```

### Color Based on State

```yaml
color: !lambda |-
  if (x == "on") return color::green;
  if (x == "off") return color::red;
  return color::gray;
```

### Numeric Thresholds

```yaml
color: !lambda |-
  auto value = value_or_default(x, 0.0);
  if (value > 25.0) return color::red;
  if (value > 20.0) return color::orange;
  if (value > 15.0) return color::yellow;
  return color::blue;
```

## Multi-Entity Dependencies

Use the `depends_on` field to make lambdas react to changes from multiple entities.

### Basic Usage

```yaml
entities:
  - entity_id: light.living_room
    name: "Status"
    depends_on:
      - binary_sensor.motion
      - sensor.brightness
    value: !lambda |-
      auto motion = other_entity("binary_sensor.motion");
      auto brightness = other_entity("sensor.brightness");

      if (motion != nullptr && motion->get_state() == "on") {
        return std::string("Motion!");
      }

      if (brightness != nullptr) {
        return brightness->get_state() + " lux";
      }

      return std::string("Idle");
```

### How It Works

1. **Entity Subscription** - Component subscribes to all entities in `depends_on`
2. **Change Detection** - When any dependency changes state or attributes
3. **Lambda Re-execution** - Your lambda runs again with updated values
4. **Display Update** - Screen shows new value

### Use Cases

**Climate Control with Outdoor Temp:**
```yaml
entities:
  - entity_id: climate.living_room
    name: "Climate"
    depends_on:
      - sensor.outdoor_temperature
    value: !lambda |-
      auto current = attr(ha_attr_type::current_temperature, "");
      auto outdoor = other_entity("sensor.outdoor_temperature");

      if (!current.empty() && outdoor != nullptr) {
        return current + "° (out: " + outdoor->get_state() + "°)";
      }
      return current.empty() ? std::string("--") : current + "°";
```

**Smart Light with Motion:**
```yaml
entities:
  - entity_id: light.hallway
    name: "Hallway"
    depends_on:
      - binary_sensor.hallway_motion
    icon: !lambda |-
      auto motion = other_entity("binary_sensor.hallway_motion");

      if (motion != nullptr && motion->get_state() == "on") {
        return icon::run;  // Show motion icon
      }

      if (x == "on") return icon::lightbulb;
      return icon::lightbulb_outline;
```

**Aggregate Status:**
```yaml
entities:
  - entity_id: sensor.home_status
    name: "Home"
    depends_on:
      - binary_sensor.front_door
      - binary_sensor.back_door
      - binary_sensor.garage_door
    value: !lambda |-
      auto front = other_entity("binary_sensor.front_door");
      auto back = other_entity("binary_sensor.back_door");
      auto garage = other_entity("binary_sensor.garage_door");

      int open_count = 0;
      if (front != nullptr && front->get_state() == "on") open_count++;
      if (back != nullptr && back->get_state() == "on") open_count++;
      if (garage != nullptr && garage->get_state() == "on") open_count++;

      if (open_count == 0) return std::string("Secure");
      return std::to_string(open_count) + " door(s) open";
    color: !lambda |-
      auto front = other_entity("binary_sensor.front_door");
      auto back = other_entity("binary_sensor.back_door");
      auto garage = other_entity("binary_sensor.garage_door");

      if ((front != nullptr && front->get_state() == "on") ||
          (back != nullptr && back->get_state() == "on") ||
          (garage != nullptr && garage->get_state() == "on")) {
        return color::red;
      }
      return color::green;
```

## Attribute Types

Use these constants with `attr()` or `entity->get_attribute()`:

### General
```cpp
ha_attr_type::state
ha_attr_type::entity_id
ha_attr_type::friendly_name
ha_attr_type::device_class
ha_attr_type::supported_features
ha_attr_type::unit_of_measurement
```

### Light
```cpp
ha_attr_type::brightness
ha_attr_type::color_mode
ha_attr_type::color_temp
ha_attr_type::rgb_color
ha_attr_type::min_mireds
ha_attr_type::max_mireds
ha_attr_type::effect
ha_attr_type::effect_list
ha_attr_type::supported_color_modes
```

### Climate
```cpp
ha_attr_type::current_temperature
ha_attr_type::temperature
ha_attr_type::target_temp_high
ha_attr_type::target_temp_low
ha_attr_type::temperature_unit
ha_attr_type::hvac_mode
ha_attr_type::hvac_modes
ha_attr_type::hvac_action
ha_attr_type::preset_mode
ha_attr_type::preset_modes
ha_attr_type::fan_mode
ha_attr_type::fan_modes
ha_attr_type::swing_mode
ha_attr_type::swing_modes
```

### Cover
```cpp
ha_attr_type::current_position
ha_attr_type::position
ha_attr_type::current_tilt_position
ha_attr_type::tilt_position
```

### Media Player
```cpp
ha_attr_type::media_title
ha_attr_type::media_artist
ha_attr_type::volume_level
ha_attr_type::shuffle
ha_attr_type::media_content_type
ha_attr_type::source
ha_attr_type::source_list
```

### Fan
```cpp
ha_attr_type::percentage
ha_attr_type::percentage_step
```

### Select/Input Select
```cpp
ha_attr_type::options
ha_attr_type::option
```

### Number/Input Number
```cpp
ha_attr_type::min
ha_attr_type::max
ha_attr_type::value
```

### Weather
```cpp
ha_attr_type::temperature
ha_attr_type::forecast
ha_attr_type::wind_speed
ha_attr_type::precipitation
ha_attr_type::temp_min
ha_attr_type::temp_max
```

## Helper Functions

The component provides several helper functions for use in lambdas.

### String Conversion

```cpp
std::to_string(int value)
std::to_string(double value)
```

**Example:**
```yaml
value: !lambda |-
  auto num = value_or_default(x, 0);
  return std::to_string(num) + " items";
```

### Value Parsing

```cpp
value_or_default(const std::string &str, int default_value)
value_or_default(const std::string &str, double default_value)
```

**Example:**
```yaml
color: !lambda |-
  auto temp = value_or_default(x, 20.0);
  if (temp > 25.0) return color::red;
  return color::blue;
```

### String Manipulation

```cpp
replace_first(std::string &s, const std::string &search, const std::string &replace)
replace_all(std::string &s, const std::string &search, const std::string &replace)
```

**Example:**
```yaml
value: !lambda |-
  std::string result = x;
  replace_all(result, "_", " ");  // Replace underscores with spaces
  return result;
```

### Color Conversion

```cpp
color::rgb(uint8_t r, uint8_t g, uint8_t b)  // Returns RGB565
```

**Example:**
```yaml
color: !lambda |-
  return color::rgb(255, 128, 0);  // Orange
```

See [Helper Functions](06-helper-functions.md) for complete reference.

## Best Practices

### 1. Always Check for Empty Values

```cpp
auto temp = attr(ha_attr_type::temperature, "");
if (!temp.empty()) {
  return temp + "°C";
}
return std::string("--");
```

### 2. Null-Check Other Entities

```cpp
auto outdoor = other_entity("sensor.outdoor_temp");
if (outdoor != nullptr) {
  return outdoor->get_state();
}
return std::string("N/A");
```

### 3. Use Default Values

```cpp
auto value = value_or_default(x, 0.0);
```

### 4. Return Correct Types

```cpp
// String fields - MUST return std::string
return std::string("text");

// Icon fields - return icon constant or const char*
return icon::lightbulb;

// Color fields - return uint16_t (RGB565)
return color::red;
```

### 5. Keep Lambdas Simple

```yaml
# Good - simple and readable
value: !lambda |-
  if (x == "on") return std::string("On");
  return std::string("Off");

# Bad - too complex
value: !lambda |-
  // 50 lines of complex logic...
  // Consider moving logic to Home Assistant instead
```

### 6. Use depends_on for Multi-Entity Logic

```yaml
# Good - declares dependencies
- entity_id: light.main
  depends_on:
    - sensor.brightness
  value: !lambda |-
    auto brightness = other_entity("sensor.brightness");
    // ...

# Bad - missing depends_on (won't update when sensor changes)
- entity_id: light.main
  value: !lambda |-
    auto brightness = other_entity("sensor.brightness");
    // This WILL work, but won't update when brightness changes!
```

## Debugging

### Logging Values

Use ESP log functions:

```yaml
value: !lambda |-
  ESP_LOGD("lambda", "State: %s", x.c_str());
  return x;
```

### Check ESPHome Logs

```bash
esphome logs your-nspanel.yaml
```

Look for:
- Lambda compilation errors
- Runtime errors
- Debug output from ESP_LOG calls

## Examples

### Complete Entity with All Lambdas

```yaml
entities:
  - entity_id: climate.living_room
    depends_on:
      - sensor.outdoor_temperature
      - binary_sensor.window

    name: !lambda |-
      auto window = other_entity("binary_sensor.window");
      if (window != nullptr && window->get_state() == "on") {
        return std::string("Climate (Window Open!)");
      }
      return std::string("Climate");

    value: !lambda |-
      auto current = attr(ha_attr_type::current_temperature, "");
      auto outdoor = other_entity("sensor.outdoor_temperature");

      if (!current.empty() && outdoor != nullptr) {
        return current + "° (out: " + outdoor->get_state() + "°)";
      }
      return current.empty() ? std::string("--") : current + "°";

    icon: !lambda |-
      auto mode = attr(ha_attr_type::hvac_mode, "");
      if (mode == "heat") return icon::fire;
      if (mode == "cool") return icon::snowflake;
      return icon::thermometer;

    color: !lambda |-
      auto window = other_entity("binary_sensor.window");
      if (window != nullptr && window->get_state() == "on") {
        return color::orange;  // Warning: window open
      }

      auto mode = attr(ha_attr_type::hvac_mode, "");
      if (mode == "heat") return color::red;
      if (mode == "cool") return color::blue;
      return color::green;
```

## Next Steps

- [Helper Functions](06-helper-functions.md) - Complete helper function reference
- [Colors and Icons](05-colors-and-icons.md) - Color constants and icon reference
- [Examples](07-examples.md) - Real-world lambda examples
