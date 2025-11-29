# Configuration Reference

Complete reference for all NSPanel Lovelace configuration options.

## Global Configuration

Top-level `nspanel_lovelace` component configuration.

### Basic Options

```yaml
nspanel_lovelace:
  id: nspanel                    # Component ID (required)
  sleep_timeout: 20              # Display timeout in seconds (0-120, default: 10)
  default_card: home             # Card ID to show on startup
  model: eu                      # Panel model: eu, us-l, us-p
```

### Display Settings

Control the display brightness for both active and inactive (dimmed) states.

```yaml
nspanel_lovelace:
  display:
    active_brightness: 100       # Brightness when active (0-100%, default: 100)
    inactive_brightness: 50      # Brightness when dimmed (0-100%, default: 50)
```

**Parameters:**

- `active_brightness`: Brightness percentage when the screen is being touched/used (0-100, default: 100)
- `inactive_brightness`: Brightness percentage after sleep timeout expires (0-100, default: 50)

**Notes:**

- Inactive brightness must be less than active brightness (enforced automatically)
- Values are persisted to flash memory and restored after reboot
- Can be dynamically changed at runtime using the `nspanel_lovelace.set_display_brightness` action
- See [BRIGHTNESS_CONTROL.md](BRIGHTNESS_CONTROL.md) for advanced brightness control examples

### Locale Configuration

```yaml
nspanel_lovelace:
  locale:
    language: en                 # Language code (en, de, fr, etc.)
    temperature_unit: celsius    # celsius or fahrenheit
```

**Supported Languages**: Depends on translation files available. Common: `en`, `de`, `fr`, `es`, `it`, `nl`, `pl`, `pt`, `ru`, `sv`, `cs`, `sk`.

### Weather Integration

```yaml
nspanel_lovelace:
  weather_entity_id: weather.home  # Home Assistant weather entity
```

## Card Configuration

Cards are defined under the `cards:` section with unique IDs.

### Common Card Options

All card types support these options:

```yaml
cards:
  card_id:                       # Unique card identifier
    type: entities           # Card type (required)
    title: "My Card"             # Display title
    hidden: false                # Hide from navigation (default: false)

    # Navigation buttons
    nav_left:
      entity_id: navigate.prev   # Navigate to previous card
    nav_right:
      entity_id: navigate.next   # Navigate to next card
```

### Navigation Entity Types

Special `navigate.*` entity types for card navigation:

- `navigate.prev` - Navigate to previous non-hidden card
- `navigate.next` - Navigate to next non-hidden card
- `navigate.<card_id>` - Navigate to specific card by ID

## Entity Configuration

Entities are defined within cards and support these common options:

### Basic Entity Options

```yaml
entities:
  - entity_id: light.living_room  # Home Assistant entity ID (required)
    name: "Living Room"           # Display name (string or lambda)
    value: "Custom Value"         # Custom value display (string or lambda)
    icon: lightbulb               # Icon name or lambda
    color: red                    # Icon color (string, hex, or lambda)
```

### Special Entity IDs

**Empty Placeholder (`entity_id: empty`)**

For screensaver2 cards, you can use `entity_id: empty` to create placeholder items that don't subscribe to Home Assistant entities. These are useful for displaying data that's updated directly from scripts or lambdas.

```yaml
cards:
  screensaver:
    type: screensaver2
    entities_column:
      # Placeholder for script-controlled data
      - entity_id: empty
        name: " "
        icon: weather-sunny
        value: " "
```

**Benefits:**
- No Home Assistant entity subscription (reduces network overhead)
- No automatic updates from HA state changes
- Full control from lambdas using `get_screensaver_item()`
- Ideal for weather forecasts, calculated values, and custom data sources

**Use Cases:**
1. Weather forecasts fetched from `weather.get_forecasts`
2. Calculated values that don't exist as HA entities
3. Data from non-Home Assistant sources
4. Dynamic content controlled by scripts

See [Helper Functions - Screensaver Direct Access](06-helper-functions.md#screensaver-direct-access-functions) for examples.

### Multi-Entity Dependencies

Subscribe to changes from multiple entities:

```yaml
entities:
  - entity_id: light.living_room
    name: "Room Status"
    depends_on:                   # List of entity IDs to watch
      - binary_sensor.motion
      - sensor.temperature
    value: !lambda |-             # Lambda can access all entities
      auto motion = other_entity("binary_sensor.motion");
      if (motion != nullptr && motion->get_state() == "on") {
        return std::string("Motion!");
      }
      return std::string("Clear");
```

See [Lambda Expressions](04-lambda-expressions.md) for details.

### Icon Configuration

Icons can be specified in multiple ways:

```yaml
# Named icon (from built-in library)
icon: lightbulb

# Hex code
icon: "hex:E335"

# Lambda expression
icon: !lambda |-
  if (x == "on") return icon::lightbulb;
  return icon::lightbulb_outline;
```

See [Icon Reference](05-colors-and-icons.md#icon-reference) for all available icons.

### Color Configuration

Colors can be specified as:

```yaml
# Named color
color: red

# Hex RGB (#RRGGBB or #RGB)
color: "#FF0000"
color: "#F00"

# RGB565 integer
color: 63520

# Lambda expression
color: !lambda |-
  if (x == "on") return color::green;
  return color::gray;
```

See [Color Reference](05-colors-and-icons.md#color-constants) for all color constants.

## Card Type Specific Options

### Screensaver (`screensaver`)

Classic screensaver with date/time and status icons.

```yaml
cards:
  screensaver:
    type: screensaver
    time_id: homeassistant_time   # Time component ID (required)
    wake_target: home             # Card to show when waking
    double_tap_to_unlock: false   # Require double-tap (default: false)

    # Time/date formats (strftime)
    time_format: '%H:%M'
    date_format: '%A, %d. %B %Y'

    # Status icons (0-2 icons)
    status_icon_left:
      entity_id: binary_sensor.door
      icon: door
      color: blue

    status_icon_right:
      entity_id: sensor.temperature
      icon: thermometer
      color: red
```

### Screensaver2 (`screensaver2`)

Enhanced screensaver with multiple entity sections.

```yaml
cards:
  screensaver:
    type: screensaver2
    time_id: homeassistant_time
    wake_target: home
    time_format: '%H:%M'
    date_format: '%d/%m'

    # Column section (0-4 entities) - icon + color + name + value
    entities_column:
      - entity_id: sensor.outdoor_temp
        name: "Outside"
        icon: thermometer
        color: blue

    # Bottom row (0-6 entities) - icon + color + name + value
    entities_bottom:
      - entity_id: light.living_room
        name: "Living"
        icon: lightbulb
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

    # Under clock (0-5 entities) - icon + color only
    entities_under_clock:
      - entity_id: binary_sensor.door
        icon: door
        color: red
```

### Entity Card (`entities`)

Display a list of entities with controls.

```yaml
cards:
  home:
    type: entities
    title: "Home Control"

    # EU/US-L: 1-4 entities, US-P: 1-6 entities
    entities:
      - entity_id: light.living_room
        name: "Living Room Light"

      - entity_id: climate.bedroom
        name: "Bedroom Climate"

      - entity_id: switch.coffee_maker
        name: "Coffee Maker"
```

### Grid Card (`grid`)

Grid layout for entities.

```yaml
cards:
  grid:
    type: grid
    title: "Quick Access"

    # 1-6 entities
    entities:
      - entity_id: light.kitchen
        name: "Kitchen"
        icon: lightbulb

      - entity_id: scene.movie
        name: "Movie"
        icon: movie
```

### Grid Card 2 (`grid2`)

Alternative grid with more slots.

```yaml
cards:
  grid2:
    type: grid2
    title: "All Lights"

    # 1-8 entities
    entities:
      - entity_id: light.bedroom
        name: "Bedroom"
        icon: lightbulb
```

### QR Code Card (`qr`)

Display QR codes with optional labels.

```yaml
cards:
  wifi_qr:
    type: qr
    title: "WiFi QR Code"

    # Static text
    text: "WIFI:T:WPA;S:MyNetwork;P:MyPassword;;"

    # Or lambda for dynamic QR
    # text: !lambda |-
    #   return std::string("https://example.com/id=") + id(device_id);

    # 1-2 label entities (optional)
    entities:
      - entity_id: sensor.wifi_ssid
        name: "Network"
```

### Alarm Card (`alarm`)

Alarm control panel.

```yaml
cards:
  alarm:
    type: alarm
    title: "Security"
    entity_id: alarm_control_panel.home  # Alarm entity (required)

    # Supported arm modes (max 4)
    supported_modes:
      - arm_home
      - arm_away
      - arm_night
      - arm_vacation
```

**Default modes** (if not specified): `arm_home`, `arm_away`, `arm_night`, `arm_vacation`

**Available modes**: `arm_home`, `arm_away`, `arm_night`, `arm_vacation`, `arm_custom_bypass`

### Thermostat Card (`thermo`)

Climate/HVAC control.

```yaml
cards:
  climate:
    type: thermo
    title: "Thermostat"
    entity_id: climate.living_room  # Climate entity (required)
```

### Media Card (`media`)

Media player controls.

```yaml
cards:
  media:
    type: media
    title: "Music"
    entity_id: media_player.living_room  # Media player entity (required)

    # Additional media entities (0-7 more, 8 total max)
    entities:
      - entity_id: media_player.bedroom
        name: "Bedroom"

      - entity_id: media_player.kitchen
        name: "Kitchen"
```

## Supported Entity Types

The component supports these Home Assistant entity types:

### Sensors and Binary Sensors
- `sensor.*` - Numeric and text sensors
- `binary_sensor.*` - On/off sensors

### Lights and Switches
- `light.*` - Light controls with brightness/color
- `switch.*` - On/off switches

### Climate and Environment
- `climate.*` - HVAC/thermostat controls
- `weather.*` - Weather information
- `fan.*` - Fan controls

### Covers and Locks
- `cover.*` - Blinds, curtains, garage doors
- `lock.*` - Lock controls

### Media and Entertainment
- `media_player.*` - Media playback controls

### Automation and Control
- `automation.*` - Automation triggers
- `script.*` - Script execution
- `scene.*` - Scene activation
- `button.*` - Button triggers
- `input_button.*` - Input button helpers

### Input Helpers
- `input_boolean.*` - Boolean input helpers
- `input_select.*` - Selection input helpers
- `input_number.*` - Number input helpers
- `input_text.*` - Text input helpers
- `select.*` - Select entities
- `number.*` - Number entities
- `text.*` - Text entities

### Other
- `timer.*` - Timer controls
- `alarm_control_panel.*` - Alarm systems
- `vacuum.*` - Vacuum robots
- `sun.*` - Sun state
- `person.*` - Person tracking

## Lambdas

Lambdas enable dynamic values using C++ expressions. Use the `!lambda` YAML tag:

```yaml
value: !lambda |-
  if (x == "on") return std::string("Active");
  return std::string("Inactive");
```

### Available Variables

- `x` - Current entity state (string)
- `state` - Alias for `x`
- `entity` - Entity object with methods
- `attr(type, default)` - Get entity attribute
- `other_entity(entity_id)` - Access other entities

See [Lambda Expressions](04-lambda-expressions.md) for complete details.

## Time Formats

Use standard `strftime` format codes for time/date formatting:

```yaml
time_format: '%H:%M'           # 24-hour: 14:30
time_format: '%I:%M %p'        # 12-hour: 02:30 PM
date_format: '%A, %d. %B %Y'   # Monday, 15. January 2024
date_format: '%d/%m/%Y'        # 15/01/2024
```

Common format codes:
- `%H` - Hour (00-23)
- `%I` - Hour (01-12)
- `%M` - Minute (00-59)
- `%S` - Second (00-59)
- `%p` - AM/PM
- `%d` - Day of month (01-31)
- `%m` - Month (01-12)
- `%Y` - Year (4 digits)
- `%A` - Full weekday name
- `%a` - Abbreviated weekday name
- `%B` - Full month name
- `%b` - Abbreviated month name

See [strftime documentation](https://esphome.io/components/time/#strftime) for all codes.

## Actions

The NSPanel Lovelace component provides actions that can be used in automations.

### Notify on Screensaver

Display a notification overlay on the screensaver page. Works with both `screensaver` and `screensaver2` card types.

```yaml
on_...:
  then:
    - nspanel_lovelace.notify_on_screensaver:
        heading: "Alert"              # Notification title (required)
        message: "Door opened!"       # Notification message (required)
        timeout_ms: 5000             # Auto-dismiss timeout in ms (optional, default: 0)
```

**Parameters:**

- `heading` (required, templatable): Notification title text
- `message` (required, templatable): Notification message text
- `timeout_ms` (optional, templatable): Time in milliseconds before auto-dismissing the notification
  - `0` (default): Notification stays until screensaver refreshes
  - `> 0`: Auto-dismiss after specified milliseconds

**Behavior:**

- Only displays when the screensaver page is currently shown
- Returns silently if not on screensaver page (no error)
- Notification appears as an overlay on the screensaver
- After timeout (if set), the screensaver re-renders to clear the notification

**Examples:**

Simple notification:
```yaml
binary_sensor:
  - platform: gpio
    # ...
    on_press:
      - nspanel_lovelace.notify_on_screensaver:
          heading: "Motion Detected"
          message: "Front door area"
          timeout_ms: 10000
```

Using lambdas for dynamic content:
```yaml
sensor:
  - platform: dht
    # ...
    on_value:
      - nspanel_lovelace.notify_on_screensaver:
          heading: !lambda 'return "Temperature Alert";'
          message: !lambda 'return "Current: " + to_string(x) + "°C";'
          timeout_ms: 5000
```

Expose as Home Assistant service:
```yaml
api:
  services:
    - service: notify_panel
      variables:
        title: string
        msg: string
      then:
        - nspanel_lovelace.notify_on_screensaver:
            heading: !lambda 'return title;'
            message: !lambda 'return msg;'
            timeout_ms: 10000
```

Then call from Home Assistant:
```yaml
# In Home Assistant automation
service: esphome.baie_new_notify_panel
data:
  title: "Doorbell"
  msg: "Someone is at the door"
```

### Set Display Brightness

Dynamically change the display brightness levels at runtime.

```yaml
on_...:
  then:
    - nspanel_lovelace.set_display_brightness:
        active: 100                   # Active brightness 0-100% (optional)
        inactive: 50                  # Inactive brightness 0-100% (optional)
```

**Parameters:**

Both parameters are optional - you can set either or both:

- `active` (optional, templatable): Brightness percentage when screen is being touched/used (0-100)
- `inactive` (optional, templatable): Brightness percentage after sleep timeout (0-100)

**Behavior:**

- Inactive brightness must be less than active brightness (enforced automatically)
- Values are persisted to flash memory and restored after reboot
- If only one parameter is provided, the other remains unchanged
- Changes take effect immediately

**Examples:**

Button to toggle between bright and dim modes:
```yaml
button:
  - platform: template
    name: "Bright Mode"
    on_press:
      - nspanel_lovelace.set_display_brightness:
          active: 100
          inactive: 50

  - platform: template
    name: "Night Mode"
    on_press:
      - nspanel_lovelace.set_display_brightness:
          active: 30
          inactive: 5
```

Adjust brightness based on ambient light sensor:
```yaml
sensor:
  - platform: homeassistant
    entity_id: sensor.living_room_lux
    id: ambient_light
    on_value:
      then:
        - lambda: |-
            uint8_t active = 100;
            uint8_t inactive = 50;

            if (x < 10) {
              active = 30;
              inactive = 5;
            } else if (x < 100) {
              active = 60;
              inactive = 20;
            } else if (x < 500) {
              active = 80;
              inactive = 30;
            }

            id(nspanel)->set_display_dim(inactive, active);
```

Time-based brightness adjustment:
```yaml
time:
  - platform: homeassistant
    id: homeassistant_time
    on_time:
      # Bright during day (6 AM)
      - hours: 6
        minutes: 0
        then:
          - nspanel_lovelace.set_display_brightness:
              active: 100
              inactive: 50

      # Dim at night (10 PM)
      - hours: 22
        minutes: 0
        then:
          - nspanel_lovelace.set_display_brightness:
              active: 30
              inactive: 5
```

Expose as Home Assistant service:
```yaml
api:
  services:
    - service: set_brightness
      variables:
        level: int
      then:
        - nspanel_lovelace.set_display_brightness:
            active: !lambda 'return level;'
            inactive: !lambda 'return level / 2;'
```

Then call from Home Assistant:
```yaml
# In Home Assistant automation
service: esphome.baie_new_set_brightness
data:
  level: 80
```

**See Also:** [BRIGHTNESS_CONTROL.md](BRIGHTNESS_CONTROL.md) for comprehensive brightness control examples and advanced use cases.

### Upload TFT Firmware

Upload new TFT firmware to the Nextion display from a URL.

```yaml
on_...:
  then:
    - nspanel_lovelace.upload_tft:
        url: "http://homeassistant.local:8123/local/nspanel.tft"  # TFT file URL (required)
```

**Parameters:**

- `url` (Required, string, templatable): URL of the TFT firmware file
  - Must be accessible from the NSPanel (not from Home Assistant)
  - Supports HTTP and HTTPS URLs
  - File must be in Nextion TFT format

**Notes:**

- Upload can take several minutes depending on file size and network speed
- Display will show upload progress
- Panel will automatically reboot after successful upload
- If upload fails, panel will continue using existing firmware

**Examples:**

Expose as Home Assistant service:
```yaml
api:
  services:
    - service: upload_tft
      variables:
        url: string
      then:
        - nspanel_lovelace.upload_tft:
            url: !lambda 'return url;'
```

Then call from Home Assistant:
```yaml
# In Home Assistant automation
service: esphome.nspanel_upload_tft
data:
  url: "http://homeassistant.local:8123/local/nspanel_v1.2.3.tft"
```

Use with button:
```yaml
button:
  - platform: template
    name: "Update Display Firmware"
    on_press:
      - nspanel_lovelace.upload_tft:
          url: "http://192.168.1.100:8123/local/nspanel.tft"
```

Dynamic URL from sensor:
```yaml
text_sensor:
  - platform: homeassistant
    id: tft_url
    entity_id: input_text.tft_firmware_url

button:
  - platform: template
    name: "Update from URL"
    on_press:
      - nspanel_lovelace.upload_tft:
          url: !lambda 'return id(tft_url).state;'
```

## Validation Rules

### Entity Limits by Card Type

| Card Type | Min Entities | Max Entities | Notes |
|-----------|--------------|--------------|-------|
| entities (EU/US-L) | 1 | 4 | Standard models |
| entities (US-P) | 1 | 6 | Portrait model |
| grid | 1 | 6 | All models |
| grid2 | 1 | 8 | All models |
| qr | 0 | 2 | Labels only |
| media | 0 | 8 | Includes main entity |
| screensaver | 0 | 2 | Status icons |
| screensaver2 column | 0 | 4 | Column section |
| screensaver2 bottom | 0 | 6 | Bottom row |
| screensaver2 under_clock | 0 | 5 | Under clock |

### Timeout Limits

```yaml
sleep_timeout: 20  # 0-120 seconds
```

- Minimum: 0 (never sleep)
- Maximum: 120 seconds
- Default: 10 seconds

### Brightness Limits

```yaml
display:
  active_brightness: 100    # 0-100%
  inactive_brightness: 50   # 0-100%
```

Both values range from 0 (off) to 100 (maximum brightness).

## Next Steps

- [Card Types](03-card-types.md) - Detailed card type documentation
- [Lambda Expressions](04-lambda-expressions.md) - Dynamic values and logic
- [Colors and Icons](05-colors-and-icons.md) - Visual customization
