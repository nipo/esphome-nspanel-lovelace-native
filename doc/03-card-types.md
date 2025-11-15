# Card Types

Complete reference for all available card types with examples.

## Overview

Cards are the main UI pages displayed on the NSPanel. Each card has a unique ID and specific configuration options.

### Card Navigation

Cards can be navigated using:
- **Touch gestures** - Swipe left/right to navigate
- **Navigation buttons** - Configure `nav_left`/`nav_right` on cards
- **Special navigate entities** - Use `navigate.prev`, `navigate.next`, or `navigate.<card_id>`

---

## Screensaver (`screensaver`)

Classic screensaver showing date, time, and optional status icons.

### Configuration

```yaml
cards:
  screensaver:
    type: screensaver
    time_id: homeassistant_time   # Required: time component ID
    wake_target: home             # Card to show when touched
    double_tap_to_unlock: false   # Require double-tap to wake

    # Time/date display (strftime format)
    time_format: '%H:%M'          # Default: '%H:%M'
    date_format: '%A, %d. %B %Y'  # Default: '%A, %d. %B %Y'

    # Status icons (0-2 icons)
    status_icon_left:
      entity_id: binary_sensor.front_door
      icon: door
      color: !lambda |-
        if (x == "on") return color::red;
        return color::green;

    status_icon_right:
      entity_id: sensor.outdoor_temperature
      icon: thermometer
      color: blue
```

### Status Icons

Each status icon displays:
- **Icon** - Based on icon configuration
- **Color** - Static or dynamic via lambda

Maximum 2 status icons (left and right).

### Example: Door and Temperature Monitor

```yaml
cards:
  screensaver:
    type: screensaver
    time_id: homeassistant_time
    wake_target: home
    time_format: '%I:%M %p'
    date_format: '%A, %B %d'

    status_icon_left:
      entity_id: binary_sensor.front_door
      icon: !lambda |-
        if (x == "on") return icon::door_open;
        return icon::door_closed;
      color: !lambda |-
        if (x == "on") return color::orange;
        return color::green;

    status_icon_right:
      entity_id: sensor.outdoor_temp
      icon: thermometer
      color: !lambda |-
        auto temp = value_or_default(x, 20.0);
        if (temp > 25.0) return color::red;
        if (temp < 10.0) return color::blue;
        return color::green;
```

---

## Screensaver2 (`screensaver2`)

Enhanced screensaver with multiple entity sections for richer information display.

### Configuration

```yaml
cards:
  screensaver:
    type: screensaver2
    time_id: homeassistant_time
    wake_target: home
    double_tap_to_unlock: false
    time_format: '%H:%M'
    date_format: '%d/%m'

    # Column section (0-4 entities)
    # Displays: icon + color + name + value
    entities_column:
      - entity_id: sensor.outdoor_temp
        name: "Outside"
        value: !lambda |-
          return x + "°C";
        icon: thermometer
        color: blue

    # Bottom row (0-6 entities)
    # Displays: icon + color + name + value
    entities_bottom:
      - entity_id: light.living_room
        name: "Living"
        icon: lightbulb
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

    # Under clock (0-5 entities)
    # Displays: icon + color only (compact)
    entities_under_clock:
      - entity_id: binary_sensor.motion
        icon: motion_sensor
        color: !lambda |-
          if (x == "on") return color::red;
          return color::gray;
```

### Sections

**entities_column** (0-4 entities)
- Position: Left column
- Display: Full (icon + color + name + value)
- Best for: Key sensors and status information

**entities_bottom** (0-6 entities)
- Position: Bottom row
- Display: Full (icon + color + name + value)
- Best for: Frequently monitored entities

**entities_under_clock** (0-5 entities)
- Position: Below time display
- Display: Compact (icon + color only, no text)
- Best for: Binary status indicators

### Example: Complete Home Status

```yaml
cards:
  screensaver:
    type: screensaver2
    time_id: homeassistant_time
    wake_target: home
    time_format: '%H:%M'
    date_format: '%d/%m/%Y'

    entities_column:
      - entity_id: sensor.outdoor_temperature
        name: "Out"
        value: !lambda |-
          return x + "°";
        icon: thermometer
        color: "#4FC3F7"

      - entity_id: sensor.indoor_temperature
        name: "In"
        value: !lambda |-
          return x + "°";
        icon: home_thermometer
        color: "#FFA726"

      - entity_id: sensor.humidity
        name: "Humid"
        value: !lambda |-
          return x + "%";
        icon: water_percent
        color: "#66BB6A"

    entities_bottom:
      - entity_id: light.living_room
        name: "Living"
        icon: lightbulb
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

      - entity_id: light.bedroom
        name: "Bedroom"
        icon: bed
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

      - entity_id: cover.garage
        name: "Garage"
        icon: !lambda |-
          if (x == "open") return icon::garage_open;
          return icon::garage;
        color: !lambda |-
          if (x == "open") return color::orange;
          return color::green;

    entities_under_clock:
      - entity_id: binary_sensor.front_door
        icon: door
        color: !lambda |-
          if (x == "on") return color::red;
          return color::green;

      - entity_id: binary_sensor.motion_entrance
        icon: motion_sensor
        color: !lambda |-
          if (x == "on") return color::orange;
          return color::gray;

      - entity_id: binary_sensor.window_living
        icon: window_open
        color: !lambda |-
          if (x == "on") return color::cyan;
          return color::gray;
```

---

## Entity Card (`cardEntities`)

Display a list of entities with touch controls. Tapping an entity opens a detail popup for control.

### Configuration

```yaml
cards:
  home:
    type: cardEntities
    title: "Home Control"

    # Navigation buttons
    nav_left:
      entity_id: navigate.prev
    nav_right:
      entity_id: navigate.lights

    # EU/US-L: 1-4 entities, US-P: 1-6 entities
    entities:
      - entity_id: light.living_room
        name: "Living Room"
        icon: lightbulb
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

      - entity_id: climate.bedroom
        name: "Bedroom"
        value: !lambda |-
          auto temp = entity->get_attribute(ha_attr_type::current_temperature, "");
          if (!temp.empty()) return temp + "°C";
          return std::string("--");

      - entity_id: cover.blinds
        name: "Blinds"
        icon: !lambda |-
          if (x == "open") return icon::blinds_open;
          if (x == "closed") return icon::blinds;
          return icon::blinds_open;
```

### Entity Behavior

When an entity is tapped, a detail popup appears based on entity type:

| Entity Type | Popup Behavior |
|-------------|----------------|
| `light.*` | Brightness slider, color picker (if supported) |
| `climate.*` | Temperature controls, mode selection |
| `cover.*` | Position slider, open/stop/close buttons |
| `fan.*` | Speed controls |
| `media_player.*` | Playback controls |
| `switch.*`, `input_boolean.*` | Toggle on/off |
| `input_select.*`, `select.*` | Option selection |
| `input_number.*`, `number.*` | Value adjustment |
| `scene.*`, `script.*`, `button.*` | Execute action |

### Example: Room Control

```yaml
cards:
  living_room:
    type: cardEntities
    title: "Living Room"

    entities:
      # Main light with brightness
      - entity_id: light.ceiling
        name: "Ceiling Light"
        value: !lambda |-
          if (x == "off") return std::string("Off");
          auto brightness = entity->get_attribute(ha_attr_type::brightness, "");
          if (!brightness.empty()) {
            int pct = (value_or_default(brightness, 0) * 100) / 255;
            return std::to_string(pct) + "%";
          }
          return std::string("On");

      # Climate with current temperature
      - entity_id: climate.ac
        name: "AC"
        icon: thermometer
        value: !lambda |-
          auto temp = entity->get_attribute(ha_attr_type::current_temperature, "");
          auto target = entity->get_attribute(ha_attr_type::temperature, "");
          if (!temp.empty() && !target.empty()) {
            return temp + "° → " + target + "°";
          }
          return x;

      # Window blinds with position
      - entity_id: cover.blinds
        name: "Blinds"
        value: !lambda |-
          if (x == "closed") return std::string("Closed");
          if (x == "open") {
            auto pos = entity->get_attribute(ha_attr_type::current_position, "");
            if (!pos.empty()) return pos + "%";
            return std::string("Open");
          }
          return x;
```

---

## Grid Card (`cardGrid`)

Display entities in a grid layout for quick access. Best for switches, scenes, and simple controls.

### Configuration

```yaml
cards:
  scenes:
    type: cardGrid
    title: "Scenes"

    # 1-6 entities
    entities:
      - entity_id: scene.movie
        name: "Movie"
        icon: movie
        color: "#9C27B0"

      - entity_id: scene.reading
        name: "Reading"
        icon: book_open
        color: "#FFA726"

      - entity_id: scene.cooking
        name: "Cooking"
        icon: chef_hat
        color: "#66BB6A"

      - entity_id: scene.party
        name: "Party"
        icon: party_popper
        color: "#EC407A"

      - entity_id: scene.sleep
        name: "Sleep"
        icon: sleep
        color: "#42A5F5"

      - entity_id: scene.morning
        name: "Morning"
        icon: weather_sunny
        color: "#FFEB3B"
```

### Grid Layout

- **6 slots maximum** per card
- Grid automatically arranges icons
- Tapping an entity executes its default action or opens detail popup

### Example: Switch Grid

```yaml
cards:
  switches:
    type: cardGrid
    title: "Quick Switches"

    entities:
      - entity_id: switch.porch_light
        name: "Porch"
        icon: lightbulb_outline
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

      - entity_id: switch.garden_lights
        name: "Garden"
        icon: outdoor_lamp
        color: !lambda |-
          if (x == "on") return color::yellow;
          return color::gray;

      - entity_id: switch.fountain
        name: "Fountain"
        icon: fountain
        color: !lambda |-
          if (x == "on") return color::cyan;
          return color::gray;

      - entity_id: switch.security
        name: "Security"
        icon: shield_home
        color: !lambda |-
          if (x == "on") return color::green;
          return color::red;
```

---

## Grid Card 2 (`cardGrid2`)

Extended grid layout with 8 slots instead of 6.

### Configuration

```yaml
cards:
  all_lights:
    type: cardGrid2
    title: "All Lights"

    # 1-8 entities
    entities:
      - entity_id: light.living_room
        name: "Living"
        icon: sofa

      - entity_id: light.kitchen
        name: "Kitchen"
        icon: silverware_fork_knife

      - entity_id: light.bedroom
        name: "Bedroom"
        icon: bed

      - entity_id: light.bathroom
        name: "Bath"
        icon: shower

      - entity_id: light.office
        name: "Office"
        icon: desk

      - entity_id: light.hallway
        name: "Hall"
        icon: exit_run

      - entity_id: light.garage
        name: "Garage"
        icon: garage

      - entity_id: light.outdoor
        name: "Outside"
        icon: outdoor_lamp
```

---

## QR Code Card (`cardQR`)

Display QR codes for WiFi credentials, URLs, or dynamic content.

### Configuration

```yaml
cards:
  wifi_qr:
    type: cardQR
    title: "Guest WiFi"

    # Static QR content
    text: "WIFI:T:WPA;S:GuestNetwork;P:SecurePassword123;;"

    # Optional label entities (0-2)
    entities:
      - entity_id: sensor.wifi_ssid
        name: "Network"
        value: "GuestNetwork"

      - entity_id: sensor.wifi_type
        name: "Security"
        value: "WPA2"
```

### QR Text Format

**WiFi QR Code**:
```
WIFI:T:<encryption>;S:<ssid>;P:<password>;;
```
- `T`: Authentication type (WPA, WEP, or blank for none)
- `S`: Network SSID
- `P`: Password

**URL QR Code**:
```
https://example.com/page
```

### Dynamic QR Codes

Use lambdas for dynamic QR content:

```yaml
cards:
  device_qr:
    type: cardQR
    title: "Device Info"

    # Dynamic QR content
    text: !lambda |-
      auto device_id = id(unique_device_id).state;
      return std::string("https://myapp.com/device?id=") + device_id;

    entities:
      - entity_id: sensor.device_id
        name: "Device ID"
```

### Example: Guest WiFi

```yaml
cards:
  guest_wifi:
    type: cardQR
    title: "Guest WiFi"
    text: "WIFI:T:WPA;S:MyHomeGuest;P:Welcome2024!;;"

    entities:
      - entity_id: sensor.wifi_guest_ssid
        name: "Network"
        value: "MyHomeGuest"
```

---

## Alarm Card (`cardAlarm`)

Alarm control panel for security systems.

### Configuration

```yaml
cards:
  alarm:
    type: cardAlarm
    title: "Security System"
    entity_id: alarm_control_panel.home  # Required

    # Supported arm modes (max 4, optional)
    supported_modes:
      - arm_home     # Arm home mode
      - arm_away     # Arm away mode
      - arm_night    # Arm night mode
      - arm_vacation # Arm vacation mode
```

### Arm Modes

**Default modes** (if `supported_modes` not specified):
- `arm_home`
- `arm_away`
- `arm_night`
- `arm_vacation`

**All available modes**:
- `arm_home` - Home/stay mode
- `arm_away` - Away mode
- `arm_night` - Night/sleep mode
- `arm_vacation` - Vacation mode
- `arm_custom_bypass` - Custom bypass mode

Maximum 4 modes can be displayed simultaneously.

### Alarm States and Icons

| State | Icon | Color |
|-------|------|-------|
| disarmed | shield_off | Green |
| armed_home | shield_home | Red |
| armed_away | shield_lock | Red |
| armed_night | shield_moon | Red |
| armed_vacation | shield_airplane | Red |
| armed_custom_bypass | shield | Red |
| arming/pending | shield | Orange |
| triggered | bell_ring | Red |

### Example: Home Security

```yaml
cards:
  security:
    type: cardAlarm
    title: "Home Security"
    entity_id: alarm_control_panel.house

    # Only show home and away modes
    supported_modes:
      - arm_home
      - arm_away
```

---

## Thermostat Card (`cardThermo`)

Climate/HVAC control with temperature adjustment and mode selection.

### Configuration

```yaml
cards:
  climate:
    type: cardThermo
    title: "Climate Control"
    entity_id: climate.living_room  # Required
```

### Features

The thermostat card automatically displays controls based on the climate entity's supported features:

- **Temperature control** - Adjust target temperature
- **Mode selection** - Heat, Cool, Auto, Off, etc.
- **Fan control** - If supported by climate entity
- **Preset modes** - Eco, Comfort, Sleep, etc.
- **Current temperature** - Display actual temperature

### Example: Multi-Zone Climate

```yaml
cards:
  living_climate:
    type: cardThermo
    title: "Living Room"
    entity_id: climate.living_room

  bedroom_climate:
    type: cardThermo
    title: "Bedroom"
    entity_id: climate.bedroom
```

---

## Media Card (`cardMedia`)

Media player controls with playback, volume, and source selection.

### Configuration

```yaml
cards:
  music:
    type: cardMedia
    title: "Music"
    entity_id: media_player.living_room  # Required (primary player)

    # Additional players (0-7 more, 8 total max)
    entities:
      - entity_id: media_player.kitchen
        name: "Kitchen"

      - entity_id: media_player.bedroom
        name: "Bedroom"

      - entity_id: media_player.bathroom
        name: "Bath"
```

### Media Controls

- **Playback** - Play, pause, next, previous
- **Volume** - Adjust volume level
- **Source selection** - Choose input source
- **Track info** - Display current track/artist
- **Multi-player** - Quick switch between players

### Example: Whole Home Audio

```yaml
cards:
  audio:
    type: cardMedia
    title: "Home Audio"
    entity_id: media_player.sonos_living_room

    entities:
      - entity_id: media_player.sonos_kitchen
        name: "Kitchen"
        icon: silverware_fork_knife

      - entity_id: media_player.sonos_bedroom
        name: "Bedroom"
        icon: bed

      - entity_id: media_player.sonos_office
        name: "Office"
        icon: desk

      - entity_id: media_player.sonos_garage
        name: "Garage"
        icon: garage
```

---

## Navigation Examples

### Linear Navigation

Navigate through cards in order:

```yaml
cards:
  home:
    type: cardEntities
    title: "Home"
    nav_left:
      entity_id: navigate.prev
    nav_right:
      entity_id: navigate.next

  lights:
    type: cardGrid
    title: "Lights"
    nav_left:
      entity_id: navigate.prev
    nav_right:
      entity_id: navigate.next

  climate:
    type: cardThermo
    title: "Climate"
    entity_id: climate.living_room
    nav_left:
      entity_id: navigate.prev
    nav_right:
      entity_id: navigate.next
```

### Direct Navigation

Navigate to specific cards:

```yaml
cards:
  home:
    type: cardEntities
    title: "Home"
    nav_left:
      entity_id: navigate.screensaver
    nav_right:
      entity_id: navigate.settings

  settings:
    type: cardGrid
    title: "Settings"
    nav_left:
      entity_id: navigate.home
    nav_right:
      entity_id: navigate.screensaver
```

---

## Next Steps

- [Lambda Expressions](04-lambda-expressions.md) - Add dynamic behavior to your cards
- [Colors and Icons](05-colors-and-icons.md) - Customize visual appearance
- [Examples](07-examples.md) - See complete real-world configurations
