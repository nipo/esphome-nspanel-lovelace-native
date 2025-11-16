# NSPanel HMI Interface Documentation

This document describes the interface between the ESPHome firmware and the Nextion HMI display firmware for the NSPanel Lovelace project.

## Overview

The NSPanel uses a Nextion display that runs custom HMI firmware. Communication between the ESP32 (running ESPHome) and the Nextion display happens via a serial UART connection using a text-based protocol.

## Communication Protocol

### Message Format

Messages are sent as text strings over UART, terminated with a specific byte sequence. The protocol uses `~` (tilde) as a field separator.

### Direction: ESPHome → HMI

Commands sent from ESPHome to the HMI follow this pattern:

```
<command>~<field1>~<field2>~...~<fieldN>
```

### Direction: HMI → ESPHome

Events sent from the HMI to ESPHome follow this pattern:

```
event,<eventType>,<internalId>,<buttonType>,<value>,<type>
```

Common event formats:
- `event,buttonPress2,<entity_id>,<button_type>`
- `event,buttonPress2,<entity_id>,<button_type>,<value>`
- `event,startup,version,<version_number>`
- `event,sleepReached,<page_type>`

## HMI Commands (ESPHome → HMI)

### Page Rendering Commands

#### `pageType`
Switches to a specific page type and renders it with the provided data.

Format: `pageType~<page_type>~<title>~<navigation>~<data...>`

Example:
```
pageType~grid~Lights~navigate.uuid.menu0~arrow-left~65535~navigate.screensaver~home~65535~light~uuid.1~lightbulb~64512~Kitchen~~
```

#### `entityUpd`
Updates the current page with new entity data (used for cards).

Format: `entityUpd~<title>~<navigation>~<entity_data...>`

Example:
```
entityUpd~Living Room~navigate.uuid.menu~arrow-left~17299~navigate.uuid.screensaver~home~17299~light~uuid.5~lightbulb-on~64512~Ceiling~on
```

#### `weatherUpdate`
Updates the screensaver with weather and entity information.

Format: `weatherUpdate~<weather_data>~<entity_data...>`

### Status Commands

#### `statusUpdate`
Updates status icons in the top bar.

Format: `statusUpdate~<left_icon>~<left_color>~<right_icon>~<right_color>`

Example:
```
statusUpdate~~38066~~38066~~
```

#### `date`
Sets the date display.

Format: `date~<date_string>`

Example:
```
date~16/11
```

#### `time`
Sets the time display.

Format: `time~<time_string>`

Example:
```
time~18:07
```

### Utility Commands

#### `timeout`
Sets the sleep timeout for the current page.

Format: `timeout~<seconds>`

Example:
```
timeout~20
```

## HMI Events (HMI → ESPHome)

### Button Press Events

#### Standard Button Press
Format: `event,buttonPress2,<internal_id>,<button_type>[,<value>][,<type>]`

Where:
- `internal_id`: The entity ID or navigation target
- `button_type`: The type of button/action
- `value`: Optional value (e.g., slider position, toggle state)
- `type`: Optional type indicator

Examples:
```
event,buttonPress2,light.kitchen,button
event,buttonPress2,navigate.uuid.lights,button
event,buttonPress2,light.bedroom,onOff,1
event,buttonPress2,climate.living_room,tempUpd,220
```

### Navigation Events

#### Navigation Button
When a navigation button (configured as `nav_left`/`nav_right` in YAML, HMI components: navItem1/navItem2) is pressed:

Format: `event,buttonPress2,navigate.uuid.<page_id>,button`

Example:
```
event,buttonPress2,navigate.uuid.menu,button
event,buttonPress2,navigate.uuid.screensaver,button
```

#### Previous/Next Navigation
For prev/next page navigation:

Format: `event,buttonPress2,nav.prev,button` or `event,buttonPress2,nav.next,button`

### System Events

#### Startup
Sent when the HMI boots up:

Format: `event,startup,version,<version>`

Example:
```
event,startup,version,53
```

#### Sleep Timeout Reached
Sent when the sleep timeout expires:

Format: `event,sleepReached,<current_page_type>`

Example:
```
event,sleepReached,cardGrid
```

#### Exit/Wake
Sent when exiting screensaver or waking up:

Format: `event,buttonPress2,<page_type>,bExit,<tap_count>`

Example:
```
event,buttonPress2,screensaver,bExit,2
```

## Button Types

Common button types sent by the HMI:

### Generic
- `button` - Generic button press
- `onOff` - Toggle button (value: "0" or "1")
- `bExit` - Exit/wake button

### Navigation
- `nav.prev` - Navigate to previous page
- `nav.next` - Navigate to next page
- Navigation items send: `navigate.uuid.<page_id>`

### Climate/Thermostat
- `tempUpd` - Temperature update (value: temp × 10)
- `tempUpdHighLow` - High/low temp update
- `hvac_action` - HVAC mode change

### Light
- `brightnessSlider` - Brightness slider (value: 0-100)
- `colorTempSlider` - Color temperature slider
- `colorWheel` - Color wheel selection

### Cover/Shutter
- `up` - Move cover up
- `down` - Move cover down
- `stop` - Stop cover movement
- `positionSlider` - Position slider (value: 0-100)
- `tiltOpen` - Open tilt
- `tiltClose` - Close tilt
- `tiltStop` - Stop tilt

### Media Player
- `media-next` - Next track
- `media-back` - Previous track
- `media-pause` - Play/pause
- `media-OnOff` - Power on/off
- `media-shuffle` - Toggle shuffle
- `volumeSlider` - Volume slider (value: 0-100)

### Alarm
- `disarm` - Disarm alarm
- `arm_home` - Arm home mode
- `arm_away` - Arm away mode
- `arm_night` - Arm night mode
- `arm_vacation` - Arm vacation mode
- `arm_custom_bypass` - Arm with custom bypass

### Number/Slider
- `numberSet` - Set number value

### Timer
- `timer-start` - Start timer
- `timer-cancel` - Cancel timer
- `timer-pause` - Pause timer
- `timer-finish` - Finish timer

## Page Types

Available page types that can be rendered:

### Cards
- `cardGrid` - Grid of 6 entity buttons (2×3 layout)
- `cardGrid2` - Grid of 8 entity buttons (2×4 layout)
- `cardEntities` - List of 4-6 entities with details
- `cardThermo` - Thermostat control card
- `cardMedia` - Media player control card
- `cardAlarm` - Alarm control panel card
- `cardQR` - QR code display card
- `cardPower` - Power monitoring card (8 items)
- `cardUnlock` - Unlock/lock control card

### Screensavers
- `screensaver` - Basic screensaver with time/date
- `screensaver2` - Enhanced screensaver with weather and entities

## Entity Rendering Format

Entities are rendered as tilde-separated fields:

Format: `<type>~<internal_id>~<icon>~<icon_color>~<display_name>~<value>`

### Entity Types
- `text` - Read-only text/sensor
- `light` - Light entity
- `switch` - Switch entity
- `button` - Button entity
- `delete` - Placeholder for empty slots

### Internal ID Format
- Home Assistant entities: `light.kitchen`, `switch.bedroom`, etc.
- Navigation targets: `navigate.uuid.<page_id>`
- Special targets: `nav.prev`, `nav.next`, `nav.up`
- Delete placeholders: `delete`

### Icon Colors
Colors are 16-bit RGB565 values (0-65535):
- `65535` - White
- `64512` - Orange (active)
- `17299` - Blue
- `38066` - Gray (inactive/off)
- `2113` - Dark green
- `31` - Red

Common patterns:
- Active/on state: `64512` (orange) or `17299` (blue)
- Inactive/off state: `38066` (gray)
- Default: `65535` (white)

## HMI Components and Hotspots

### Navigation Buttons
- `bPrev` / `bNext` - Hardware previous/next buttons (visible on some cards)
- `navItem1` - Left navigation icon (configured as `nav_left` in YAML, typically "back" or custom)
- `navItem2` - Right navigation icon (configured as `nav_right` in YAML, typically "next/home" or custom)

### Swipe Hotspots
The HMI includes swipe detection hotspots:
- `mSwipeLeft` - Swipe from right to left
- `mSwipeRight` - Swipe from left to right
- `mSwipeUp` - Swipe from bottom to top
- `mSwipeDown` - Swipe from top to bottom

**Note**: Swipe hotspots trigger clicks on navigation buttons but are not consistently available across all card types. They are primarily functional in screensaver mode.

### Status Icons
- Top-left icon: Customizable status (e.g., door open)
- Top-right icon: Customizable status (e.g., motion detected)

## Navigation System

### Navigation Items
Navigation items are rendered in the HMI as clickable icons. They contain:
- UUID/internal ID
- Icon character
- Icon color
- Navigation target UUID

When clicked, they send:
```
event,buttonPress2,navigate.uuid.<target_page_id>,button
```

### Navigation Targets
- `navigate.uuid.<page_id>` - Navigate to specific page
- `navigate.screensaver` - Navigate to screensaver
- `nav.prev` - Previous visible page
- `nav.next` - Next visible page
- `nav.up` - Refresh current page

### Default Navigation
For visible (non-hidden) cards:
- `nav_left` (HMI: navItem1, left icon): Previous page or custom
- `nav_right` (HMI: navItem2, right icon): Next page or custom

For hidden cards:
- Both nav items default to screensaver/home unless customized

## Protocol Details

### Message Termination
Messages must be properly terminated according to Nextion protocol:
- Text commands end with three 0xFF bytes
- The ESPHome code handles this automatically in the UART component

### Special Characters
- `~` - Field separator (tilde)
- `,` - Sub-field separator in events
- `.` - Namespace separator in entity IDs

### CRC Validation
Some messages include CRC validation:
```
printh 55 bb
prints sys0,2          // Length
prints tSend.txt,0     // Message content
prints crcval,2        // CRC value
```

The ESPHome firmware validates incoming messages but the specific CRC algorithm wasn't examined in detail.

## Implementation Notes

### Entity IDs and UUIDs
- Internal UUIDs use format: `uuid.<id>` where `<id>` is a unique identifier
- Navigation uses: `navigate.uuid.<page_id>`
- Entity mapping happens in `__init__.py`: actual HA entity IDs are mapped to short UUID references

### State Management
- The HMI does not maintain state - it's a "dumb" display
- All state is managed in ESPHome
- ESPHome sends full updates when page changes or entity state changes
- The `entityUpd` command refreshes only entity data without changing page type

### Rendering Pipeline
1. User action triggers event from HMI
2. ESPHome processes event and updates state
3. ESPHome determines what needs to be rendered
4. ESPHome sends `pageType` command to switch page
5. ESPHome waits `PAGE_UPDATE_DELAY_MS` (default: 50ms)
6. ESPHome sends data update command (`weatherUpdate`, `entityUpd`, etc.)
7. HMI updates display based on commands

**Note**: The delay between `pageType` and data commands prevents race conditions where the HMI hasn't finished loading the new page before receiving data. This delay is configurable via the `PAGE_UPDATE_DELAY_MS` constant in `nspanel_lovelace.h` (default: 50ms). If you experience display issues, you can increase this value (e.g., to 100ms).

### Buffer Sizes
The protocol appears to have practical limits:
- Entity names/values should be kept reasonably short
- Icon characters are single UTF-8 characters from Material Design Icons
- The `render()` methods in C++ pre-allocate buffers based on estimated needs

## Debugging

### Viewing Protocol Traffic
Enable UART debugging in ESPHome to see all communication:

```yaml
uart:
  tx_pin: GPIO16
  rx_pin: GPIO17
  baud_rate: 115200
  debug:
    direction: BOTH
    dummy_receiver: false
```

Look for log messages:
- `[D][nspanel_lovelace:XXXX]: TFT CMD OUT: ...` - Commands sent to HMI
- `[W][nspanel_lovelace:XXXX]: Unknown button press: ...` - Unhandled events from HMI

### Common Issues
1. **Unknown button press warnings**: The HMI sent an event that ESPHome doesn't recognize
2. **No response to swipes**: Swipe hotspots may not be active on current page type
3. **Navigation loops**: Check that navigation UUIDs match actual page IDs
4. **Garbled display**: Usually indicates protocol desync - check UART configuration

## Example Flows

### Button Press Flow
```
1. User taps light icon on grid card
2. HMI sends: event,buttonPress2,light.kitchen,button
3. ESPHome calls toggle service for light.kitchen
4. Home Assistant updates light state
5. ESPHome receives state update from HA
6. ESPome renders update: entityUpd~...~light~uuid.5~lightbulb-on~64512~Kitchen~on~...
7. HMI updates the display
```

### Navigation Flow
```
1. User taps nav_left button (HMI component: navItem1, left arrow)
2. HMI sends: event,buttonPress2,navigate.uuid.menu,button
3. ESPHome looks up page with id "menu"
4. ESPHome renders page: pageType~cardGrid~Menu~...
5. HMI switches to grid page and displays content
```

### Screensaver Timeout Flow
```
1. User inactive for configured timeout
2. HMI sends: event,sleepReached,cardGrid
3. ESPHome renders screensaver: pageType~screensaver2~...
4. User taps screen
5. HMI sends: event,buttonPress2,screensaver2,bExit,2
6. ESPHome renders configured default card or last viewed card
```

## References

- HMI Source: `nspanel-lovelace-ui/HMI/n2t-out/*.txt`
- ESPHome Handler: `components/nspanel_lovelace/nspanel_lovelace.cpp`
- Protocol Rendering: `components/nspanel_lovelace/cards.cpp` and `pages.cpp`
- Entity Types: `components/nspanel_lovelace/types.h`
