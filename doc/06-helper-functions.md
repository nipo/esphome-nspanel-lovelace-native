# Helper Functions

Complete reference for utility functions available in lambda expressions.

## Overview

The NSPanel component provides various helper functions to simplify common tasks in lambdas. These functions are automatically available in all lambda expressions.

---

## String Manipulation

### replace_first

Replace the first occurrence of a substring.

```cpp
void replace_first(std::string &s, const std::string &search, const std::string &replace)
```

**Parameters:**
- `s` - String to modify (modified in-place)
- `search` - Substring to find
- `replace` - Replacement string

**Example:**
```yaml
value: !lambda |-
  std::string result = x;
  replace_first(result, "sensor", "Sensor");
  return result;
```

### replace_all

Replace all occurrences of a substring or character.

```cpp
// Replace substring
void replace_all(std::string &s, const std::string &search, const std::string &replace)

// Replace character
void replace_all(std::string &s, const char old_char, const char new_char)
```

**Parameters:**
- `s` - String to modify (modified in-place)
- `search` / `old_char` - What to find
- `replace` / `new_char` - Replacement

**Example:**
```yaml
value: !lambda |-
  std::string result = x;
  replace_all(result, "_", " ");  // Replace underscores with spaces
  replace_all(result, "-", " ");  // Replace hyphens with spaces
  return result;
```

### split_str

Split string by delimiter into array.

```cpp
void split_str(char delimiter, const std::string &str,
               std::vector<std::string> &array, uint16_t max_items = UINT16_MAX)
```

**Parameters:**
- `delimiter` - Character to split on
- `str` - String to split
- `array` - Output vector (modified in-place)
- `max_items` - Maximum items to extract (optional)

**Example:**
```yaml
value: !lambda |-
  std::vector<std::string> parts;
  split_str(',', x, parts);

  if (parts.size() > 0) {
    return parts[0];  // Return first part
  }

  return x;
```

### to_string

Convert array to delimited string.

```cpp
// String array
std::string to_string(const std::vector<std::string> &array,
                      char delimiter = ',',
                      const char prepend_char = '\0',
                      const char append_char = '\0')

// Byte array
std::string to_string(const std::vector<uint8_t> &array,
                      char delimiter = ',',
                      const char prepend_char = '\0',
                      const char append_char = '\0')
```

**Parameters:**
- `array` - Vector to convert
- `delimiter` - Character between items (default: ',')
- `prepend_char` - Character before first item (optional)
- `append_char` - Character after last item (optional)

**Example:**
```yaml
value: !lambda |-
  std::vector<std::string> items = {"a", "b", "c"};
  return to_string(items, ',');  // Returns "a,b,c"
```

### contains_value

Check if array or string contains a value.

```cpp
// Check array
bool contains_value(const std::vector<std::string> &array, const char *value)

// Check string
bool contains_value(const std::string &str, const char *value)
```

**Example:**
```yaml
color: !lambda |-
  if (contains_value(x, "alarm")) {
    return color::red;
  }
  return color::green;
```

---

## Value Parsing and Conversion

### value_or_default

Parse string to number with fallback.

```cpp
int value_or_default(const std::string &str, int default_value)
unsigned long value_or_default(const std::string &str, unsigned long default_value)
double value_or_default(const std::string &str, double default_value)
```

**Parameters:**
- `str` - String to parse
- `default_value` - Value to return if parsing fails

**Returns:** Parsed value or default

**Example:**
```yaml
color: !lambda |-
  auto temp = value_or_default(x, 20.0);

  if (temp > 25.0) return color::red;
  if (temp < 15.0) return color::blue;
  return color::green;
```

### value_or_empty

Return string or empty if nullptr.

```cpp
const char* value_or_empty(const char* s)
```

**Parameters:**
- `s` - Pointer to check

**Returns:** String value or ""

**Example:**
```yaml
value: !lambda |-
  auto attr_value = entity->get_attribute(ha_attr_type::temperature, "");
  return std::string(value_or_empty(attr_value.c_str()));
```

---

## Color Functions

### color::rgb

Convert RGB888 to RGB565.

```cpp
uint16_t color::rgb(uint8_t r, uint8_t g, uint8_t b)
```

**Parameters:**
- `r` - Red (0-255)
- `g` - Green (0-255)
- `b` - Blue (0-255)

**Returns:** RGB565 value (uint16_t)

**Example:**
```yaml
color: !lambda |-
  // Custom orange color
  return color::rgb(255, 165, 0);
```

### rgb_dec565

Convert RGB to RGB565 (alternative syntax).

```cpp
uint16_t rgb_dec565(uint8_t red, uint8_t green, uint8_t blue)
```

Same as `color::rgb()` but not in the `color::` namespace.

### hsv2rgb

Convert HSV color to RGB888.

```cpp
std::vector<uint8_t> hsv2rgb(double h, double s, double v)
```

**Parameters:**
- `h` - Hue (0.0-1.0, represents 0-360°)
- `s` - Saturation (0.0-1.0)
- `v` - Value/Brightness (0.0-1.0)

**Returns:** Vector of [R, G, B] (0-255 each)

**Example:**
```yaml
color: !lambda |-
  // HSV: Hue=0.5 (180° = Cyan), Sat=1.0, Val=1.0
  auto rgb = hsv2rgb(0.5, 1.0, 1.0);
  return color::rgb(rgb[0], rgb[1], rgb[2]);
```

**Use Case - Color Wheel:**
```yaml
color: !lambda |-
  // Create rainbow based on time
  auto minutes = id(homeassistant_time).now().minute;
  double hue = minutes / 60.0;  // 0.0 to 1.0
  auto rgb = hsv2rgb(hue, 1.0, 1.0);
  return color::rgb(rgb[0], rgb[1], rgb[2]);
```

### xy_to_rgb

Convert CIE XY color space to RGB888.

```cpp
std::vector<uint8_t> xy_to_rgb(double x, double y, float wh = 160)
```

**Parameters:**
- `x` - X coordinate (0.0-1.0)
- `y` - Y coordinate (0.0-1.0)
- `wh` - Width/height parameter (default: 160)

**Returns:** Vector of [R, G, B] (0-255 each)

**Example:**
```yaml
color: !lambda |-
  // Get XY color from light entity
  auto xy = attr(ha_attr_type::xy_color, "");
  if (!xy.empty()) {
    // Parse x,y values and convert
    // (simplified - actual parsing needed)
    auto rgb = xy_to_rgb(0.3, 0.4);
    return color::rgb(rgb[0], rgb[1], rgb[2]);
  }
  return color::white;
```

### scale_value

Scale a value from one range to another.

```cpp
double scale_value(double val,
                   std::array<double, 2> scale_from,
                   std::array<double, 2> scale_to)
```

**Parameters:**
- `val` - Value to scale
- `scale_from` - Input range [min, max]
- `scale_to` - Output range [min, max]

**Returns:** Scaled value

**Example:**
```yaml
value: !lambda |-
  // Scale 0-100 to 0-255 (brightness percentage to byte)
  auto pct = value_or_default(x, 0.0);
  auto scaled = scale_value(pct, {0.0, 100.0}, {0.0, 255.0});
  return std::to_string((int)scaled);
```

---

## Map Lookup Functions

### try_get_value

Look up a value in a constant map.

```cpp
template<typename T, typename K>
bool try_get_value(const FrozenCharMap<T, K> &map, T &out, const std::string &key)
```

**Parameters:**
- `map` - The constant map to search
- `out` - Output variable (modified if key found)
- `key` - Key to look up

**Returns:** true if key was found, false otherwise

**Example:**
```yaml
icon: !lambda |-
  Icon icon{};
  if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
    return icon.value;
  }
  return icon_t::weather_sunny;  // fallback
```

### WEATHER_ICON_MAP

Built-in constant map for converting Home Assistant weather condition strings to icons with colors.

**Type:** `FrozenCharMap<Icon, 15>`

**Supported Weather Conditions:**

| Condition | Icon | Color (RGB565) | Description |
|-----------|------|----------------|-------------|
| `sunny` | `weather_sunny` | Yellow (65504) | Clear sky, day |
| `clear-night` | `weather_night` | Dark Blue (17535) | Clear sky, night |
| `cloudy` | `weather_cloudy` | Gray (31728) | Overcast |
| `partlycloudy` | `weather_partly_cloudy` | Light Blue (38066) | Partly cloudy |
| `rainy` | `weather_rainy` | Blue (12703) | Rain |
| `pouring` | `weather_pouring` | Dark Blue (9055) | Heavy rain |
| `snowy` | `weather_snowy` | Cyan (48959) | Snow |
| `snowy-rainy` | `weather_snowy_rainy` | Teal (23359) | Mixed snow/rain |
| `windy` | `weather_windy` | Light Gray (52650) | Windy |
| `windy-variant` | `weather_windy_variant` | Light Gray (52650) | Windy variant |
| `fog` | `weather_fog` | Gray (44717) | Foggy |
| `hail` | `weather_hail` | Light Blue (48991) | Hail |
| `lightning` | `weather_lightning` | Yellow (65120) | Thunderstorm |
| `lightning-rainy` | `weather_lightning_rainy` | Orange (64800) | Thunderstorm with rain |
| `exceptional` | `weather_exceptional` | Orange (64000) | Exceptional weather |

**Icon Structure:**

The `Icon` struct contains two fields:
- `value` - Icon character constant (from `icon_t` namespace)
- `color` - RGB565 color value (uint16_t)

**Example - Weather Entity:**
```yaml
entities:
  - entity_id: weather.home
    name: Weather
    # Map weather condition to appropriate icon
    icon: !lambda |-
      Icon icon{};
      if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
        return icon.value;
      }
      return icon_t::weather_sunny;  // fallback

    # Use the color from the map
    color: !lambda |-
      Icon icon{};
      if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
        return color::rgb565(icon.color);
      }
      return color::yellow;  // fallback
```

**Example - Screensaver2 Weather Forecast with Direct Updates:**

This example uses `homeassistant.action` to fetch weather forecast data and directly update screensaver items using `get_screensaver_item()`. This approach avoids creating intermediate sensor entities and prevents attribute subscription issues.

```yaml
# Define a script to fetch and update weather data
script:
  - id: weather_forecast_update
    mode: single
    then:
      - homeassistant.action:
          action: weather.get_forecasts
          data:
            entity_id: weather.forecast_home
            type: daily
          capture_response: true
          on_success:
            - lambda: |-
                using namespace esphome::nspanel_lovelace;

                // Parse the first forecast day
                JsonObjectConst forecast_data = response["response"]["weather.forecast_home"]["forecast"][0];
                std::string condition = forecast_data["condition"].as<std::string>();
                float temp_min = forecast_data["templow"].as<float>();
                float temp_max = forecast_data["temperature"].as<float>();

                // Update temperature display (first item in entities_column)
                auto temp_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 0);
                if (temp_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f:%.1f", temp_min, temp_max);
                  temp_item->set_value(buf);

                  // Look up and set weather icon
                  Icon icon{};
                  if (try_get_value(WEATHER_ICON_MAP, icon, condition.c_str())) {
                    temp_item->set_icon_value(icon.value);
                    temp_item->set_icon_color(icon.color);
                  } else {
                    temp_item->set_icon_value(icon_t::weather_sunny);
                    temp_item->set_icon_color(color::rgb(255, 255, 0));
                  }
                }

                // Trigger screensaver update
                id(nspanel)->update_screensaver();

# Screensaver configuration with empty placeholder entities
cards:
  screensaver:
    type: screensaver2
    time_id: homeassistant_time
    wake_target: home
    time_format: '%H:%M'
    date_format: '%d/%m'

    entities_column:
      # Weather forecast - updated by script, not HA entity
      - entity_id: empty  # Placeholder entity (no HA subscription)
        name: " "
        icon: weather-sunny
        value: " "

      # Outdoor temperature - normal HA entity
      - entity_id: sensor.outdoor_temperature
        name: "Outside"
        icon: thermometer
        value: !lambda |-
          return x + "°C";

# Subscribe to weather entity state to trigger updates
sensor:
  - platform: homeassistant
    id: weather_home_state
    entity_id: weather.forecast_home
    on_value:
      then:
        - script.execute: weather_forecast_update
```

**Key Points:**

1. **Empty Entity**: Use `entity_id: empty` to create placeholder items that won't subscribe to Home Assistant entities
2. **Direct Updates**: Use `get_screensaver_item()` to get a pointer to specific screensaver items
3. **Trigger Updates**: Call `update_screensaver()` after modifying items to push changes to the display
4. **Weather Icon Lookup**: Use `try_get_value(WEATHER_ICON_MAP, icon, condition.c_str())` to map condition strings to icons

**Usage Notes:**

1. **Case Sensitivity:** Weather conditions are case-sensitive and should match Home Assistant's standard values
2. **Fallback Required:** Always provide a fallback icon/color in case the condition isn't in the map
3. **Color Conversion:** Use `color::rgb565()` to convert the Icon's color field to the correct format
4. **Attribute Access:** Weather forecasts often store the condition in the `condition` attribute, not the state

**Common Pattern:**
```yaml
# Reusable pattern for any weather entity
icon: !lambda |-
  Icon icon{};
  if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
    return icon.value;
  }
  return icon_t::weather_sunny;

color: !lambda |-
  Icon icon{};
  if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
    return color::rgb565(icon.color);
  }
  return color::yellow;
```

**Advanced - Custom Color Override:**
```yaml
# Use icon from map but override color based on temperature
icon: !lambda |-
  Icon icon{};
  if (try_get_value(WEATHER_ICON_MAP, icon, x)) {
    return icon.value;
  }
  return icon_t::weather_sunny;

color: !lambda |-
  // Color based on current temperature instead of weather type
  auto temp = value_or_default(attr(ha_attr_type::temperature, ""), 20.0);

  if (temp > 30.0) return color::red;      // Hot
  if (temp > 20.0) return color::orange;   // Warm
  if (temp > 10.0) return color::yellow;   // Mild
  if (temp > 0.0) return color::cyan;      // Cold
  return color::blue;                       // Freezing
```

---

## Screensaver Direct Access Functions

These functions allow you to directly manipulate screensaver items from lambdas, useful for updating items that aren't tied to Home Assistant entities.

### get_screensaver_item

Get a pointer to a specific screensaver item for direct manipulation.

```cpp
ScreensaverEntityItem* get_screensaver_item(screensaver_section section, size_t index)
```

**Parameters:**
- `section` - Which section of the screensaver (see screensaver_section enum)
- `index` - Index within that section (0-based)

**Returns:** Pointer to `ScreensaverEntityItem` or `nullptr` if not found

**Screensaver Sections:**

| Section | Enum Value | Max Items | Display Location |
|---------|-----------|-----------|------------------|
| entities_column | `screensaver_section::entities_column` | 4 | Left column |
| entities_bottom | `screensaver_section::entities_bottom` | 6 | Bottom row |
| entities_under_clock | `screensaver_section::entities_under_clock` | 5 | Under clock |

**Item Methods:**

Once you have a pointer to an item, you can call these methods:

```cpp
item->set_value(const std::string &value)           // Set display value
item->set_icon_value(const icon_char_t *icon)       // Set icon character
item->set_icon_color(std::array<uint8_t, 3> rgb)   // Set icon color (RGB888)
item->set_icon_color(uint16_t rgb565)               // Set icon color (RGB565)
```

**Example:**
```yaml
lambda: |-
  using namespace esphome::nspanel_lovelace;

  // Get the first item in the column
  auto item = id(nspanel)->get_screensaver_item(
    screensaver_section::entities_column, 0);

  if (item != nullptr) {
    item->set_value("25.3°C");
    item->set_icon_value(icon_t::thermometer);
    item->set_icon_color(color::rgb(255, 0, 0));
  }
```

### update_screensaver

Trigger a screensaver display update after modifying items.

```cpp
void update_screensaver()
```

**Important:** Always call this after modifying screensaver items to push changes to the display.

**Example:**
```yaml
lambda: |-
  using namespace esphome::nspanel_lovelace;

  auto item = id(nspanel)->get_screensaver_item(
    screensaver_section::entities_bottom, 2);

  if (item != nullptr) {
    item->set_value("Updated!");
  }

  // Push changes to display
  id(nspanel)->update_screensaver();
```

### Empty Entity Placeholders

Use `entity_id: empty` in screensaver configurations to create placeholder items that:
- Don't subscribe to any Home Assistant entity (no network overhead)
- Don't display default icon/name/value
- Can be fully controlled from lambdas and scripts

**Example:**
```yaml
cards:
  screensaver:
    type: screensaver2
    entities_column:
      # Placeholder for script-controlled data
      - entity_id: empty
        name: " "
        icon: alert-circle
        value: " "
```

**Use Cases:**
1. **Weather Forecasts**: Fetch data from `weather.get_forecasts` and update directly
2. **Calculated Values**: Display computed values that don't exist as HA entities
3. **Custom Data Sources**: Integrate data from non-HA sources
4. **Dynamic Dashboards**: Change what's displayed based on context

### Complete Example - Multi-Source Weather Display

```yaml
script:
  - id: weather_update
    mode: single
    then:
      - homeassistant.action:
          action: weather.get_forecasts
          data:
            entity_id: weather.forecast_home
            type: hourly
          capture_response: true
          on_success:
            - lambda: |-
                using namespace esphome::nspanel_lovelace;

                // Parse forecast data
                JsonObjectConst forecast = response["response"]["weather.forecast_home"]["forecast"][0];
                std::string condition = forecast["condition"].as<std::string>();
                float temp_max = forecast["temperature"].as<float>();
                float wind_speed = forecast["wind_speed"].as<float>();
                float precipitation = forecast["precipitation"].as<float>();

                // Update temperature item
                auto temp_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 0);
                if (temp_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f°C", temp_max);
                  temp_item->set_value(buf);

                  Icon icon{};
                  if (try_get_value(WEATHER_ICON_MAP, icon, condition.c_str())) {
                    temp_item->set_icon_value(icon.value);
                    temp_item->set_icon_color(icon.color);
                  }
                }

                // Update wind speed with color gradient
                auto wind_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 1);
                if (wind_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f km/h", wind_speed);
                  wind_item->set_value(buf);

                  // HSV gradient: green (low wind) to red (high wind)
                  auto rgb_vec = hsv2rgb(max(20.f - wind_speed, 0.f)/30.f, 1.0, 0.8);
                  std::array<uint8_t, 3> rgb = {rgb_vec[0], rgb_vec[1], rgb_vec[2]};
                  wind_item->set_icon_color(rgb);
                }

                // Update precipitation with threshold color
                auto precip_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 2);
                if (precip_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f mm", precipitation);
                  precip_item->set_value(buf);

                  if (precipitation > 2.0) {
                    precip_item->set_icon_color(color::rgb(128, 0, 0));  // Red
                  } else {
                    precip_item->set_icon_color(color::rgb(0, 128, 128));  // Cyan
                  }
                }

                // Push all changes to display
                id(nspanel)->update_screensaver();

sensor:
  - platform: homeassistant
    id: weather_state
    entity_id: weather.forecast_home
    on_value:
      then:
        - script.execute: weather_update

cards:
  screensaver:
    type: screensaver2
    entities_column:
      - entity_id: empty
        name: " "
        icon: weather-sunny
        value: " "

      - entity_id: empty
        name: " "
        icon: weather-windy
        value: " "

      - entity_id: empty
        name: " "
        icon: water
        value: " "
```

---

## Time/Date Functions

### iso8601_to_tm

Parse ISO8601 datetime string to tm struct.

```cpp
bool iso8601_to_tm(const char* iso8601_string, tm &t)
```

**Parameters:**
- `iso8601_string` - ISO8601 formatted string
- `t` - Output tm struct (modified in-place)

**Returns:** true if successful

**Example:**
```yaml
value: !lambda |-
  auto finish_time = attr(ha_attr_type::finishes_at, "");
  if (!finish_time.empty()) {
    tm t;
    if (iso8601_to_tm(finish_time.c_str(), t)) {
      // Calculate remaining time
      // (simplified example)
      return std::string("Ends at ") + std::to_string(t.tm_hour) + ":" + std::to_string(t.tm_min);
    }
  }
  return std::string("N/A");
```

---

## Memory Functions

### psram_available

Check if PSRAM is available.

```cpp
bool psram_available()
```

**Returns:** true if PSRAM is available and has free space

**Example:**
```yaml
value: !lambda |-
  if (psram_available()) {
    return std::string("PSRAM OK");
  }
  return std::string("No PSRAM");
```

### psram_used

Get used PSRAM size.

```cpp
size_t psram_used()
```

**Returns:** Bytes of PSRAM used

**Example:**
```yaml
value: !lambda |-
  if (psram_available()) {
    auto used = psram_used();
    return std::to_string(used / 1024) + " KB";
  }
  return std::string("N/A");
```

---

## Complete Examples

### Smart Temperature Display

```yaml
entities:
  - entity_id: sensor.temperature
    value: !lambda |-
      auto temp = value_or_default(x, 0.0);

      // Format display
      std::string result = std::to_string((int)temp) + "°C";

      return result;

    color: !lambda |-
      auto temp = value_or_default(x, 20.0);

      // Color gradient: Blue (cold) → Green → Yellow → Red (hot)
      auto hue = scale_value(temp, {0.0, 40.0}, {0.66, 0.0});
      hue = std::max(0.0, std::min(0.66, hue));  // Clamp 0-0.66

      auto rgb = hsv2rgb(hue, 1.0, 1.0);
      return color::rgb(rgb[0], rgb[1], rgb[2]);
```

### Parse Multi-Value Sensor

```yaml
entities:
  - entity_id: sensor.multi_value
    # Entity state: "temp:23.5,humid:65,pressure:1013"

    value: !lambda |-
      std::vector<std::string> parts;
      split_str(',', x, parts);

      std::string result;
      for (auto &part : parts) {
        std::vector<std::string> kv;
        split_str(':', part, kv, 2);

        if (kv.size() == 2) {
          if (contains_value(kv[0], "temp")) {
            result = kv[1] + "°C";
            break;
          }
        }
      }

      return result.empty() ? std::string("N/A") : result;
```

### Format Entity Name

```yaml
entities:
  - entity_id: sensor.bedroom_temperature_sensor
    name: !lambda |-
      // Get friendly name from attributes
      auto friendly = attr(ha_attr_type::friendly_name, "");

      if (!friendly.empty()) {
        std::string name = friendly;
        // Clean up the name
        replace_all(name, "_", " ");
        replace_all(name, "  ", " ");
        return name;
      }

      // Fallback: format entity_id
      std::string name = entity->get_entity_id();
      replace_all(name, "sensor.", "");
      replace_all(name, "_", " ");
      return name;
```

### Conditional Color Based on Multiple Factors

```yaml
entities:
  - entity_id: climate.living_room
    depends_on:
      - binary_sensor.window
      - sensor.outdoor_temp

    color: !lambda |-
      auto window = other_entity("binary_sensor.window");
      auto outdoor = other_entity("sensor.outdoor_temp");

      // Warning if window is open
      if (window != nullptr && window->get_state() == "on") {
        return color::orange;
      }

      // Color based on mode
      auto mode = attr(ha_attr_type::hvac_mode, "");
      if (mode == "heat") {
        // Gradient based on outdoor temp
        if (outdoor != nullptr) {
          auto temp = value_or_default(outdoor->get_state(), 20.0);
          if (temp < 5.0) return color::red;      // Very cold outside
          if (temp < 15.0) return color::orange;  // Cold outside
          return color::yellow;                   // Mild
        }
        return color::red;
      }

      if (mode == "cool") return color::blue;
      if (mode == "off") return color::gray;

      return color::green;
```

### Smart Brightness Display

```yaml
entities:
  - entity_id: light.living_room
    value: !lambda |-
      if (x == "off") return std::string("Off");

      auto brightness = attr(ha_attr_type::brightness, "");
      if (!brightness.empty()) {
        auto raw = value_or_default(brightness, 0);

        // Scale 0-255 to 0-100
        auto pct = scale_value(raw, {0.0, 255.0}, {0.0, 100.0});

        return std::to_string((int)pct) + "%";
      }

      return std::string("On");
```

---

## Standard C++ Functions

You can also use standard C++ library functions:

### String Functions

```cpp
std::to_string(int|double value)    // Convert number to string
str.empty()                         // Check if string is empty
str.length()                        // Get string length
str.substr(pos, len)                // Extract substring
str.find(substr)                    // Find substring position
str.c_str()                         // Get C-string pointer
```

### Math Functions

```cpp
std::abs(value)                     // Absolute value
std::min(a, b)                      // Minimum
std::max(a, b)                      // Maximum
std::round(value)                   // Round to nearest integer
std::floor(value)                   // Round down
std::ceil(value)                    // Round up
std::sqrt(value)                    // Square root
std::pow(base, exp)                 // Power
```

**Example:**
```yaml
value: !lambda |-
  auto temp = value_or_default(x, 0.0);
  auto rounded = std::round(temp * 10.0) / 10.0;  // Round to 1 decimal
  return std::to_string(rounded) + "°C";
```

---

## Best Practices

### 1. Check for Empty/Null

```cpp
// Good
auto value = attr(ha_attr_type::temperature, "");
if (!value.empty()) {
  // Use value
}

// Good
auto entity = other_entity("sensor.temp");
if (entity != nullptr) {
  // Use entity
}
```

### 2. Use Defaults

```cpp
// Good - handles non-numeric strings gracefully
auto temp = value_or_default(x, 20.0);

// Bad - will throw exception on invalid input
double temp = std::stod(x);
```

### 3. Reuse Calculations

```cpp
// Good - calculate once
auto temp = value_or_default(x, 20.0);
if (temp > 25.0) {
  // Use temp
} else {
  // Use temp
}

// Bad - calculate twice
if (value_or_default(x, 20.0) > 25.0) {
  auto temp = value_or_default(x, 20.0);
}
```

### 4. Keep It Simple

If logic becomes complex, consider:
- Moving calculations to Home Assistant templates
- Creating helper entities in HA
- Breaking into multiple simpler lambdas

---

## Next Steps

- [Lambda Expressions](04-lambda-expressions.md) - Using helpers in lambdas
- [Colors and Icons](05-colors-and-icons.md) - Visual customization
- [Examples](07-examples.md) - Real-world implementations
