# Examples

Real-world configuration examples for common use cases.

## Complete Home Configuration

A full home setup with screensaver, room controls, and climate management.

```yaml
esphome:
  name: home_nspanel
  on_boot:
    then:
      - script.execute: screen_powercycle

<<: !include nspanel-base.yaml

nspanel_lovelace:
  id: nspanel
  sleep_timeout: 30
  default_card: screensaver
  model: eu

  locale:
    language: en
    temperature_unit: celsius

  weather_entity_id: weather.home

  cards:
    # Enhanced Screensaver
    screensaver:
      type: screensaver2
      time_id: homeassistant_time
      wake_target: home
      double_tap_to_unlock: false
      time_format: '%H:%M'
      date_format: '%a %d %b'

      # Column: Key environmental sensors
      entities_column:
        - entity_id: sensor.outdoor_temperature
          name: "Outside"
          value: !lambda |-
            return x + "°C";
          icon: thermometer
          color: !lambda |-
            auto temp = value_or_default(x, 20.0);
            if (temp > 25.0) return color::red;
            if (temp < 10.0) return color::blue;
            return color::green;

        - entity_id: sensor.indoor_temperature
          name: "Inside"
          value: !lambda |-
            return x + "°C";
          icon: home_thermometer
          color: "#FFA726"

        - entity_id: sensor.humidity
          name: "Humidity"
          value: !lambda |-
            return x + "%";
          icon: water_percent
          color: "#42A5F5"

      # Bottom: Room lights
      entities_bottom:
        - entity_id: light.living_room
          name: "Living"
          icon: sofa
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.kitchen
          name: "Kitchen"
          icon: silverware_fork_knife
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.bedroom
          name: "Bedroom"
          icon: bed
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.bathroom
          name: "Bath"
          icon: shower
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

      # Under clock: Security status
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

        - entity_id: lock.front_door
          icon: !lambda |-
            if (x == "locked") return icon::lock;
            return icon::lock_open;
          color: !lambda |-
            if (x == "locked") return color::green;
            return color::red;

    # Home Control Page
    home:
      type: entities
      title: "Home"
      nav_left:
        entity_id: navigate.screensaver
      nav_right:
        entity_id: navigate.climate

      entities:
        # Living room light with brightness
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
          icon: lightbulb
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        # Climate with temp display
        - entity_id: climate.living_room
          name: "Climate"
          value: !lambda |-
            auto current = attr(ha_attr_type::current_temperature, "");
            auto target = attr(ha_attr_type::temperature, "");

            if (!current.empty() && !target.empty()) {
              return current + "° → " + target + "°";
            }

            if (!current.empty()) return current + "°C";
            return x;
          icon: thermometer

        # Window blinds
        - entity_id: cover.living_room_blinds
          name: "Blinds"
          value: !lambda |-
            if (x == "closed") return std::string("Closed");
            if (x == "open") {
              auto pos = attr(ha_attr_type::current_position, "");
              if (!pos.empty()) return pos + "%";
              return std::string("Open");
            }
            return x;
          icon: !lambda |-
            if (x == "open") return icon::blinds_open;
            return icon::blinds;

        # Security status (multi-entity)
        - entity_id: alarm_control_panel.home
          name: "Security"
          depends_on:
            - binary_sensor.front_door
            - binary_sensor.back_door
          value: !lambda |-
            auto front = other_entity("binary_sensor.front_door");
            auto back = other_entity("binary_sensor.back_door");

            int open = 0;
            if (front != nullptr && front->get_state() == "on") open++;
            if (back != nullptr && back->get_state() == "on") open++;

            if (open > 0) {
              return std::to_string(open) + " door(s) open";
            }

            return x;
          icon: shield_home
          color: !lambda |-
            auto front = other_entity("binary_sensor.front_door");
            auto back = other_entity("binary_sensor.back_door");

            if ((front != nullptr && front->get_state() == "on") ||
                (back != nullptr && back->get_state() == "on")) {
              return color::orange;
            }

            if (x == "armed_away") return color::red;
            if (x == "armed_home") return color::yellow;
            return color::green;

    # Climate Control Page
    climate:
      type: thermo
      title: "Climate"
      entity_id: climate.living_room
      nav_left:
        entity_id: navigate.home
      nav_right:
        entity_id: navigate.lights

    # Lights Grid
    lights:
      type: grid2
      title: "Lights"
      nav_left:
        entity_id: navigate.climate
      nav_right:
        entity_id: navigate.scenes

      entities:
        - entity_id: light.living_room
          name: "Living"
          icon: sofa
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.kitchen
          name: "Kitchen"
          icon: silverware_fork_knife
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.dining
          name: "Dining"
          icon: table_chair
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.bedroom
          name: "Bedroom"
          icon: bed
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.bathroom
          name: "Bath"
          icon: shower
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.hallway
          name: "Hall"
          icon: exit_run
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.garage
          name: "Garage"
          icon: garage
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.outdoor
          name: "Outside"
          icon: outdoor_lamp
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

    # Scenes Grid
    scenes:
      type: grid
      title: "Scenes"
      nav_left:
        entity_id: navigate.lights
      nav_right:
        entity_id: navigate.media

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

        - entity_id: scene.good_morning
          name: "Morning"
          icon: weather_sunny
          color: "#FFEB3B"

    # Media Player
    media:
      type: media
      title: "Music"
      entity_id: media_player.living_room
      nav_left:
        entity_id: navigate.scenes
      nav_right:
        entity_id: navigate.screensaver

      entities:
        - entity_id: media_player.kitchen
          name: "Kitchen"
          icon: silverware_fork_knife

        - entity_id: media_player.bedroom
          name: "Bedroom"
          icon: bed

        - entity_id: media_player.bathroom
          name: "Bath"
          icon: shower
```

---

## Smart Climate Control

Advanced climate control with outdoor temperature awareness.

```yaml
cards:
  climate_smart:
    type: entities
    title: "Smart Climate"

    entities:
      - entity_id: climate.living_room
        depends_on:
          - sensor.outdoor_temperature
          - binary_sensor.window_living_room

        name: !lambda |-
          auto window = other_entity("binary_sensor.window_living_room");
          if (window != nullptr && window->get_state() == "on") {
            return std::string("Climate ⚠ Window");
          }
          return std::string("Living Climate");

        value: !lambda |-
          auto current = attr(ha_attr_type::current_temperature, "");
          auto target = attr(ha_attr_type::temperature, "");
          auto outdoor = other_entity("sensor.outdoor_temperature");

          std::string result;

          if (!current.empty() && !target.empty()) {
            result = current + "° → " + target + "°";
          } else if (!current.empty()) {
            result = current + "°";
          } else {
            result = x;
          }

          // Add outdoor temp
          if (outdoor != nullptr) {
            result += " (out: " + outdoor->get_state() + "°)";
          }

          return result;

        icon: !lambda |-
          auto mode = attr(ha_attr_type::hvac_mode, "");
          if (mode == "heat") return icon::fire;
          if (mode == "cool") return icon::snowflake;
          if (mode == "fan_only") return icon::fan;
          return icon::thermometer;

        color: !lambda |-
          auto window = other_entity("binary_sensor.window_living_room");

          // Warning if window open
          if (window != nullptr && window->get_state() == "on") {
            return color::orange;
          }

          auto mode = attr(ha_attr_type::hvac_mode, "");
          if (mode == "heat") return color::red;
          if (mode == "cool") return color::blue;
          if (mode == "off") return color::gray;
          return color::green;
```

---

## Energy Monitoring Dashboard

Track power consumption and production with visual flow indicators.

```yaml
cards:
  energy:
    type: power
    title: "Energy"
    nav_left:
      entity_id: navigate.home
    nav_right:
      entity_id: navigate.screensaver

    entities:
      # Grid power - positive when importing, negative when exporting
      - entity_id: sensor.grid_power
        name: "Grid"
        icon: transmission_tower
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 0) return color::orange;   // Importing
          if (watts < 0) return color::green;    // Exporting
          return color::blue;                     // Balanced
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          // Positive speed = outward flow (importing from grid)
          // Negative speed = inward flow (exporting to grid)
          if (watts > 0) {
            // Importing - scale 0-3000W to 10-100 speed
            int speed = 10 + (int)((watts / 3000.0) * 90);
            return std::min(100, speed);
          } else if (watts < 0) {
            // Exporting - scale 0-3000W to -10 to -100 speed
            int speed = -10 + (int)((watts / 3000.0) * 90);
            return std::max(-100, speed);
          }
          return 0;  // No flow

      # Solar production - always flows inward when producing
      - entity_id: sensor.solar_power
        name: "Solar"
        icon: weather_sunny
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 2000.0) return 0xFFEB;    // Bright yellow
          if (watts > 500.0) return 0xFEA0;     // Orange
          if (watts > 0.0) return 0xA520;       // Brown
          return 0x4208;                         // Dark gray
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 0) {
            // Producing - negative speed (inward flow)
            int speed = -10 - (int)((watts / 3000.0) * 90);
            return std::max(-100, speed);
          }
          return 0;  // No production

      # Battery - charging (inward) or discharging (outward)
      - entity_id: sensor.battery_power
        name: "Battery"
        icon: !lambda |-
          auto soc = value_or_default(attr(ha_attr_type::state_of_charge, ""), 50.0);
          if (soc > 80.0) return icon::battery;
          if (soc > 20.0) return icon::battery_50;
          return icon::battery_alert;
        color: !lambda |-
          auto soc = value_or_default(attr(ha_attr_type::state_of_charge, ""), 50.0);
          if (soc > 80.0) return color::green;
          if (soc > 50.0) return color::yellow;
          if (soc > 20.0) return color::orange;
          return color::red;
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 0) {
            // Discharging - positive speed (outward flow)
            int speed = 10 + (int)((watts / 2000.0) * 90);
            return std::min(100, speed);
          } else if (watts < 0) {
            // Charging - negative speed (inward flow)
            int speed = -10 + (int)((watts / 2000.0) * 90);
            return std::max(-100, speed);
          }
          return 0;  // No flow

      # Home consumption - always flows inward
      - entity_id: sensor.home_power
        name: "Home"
        icon: home_lightning_bolt
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 5000.0) return color::red;
          if (watts > 3000.0) return color::orange;
          if (watts > 1000.0) return color::yellow;
          return color::green;
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          // Always negative (inward flow) representing consumption
          int speed = -10 - (int)((watts / 5000.0) * 90);
          return std::max(-100, speed);

      # EV charger
      - entity_id: sensor.ev_charger_power
        name: "EV"
        icon: ev_station
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 5000.0) return 0x07FF;    // Cyan (fast charging)
          if (watts > 1000.0) return 0x07E0;    // Green
          if (watts > 0.0) return 0xFFE0;       // Yellow
          return 0x4208;                         // Dark gray
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 0) {
            // Charging - negative speed (inward flow)
            int speed = -10 - (int)((watts / 7000.0) * 90);
            return std::max(-100, speed);
          }
          return 0;  // Not charging

      # Hot water heater
      - entity_id: sensor.water_heater_power
        name: "Water"
        icon: water_boiler
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 2000.0) return 0xF800;    // Red (heating)
          if (watts > 100.0) return 0xFEA0;     // Orange
          return 0x4208;                         // Dark gray (off)
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 100) {
            // Heating - negative speed (inward flow)
            int speed = -20 - (int)((watts / 3000.0) * 80);
            return std::max(-100, speed);
          }
          return 0;  // Off

      # HVAC system
      - entity_id: sensor.hvac_power
        name: "HVAC"
        icon: !lambda |-
          auto mode = attr(ha_attr_type::hvac_mode, "");
          if (mode == "heat") return icon::fire;
          if (mode == "cool") return icon::snowflake;
          if (mode == "fan_only") return icon::fan;
          return icon::air_conditioner;
        color: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 2000.0) return color::red;
          if (watts > 1000.0) return color::orange;
          if (watts > 0.0) return color::yellow;
          return 0x4208;
        speed: !lambda |-
          auto watts = value_or_default(x, 0.0);
          if (watts > 50) {
            // Running - negative speed (inward flow)
            int speed = -15 - (int)((watts / 3000.0) * 85);
            return std::max(-100, speed);
          }
          return 0;  // Off

      # Daily energy consumption
      - entity_id: sensor.energy_daily
        name: "Today"
        icon: calendar_today
        color: 0x4A9F
        speed: 0  # Static display
```

---

## Security Dashboard

Comprehensive home security monitoring.

```yaml
cards:
  security:
    type: entities
    title: "Security"

    entities:
      # Alarm system
      - entity_id: alarm_control_panel.home
        name: "Alarm"
        icon: shield_home

      # Aggregate door status
      - entity_id: binary_sensor.front_door
        name: "Doors"
        depends_on:
          - binary_sensor.front_door
          - binary_sensor.back_door
          - binary_sensor.garage_door

        value: !lambda |-
          auto front = other_entity("binary_sensor.front_door");
          auto back = other_entity("binary_sensor.back_door");
          auto garage = other_entity("binary_sensor.garage_door");

          std::vector<std::string> open_doors;

          if (front != nullptr && front->get_state() == "on") {
            open_doors.push_back("Front");
          }
          if (back != nullptr && back->get_state() == "on") {
            open_doors.push_back("Back");
          }
          if (garage != nullptr && garage->get_state() == "on") {
            open_doors.push_back("Garage");
          }

          if (open_doors.empty()) {
            return std::string("All Closed");
          }

          return to_string(open_doors, ',') + " open";

        icon: !lambda |-
          auto front = other_entity("binary_sensor.front_door");
          auto back = other_entity("binary_sensor.back_door");
          auto garage = other_entity("binary_sensor.garage_door");

          bool any_open = false;
          if (front != nullptr && front->get_state() == "on") any_open = true;
          if (back != nullptr && back->get_state() == "on") any_open = true;
          if (garage != nullptr && garage->get_state() == "on") any_open = true;

          if (any_open) return icon::door_open;
          return icon::door_closed;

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

      # Camera status
      - entity_id: binary_sensor.camera_motion
        name: "Cameras"
        value: !lambda |-
          if (x == "on") return std::string("Motion Detected");
          return std::string("Clear");
        icon: video
        color: !lambda |-
          if (x == "on") return color::orange;
          return color::green;

      # Smoke detector
      - entity_id: binary_sensor.smoke_detector
        name: "Smoke"
        value: !lambda |-
          if (x == "on") return std::string("ALERT!");
          return std::string("OK");
        icon: !lambda |-
          if (x == "on") return icon::smoke_detector_alert;
          return icon::smoke_detector;
        color: !lambda |-
          if (x == "on") return color::red;
          return color::green;
```

---

## Guest Mode WiFi QR

Show guest WiFi credentials with QR code.

```yaml
cards:
  guest_wifi:
    type: qr
    title: "Guest WiFi"
    text: "WIFI:T:WPA;S:MyHome_Guest;P:WelcomeGuest2024!;;"

    entities:
      - entity_id: sensor.wifi_guest_ssid
        name: "Network"
        value: "MyHome_Guest"

      - entity_id: sensor.wifi_guest_password
        name: "Password"
        value: "WelcomeGuest2024!"
```

---

## Vacation Mode

Simplified interface when away from home.

```yaml
cards:
  vacation_screensaver:
    type: screensaver2
    time_id: homeassistant_time
    wake_target: vacation_status
    double_tap_to_unlock: true  # Extra security

    entities_column:
      - entity_id: sensor.indoor_temperature
        name: "Indoor"
        value: !lambda |-
          return x + "°C";
        icon: home_thermometer

      - entity_id: sensor.outdoor_temperature
        name: "Outdoor"
        value: !lambda |-
          return x + "°C";
        icon: thermometer

    entities_bottom:
      - entity_id: binary_sensor.front_door
        name: "Front"
        value: !lambda |-
          if (x == "on") return std::string("OPEN!");
          return std::string("Closed");
        icon: door
        color: !lambda |-
          if (x == "on") return color::red;
          return color::green;

      - entity_id: alarm_control_panel.home
        name: "Alarm"
        icon: shield_home

  vacation_status:
    type: entities
    title: "Status"

    entities:
      - entity_id: alarm_control_panel.home
        name: "Security"

      - entity_id: climate.home
        name: "Climate"
        value: !lambda |-
          auto temp = attr(ha_attr_type::current_temperature, "");
          if (!temp.empty()) return temp + "°C";
          return x;

      - entity_id: camera.front_door
        name: "Front Camera"

      - entity_id: script.check_home
        name: "Check Home"
        icon: shield_home
```

---

## Multi-Room Audio Control

```yaml
cards:
  audio:
    type: media
    title: "Whole Home Audio"
    entity_id: media_player.group_all

    entities:
      - entity_id: media_player.living_room
        name: "Living"
        icon: sofa

      - entity_id: media_player.kitchen
        name: "Kitchen"
        icon: silverware_fork_knife

      - entity_id: media_player.bedroom
        name: "Bedroom"
        icon: bed

      - entity_id: media_player.bathroom
        name: "Bath"
        icon: shower

      - entity_id: media_player.office
        name: "Office"
        icon: desk

      - entity_id: media_player.garage
        name: "Garage"
        icon: garage
```

---

## Weather Dashboard with Direct Updates

Display weather forecast data using `homeassistant.action` and direct screensaver updates. This approach avoids creating intermediate sensor entities and handles attribute subscription limitations.

```yaml
esphome:
  name: nspanel_weather
  on_boot:
    then:
      # Update weather on startup
      - delay: 10s
      - script.execute: weather_forecast_update

# Script to fetch and display weather forecast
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
                float wind_speed = forecast_data["wind_speed"].as<float>();
                float precipitation = forecast_data["precipitation"].as<float>();

                ESP_LOGD("weather", "Forecast: %s, temp %.1f-%.1f, wind %.1f km/h, precip %.1f mm",
                  condition.c_str(), temp_min, temp_max, wind_speed, precipitation);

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
                    ESP_LOGW("weather", "No icon found for condition '%s'", condition.c_str());
                    temp_item->set_icon_value(icon_t::weather_sunny);
                    temp_item->set_icon_color(color::rgb(255, 255, 0));
                  }
                }

                // Update wind speed (third item in entities_column)
                auto wind_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 2);
                if (wind_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f km/h", wind_speed);
                  wind_item->set_value(buf);

                  // Color gradient based on wind speed (green = calm, red = windy)
                  auto rgb_vec = hsv2rgb(max(20.f - wind_speed, 0.f)/30.f, 1.0, 0.8);
                  std::array<uint8_t, 3> rgb = {rgb_vec[0], rgb_vec[1], rgb_vec[2]};
                  wind_item->set_icon_color(rgb);
                }

                // Update precipitation (fourth item in entities_column)
                auto precip_item = id(nspanel)->get_screensaver_item(
                  screensaver_section::entities_column, 3);
                if (precip_item != nullptr) {
                  char buf[16];
                  snprintf(buf, sizeof(buf), "%.1f mm", precipitation);
                  precip_item->set_value(buf);

                  // Color based on precipitation amount
                  if (precipitation > 2.0) {
                    precip_item->set_icon_color(color::rgb(128, 0, 0));  // Red
                  } else {
                    precip_item->set_icon_color(color::rgb(0, 128, 128));  // Cyan
                  }
                }

                // Trigger screensaver update
                id(nspanel)->update_screensaver();

# Subscribe to weather entity state to trigger updates
sensor:
  - platform: homeassistant
    id: weather_home_state
    entity_id: weather.forecast_home
    on_value:
      then:
        - script.execute: weather_forecast_update

<<: !include nspanel-base.yaml

nspanel_lovelace:
  id: nspanel
  sleep_timeout: 30
  default_card: screensaver

  cards:
    screensaver:
      type: screensaver2
      time_id: homeassistant_time
      wake_target: home
      time_format: '%H:%M'
      date_format: '%d/%m'

      # Column entities (4 max) - icon + color + name + value
      entities_column:
        # Weather forecast - updated by script
        - entity_id: empty
          name: " "
          icon: weather-sunny
          value: " "

        # Outdoor temperature - normal HA entity
        - entity_id: sensor.outdoor_temperature
          name: " "
          icon: gate-arrow-right
          value: !lambda |-
            return x + "°C";

        # Wind speed - updated by script
        - entity_id: empty
          name: " "
          icon: weather-windy
          value: " "

        # Precipitation - updated by script
        - entity_id: empty
          name: " "
          icon: water
          value: " "

      # Bottom line entities (6 max)
      entities_bottom:
        - entity_id: light.living_room
          name: "Living"
          icon: sofa
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

        - entity_id: light.bedroom
          name: "Bedroom"
          icon: bed
          color: !lambda |-
            if (x == "on") return color::yellow;
            return color::dark_gray;

      # Under clock entities (5 max)
      entities_under_clock:
        - entity_id: binary_sensor.front_door
          icon: door
          color: !lambda |-
            if (x == "on") return color::red;
            return color::green;

    home:
      type: entities
      title: "Home"
      nav_left:
        entity_id: navigate.screensaver
      nav_right:
        entity_id: navigate.lights

      entities:
        - entity_id: climate.living_room
        - entity_id: cover.blinds
        - entity_id: lock.front_door
```

**Key Features:**

1. **Empty Entities**: Use `entity_id: empty` for weather items controlled by the script
2. **Automatic Updates**: Weather updates triggered when HA weather entity state changes
3. **Direct Manipulation**: Script directly updates screensaver items using `get_screensaver_item()`
4. **Color Gradients**: Dynamic colors based on values (wind speed, precipitation)
5. **Weather Icon Mapping**: Uses `WEATHER_ICON_MAP` to convert condition strings to icons
6. **Error Handling**: Logs warnings when conditions aren't found in the map

---

## Next Steps

- [Getting Started](01-getting-started.md) - Set up your first configuration
- [Configuration Reference](02-configuration-reference.md) - Complete options reference
- [Lambda Expressions](04-lambda-expressions.md) - Advanced dynamic behaviors
