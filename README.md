# ESPHome Native Component for NSPanel

This project is designed to utilise the UI provided by
[NSPanel Lovelace UI](https://github.com/joBr99/nspanel-lovelace-ui),
but use a native [ESPHome](https://github.com/esphome/esphome)
component for the backend. Core goals for the project are to:

- Reduce bandwidth consumption - by utilising the efficient TCP
  communication implemented by ESPHome.
- Remove the need for an MQTT broker and make the device able to
  function on a minimal level during network outages.
- Make the screen more responsive by having the ESP32 do some of the
  heavy lifting.

A special thanks goes to these great projects for making this possible:
- [NSPanel Lovelace UI](https://github.com/joBr99/nspanel-lovelace-ui)
- [ESPHome NSPanel Lovelace UI](https://github.com/sairon/esphome-nspanel-lovelace-ui)
- [ESPHome](https://github.com/esphome/esphome)
- [Previous work on this repo's upstream](https://github.com/olicooper/esphome-nspanel-lovelace-native)
- [Anthropic's Claude](https://claude.ai) So nice to edit intricated
  code like esphome components

See [Documentation](doc/README.md) for in-depth installation and usage
instructions.

# License

Code in this repository is licensed under the GPLv3
license. Third-party code used in this project have their own license
terms. Please see [the license document](LICENSE) for more
information.
