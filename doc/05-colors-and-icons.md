# Colors and Icons

Complete reference for colors and icons used in NSPanel configuration.

## Colors

Colors in the NSPanel component use the RGB565 format (16-bit color) for optimal display performance.

### Color Formats

You can specify colors in multiple ways:

```yaml
# Named color constants
color: red
color: blue
color: green

# Hex RGB (#RRGGBB or #RGB)
color: "#FF0000"    # Red
color: "#00FF00"    # Green
color: "#0000FF"    # Blue
color: "#F00"       # Red (short form)
color: "#0F0"       # Green (short form)

# RGB565 integer value
color: 63488        # Red as RGB565

# Lambda expression
color: !lambda |-
  return color::red;
```

### Color Constants

The `color::` namespace provides named color constants for use in lambdas:

#### Basic Colors

```cpp
color::black       // RGB(0, 0, 0)
color::white       // RGB(255, 255, 255)
color::red         // RGB(255, 0, 0)
color::green       // RGB(0, 255, 0)
color::blue        // RGB(0, 0, 255)
```

#### Grayscale

```cpp
color::gray        // RGB(128, 128, 128)
color::light_gray  // RGB(192, 192, 192)
color::dark_gray   // RGB(64, 64, 64)
```

#### Primary Colors

```cpp
color::yellow      // RGB(255, 255, 0)
color::cyan        // RGB(0, 255, 255)
color::magenta     // RGB(255, 0, 255)
```

#### Extended Colors

```cpp
color::orange      // RGB(255, 165, 0)
color::purple      // RGB(128, 0, 128)
color::pink        // RGB(255, 192, 203)
color::brown       // RGB(165, 42, 42)
color::lime        // RGB(128, 255, 0)
color::navy        // RGB(0, 0, 128)
```

### Color Conversion

#### RGB to RGB565

Convert RGB888 (8-bit per channel) to RGB565:

```cpp
// In lambdas
color::rgb(uint8_t r, uint8_t g, uint8_t b)

// Example
return color::rgb(255, 128, 0);  // Orange
```

#### HSV to RGB

Convert HSV color space to RGB:

```cpp
std::vector<uint8_t> hsv2rgb(double h, double s, double v)
// h, s, v should all be between 0 and 1
```

**Example:**
```yaml
color: !lambda |-
  // Hue = 0.5 (cyan), Saturation = 1.0, Value = 1.0
  auto rgb = hsv2rgb(0.5, 1.0, 1.0);
  return color::rgb(rgb[0], rgb[1], rgb[2]);
```

#### XY to RGB

Convert CIE XY color to RGB (for color lights):

```cpp
std::vector<uint8_t> xy_to_rgb(double x, double y, float wh = 160)
// x, y between 0 and 1
// wh: width/height parameter (default 160)
```

### Color Examples

#### Temperature-Based Color

```yaml
color: !lambda |-
  auto temp = value_or_default(x, 20.0);
  if (temp > 30.0) return color::red;      // Hot
  if (temp > 25.0) return color::orange;   // Warm
  if (temp > 20.0) return color::yellow;   // Comfortable
  if (temp > 15.0) return color::cyan;     // Cool
  return color::blue;                      // Cold
```

#### On/Off State

```yaml
color: !lambda |-
  if (x == "on") return color::green;
  if (x == "off") return color::red;
  return color::gray;
```

#### Brightness-Based

```yaml
color: !lambda |-
  if (x == "off") return color::dark_gray;

  auto brightness = attr(ha_attr_type::brightness, "");
  if (!brightness.empty()) {
    int level = value_or_default(brightness, 0);
    if (level > 200) return color::yellow;
    if (level > 100) return color::orange;
    return color::brown;
  }

  return color::white;
```

#### Custom RGB

```yaml
color: !lambda |-
  // Create custom color
  return color::rgb(64, 224, 208);  // Turquoise
```

### RGB565 Format

RGB565 uses 16 bits to represent colors:
- **5 bits** for Red (0-31)
- **6 bits** for Green (0-63)
- **5 bits** for Blue (0-31)

This provides 65,536 possible colors.

**Conversion Formula:**
```
RGB565 = ((R >> 3) << 11) | ((G >> 2) << 5) | (B >> 3)
```

---

## Icons

Icons use Material Design icon font characters. The component includes 100+ built-in icons.

### Icon Specification

Icons can be specified in multiple ways:

```yaml
# Named icon (recommended)
icon: lightbulb
icon: thermometer
icon: door-open

# Hex code
icon: "hex:E335"

# Lambda expression
icon: !lambda |-
  if (x == "on") return icon::lightbulb;
  return icon::lightbulb_outline;
```

### Icon Constants

The `icon::` namespace provides icon constants for use in lambdas.

#### UI and Navigation

```cpp
icon::home
icon::home_outline
icon::alert_circle
icon::alert_circle_outline
icon::check_circle
icon::help_circle_outline
icon::arrow_left_bold
icon::arrow_right_bold
icon::arrow_up
icon::arrow_down
icon::arrow_up_bold
icon::arrow_bottom_left
icon::arrow_top_right
icon::open_in_app
```

#### Lights and Power

```cpp
icon::lightbulb
icon::brightness_5
icon::brightness_7
icon::light_switch
icon::power
icon::power_plug
icon::power_plug_off
icon::flash
```

#### Climate and Weather

```cpp
icon::thermometer
icon::temperature_celsius
icon::temperature_fahrenheit
icon::fire
icon::snowflake
icon::fan
icon::air_humidifier
icon::water_percent

// Weather icons
icon::weather_sunny
icon::weather_cloudy
icon::weather_partly_cloudy
icon::weather_rainy
icon::weather_pouring
icon::weather_snowy
icon::weather_partly_snowy_rainy
icon::weather_windy
icon::weather_windy_variant
icon::weather_fog
icon::weather_hail
icon::weather_lightning
icon::weather_lightning_rainy
icon::weather_night
icon::weather_sunset_up
icon::weather_sunset_down
```

#### Covers and Access

```cpp
icon::door_open
icon::door_closed
icon::window_open
icon::window_closed
icon::window_shutter
icon::window_shutter_open
icon::blinds
icon::blinds_open
icon::curtains
icon::curtains_closed
icon::garage
icon::garage_open
icon::gate
icon::gate_open
```

#### Security

```cpp
icon::lock
icon::lock_open
icon::shield
icon::shield_home
icon::shield_lock
icon::shield_off
icon::shield_moon
icon::shield_airplane
icon::motion_sensor
icon::motion_sensor_off
icon::smoke_detector
icon::smoke_detector_alert
icon::smoke_detector_variant
icon::smoke_detector_variant_alert
```

#### Media and Entertainment

```cpp
icon::play
icon::pause
icon::stop
icon::music
icon::music_note
icon::music_note_off
icon::movie
icon::video
icon::playlist_music
icon::playlist_play
icon::playlist_star
icon::shuffle
icon::shuffle_disable
icon::speaker_off
```

#### Status and Indicators

```cpp
icon::battery
icon::battery_outline
icon::battery_charging
icon::signal
icon::bell_ring
icon::checkbox_marked_circle
icon::checkbox_blank_circle
icon::radiobox_blank
icon::circle_slice_8
icon::progress_alert
```

#### Controls and Devices

```cpp
icon::robot_vacuum
icon::robot
icon::vibrate
icon::gauge
icon::gesture_tap_button
icon::timer
icon::timer_outline
icon::calendar
icon::calendar_clock
icon::calendar_sync
```

#### Utilities

```cpp
icon::water
icon::water_off
icon::gas_cylinder
icon::smog
icon::link_box_outline
icon::package
icon::package_up
icon::script_text
icon::format_color_text
icon::cursor_text
icon::palette
icon::crop_portrait
icon::square
icon::square_outline
icon::ray_vertex
icon::cash
icon::chart_bell_curve
icon::check_network_outline
icon::close_network_outline
icon::account
icon::none
```

### Icon Examples

#### State-Based Icons

```yaml
icon: !lambda |-
  if (x == "on") return icon::lightbulb;
  return icon::brightness_5;  // Dimmed icon when off
```

#### Door Status

```yaml
icon: !lambda |-
  if (x == "open") return icon::door_open;
  return icon::door_closed;
```

#### Weather Icons

```yaml
icon: !lambda |-
  if (x == "sunny") return icon::weather_sunny;
  if (x == "cloudy") return icon::weather_cloudy;
  if (x == "rainy") return icon::weather_rainy;
  if (x == "snowy") return icon::weather_snowy;
  return icon::weather_partly_cloudy;
```

#### Lock Status with Color

```yaml
entities:
  - entity_id: lock.front_door
    icon: !lambda |-
      if (x == "locked") return icon::lock;
      return icon::lock_open;
    color: !lambda |-
      if (x == "locked") return color::green;
      return color::red;
```

#### Climate Mode

```yaml
icon: !lambda |-
  auto mode = attr(ha_attr_type::hvac_mode, "");
  if (mode == "heat") return icon::fire;
  if (mode == "cool") return icon::snowflake;
  if (mode == "fan_only") return icon::fan;
  return icon::thermometer;
```

#### Motion with Timeout

```yaml
entities:
  - entity_id: binary_sensor.motion
    icon: !lambda |-
      if (x == "on") return icon::motion_sensor;
      return icon::motion_sensor_off;
    color: !lambda |-
      if (x == "on") return color::orange;
      return color::gray;
```

### Finding Icon Names

Icons are based on Material Design Icons. To find icon names:

1. Visit [Material Design Icons](https://materialdesignicons.com/)
2. Search for the icon you want
3. Use the icon name with underscores instead of hyphens
   - Example: "weather-sunny" → `weather_sunny`
   - Example: "shield-home" → `shield_home`

### Custom Icons (Hex Codes)

If a named icon isn't available, use hex codes:

```yaml
icon: "hex:E335"  # Material Design icon hex code
```

To find hex codes:
1. Visit Material Design Icons website
2. Click on an icon
3. Copy the Unicode/hex value

---

## Combined Examples

### Complete Light Entity

```yaml
entities:
  - entity_id: light.living_room
    name: "Living Room"

    value: !lambda |-
      if (x == "off") return std::string("Off");

      auto brightness = attr(ha_attr_type::brightness, "");
      if (!brightness.empty()) {
        int pct = (value_or_default(brightness, 0) * 100) / 255;
        return std::to_string(pct) + "%";
      }

      return std::string("On");

    icon: !lambda |-
      if (x == "on") return icon::lightbulb;
      return icon::brightness_5;

    color: !lambda |-
      if (x == "off") return color::dark_gray;

      auto brightness = attr(ha_attr_type::brightness, "");
      if (!brightness.empty()) {
        int level = value_or_default(brightness, 0);
        if (level > 200) return color::yellow;
        if (level > 100) return color::orange;
        return color::brown;
      }

      return color::white;
```

### Temperature Sensor with Color Gradient

```yaml
entities:
  - entity_id: sensor.temperature
    name: "Temperature"

    value: !lambda |-
      return x + "°C";

    icon: icon::thermometer

    color: !lambda |-
      auto temp = value_or_default(x, 20.0);

      // Create color gradient based on temperature
      if (temp >= 30.0) return color::red;
      if (temp >= 25.0) return color::orange;
      if (temp >= 20.0) return color::yellow;
      if (temp >= 15.0) return color::green;
      if (temp >= 10.0) return color::cyan;
      return color::blue;
```

### Security Status

```yaml
entities:
  - entity_id: binary_sensor.front_door
    depends_on:
      - binary_sensor.back_door
      - binary_sensor.window

    name: !lambda |-
      auto back = other_entity("binary_sensor.back_door");
      auto window = other_entity("binary_sensor.window");

      int open = 0;
      if (x == "on") open++;
      if (back != nullptr && back->get_state() == "on") open++;
      if (window != nullptr && window->get_state() == "on") open++;

      if (open == 0) return std::string("All Secure");
      return std::string("Security");

    value: !lambda |-
      auto back = other_entity("binary_sensor.back_door");
      auto window = other_entity("binary_sensor.window");

      int open = 0;
      if (x == "on") open++;
      if (back != nullptr && back->get_state() == "on") open++;
      if (window != nullptr && window->get_state() == "on") open++;

      if (open == 0) return std::string("Closed");
      return std::to_string(open) + " open";

    icon: !lambda |-
      auto back = other_entity("binary_sensor.back_door");
      auto window = other_entity("binary_sensor.window");

      int open = 0;
      if (x == "on") open++;
      if (back != nullptr && back->get_state() == "on") open++;
      if (window != nullptr && window->get_state() == "on") open++;

      if (open == 0) return icon::shield_home;
      return icon::shield_off;

    color: !lambda |-
      auto back = other_entity("binary_sensor.back_door");
      auto window = other_entity("binary_sensor.window");

      if (x == "on" ||
          (back != nullptr && back->get_state() == "on") ||
          (window != nullptr && window->get_state() == "on")) {
        return color::red;
      }

      return color::green;
```

---

## Color Palettes

### Status Colors

```yaml
# Good/Active
color: "#4CAF50"  # Green

# Warning/Attention
color: "#FF9800"  # Orange

# Error/Alert
color: "#F44336"  # Red

# Info/Neutral
color: "#2196F3"  # Blue

# Disabled/Inactive
color: "#9E9E9E"  # Gray
```

### Temperature Palette

```yaml
# Very Cold (< 10°C)
color: "#2196F3"  # Blue

# Cold (10-15°C)
color: "#00BCD4"  # Cyan

# Comfortable (15-25°C)
color: "#4CAF50"  # Green

# Warm (25-30°C)
color: "#FF9800"  # Orange

# Hot (> 30°C)
color: "#F44336"  # Red
```

### Light States

```yaml
# Off
color: "#424242"  # Dark Gray

# Dim
color: "#FF9800"  # Orange

# Normal
color: "#FFC107"  # Amber

# Bright
color: "#FFEB3B"  # Yellow
```

---

## Next Steps

- [Helper Functions](06-helper-functions.md) - Utility functions for color/value manipulation
- [Examples](07-examples.md) - Complete real-world configurations
- [Lambda Expressions](04-lambda-expressions.md) - Using colors and icons in lambdas
