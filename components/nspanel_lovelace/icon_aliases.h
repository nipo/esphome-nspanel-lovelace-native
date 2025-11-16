#pragma once

#include "types.h"

namespace esphome {
namespace nspanel_lovelace {

// Icon namespace for lambda icon expressions
// This provides convenient aliases to icon_t constants
namespace icon {
  // Common icons
  static constexpr const icon_char_t* account = icon_t::account;
  static constexpr const icon_char_t* air_humidifier = icon_t::air_humidifier;
  static constexpr const icon_char_t* alert_circle = icon_t::alert_circle;
  static constexpr const icon_char_t* alert_circle_outline = icon_t::alert_circle_outline;
  static constexpr const icon_char_t* arrow_bottom_left = icon_t::arrow_bottom_left;
  static constexpr const icon_char_t* arrow_collapse_horizontal = icon_t::arrow_collapse_horizontal;
  static constexpr const icon_char_t* arrow_down = icon_t::arrow_down;
  static constexpr const icon_char_t* arrow_expand_horizontal = icon_t::arrow_expand_horizontal;
  static constexpr const icon_char_t* arrow_left_bold = icon_t::arrow_left_bold;
  static constexpr const icon_char_t* arrow_right_bold = icon_t::arrow_right_bold;
  static constexpr const icon_char_t* arrow_top_right = icon_t::arrow_top_right;
  static constexpr const icon_char_t* arrow_up = icon_t::arrow_up;
  static constexpr const icon_char_t* arrow_up_bold = icon_t::arrow_up_bold;
  static constexpr const icon_char_t* battery = icon_t::battery;
  static constexpr const icon_char_t* battery_charging = icon_t::battery_charging;
  static constexpr const icon_char_t* battery_outline = icon_t::battery_outline;
  static constexpr const icon_char_t* bell_ring = icon_t::bell_ring;
  static constexpr const icon_char_t* blinds = icon_t::blinds;
  static constexpr const icon_char_t* blinds_open = icon_t::blinds_open;
  static constexpr const icon_char_t* brightness_5 = icon_t::brightness_5;
  static constexpr const icon_char_t* brightness_7 = icon_t::brightness_7;
  static constexpr const icon_char_t* calendar = icon_t::calendar;
  static constexpr const icon_char_t* calendar_clock = icon_t::calendar_clock;
  static constexpr const icon_char_t* calendar_sync = icon_t::calendar_sync;
  static constexpr const icon_char_t* car = icon_t::car;
  static constexpr const icon_char_t* car_back = icon_t::car_back;
  static constexpr const icon_char_t* cash = icon_t::cash;
  static constexpr const icon_char_t* chart_bell_curve = icon_t::chart_bell_curve;
  static constexpr const icon_char_t* check_circle = icon_t::check_circle;
  static constexpr const icon_char_t* check_network_outline = icon_t::check_network_outline;
  static constexpr const icon_char_t* checkbox_blank_circle = icon_t::checkbox_blank_circle;
  static constexpr const icon_char_t* checkbox_marked_circle = icon_t::checkbox_marked_circle;
  static constexpr const icon_char_t* circle_slice_8 = icon_t::circle_slice_8;
  static constexpr const icon_char_t* close_network_outline = icon_t::close_network_outline;
  static constexpr const icon_char_t* crop_portrait = icon_t::crop_portrait;
  static constexpr const icon_char_t* cursor_text = icon_t::cursor_text;
  static constexpr const icon_char_t* curtains = icon_t::curtains;
  static constexpr const icon_char_t* curtains_closed = icon_t::curtains_closed;
  static constexpr const icon_char_t* door_closed = icon_t::door_closed;
  static constexpr const icon_char_t* door_open = icon_t::door_open;
  static constexpr const icon_char_t* fan = icon_t::fan;
  static constexpr const icon_char_t* fire = icon_t::fire;
  static constexpr const icon_char_t* flash = icon_t::flash;
  static constexpr const icon_char_t* format_color_text = icon_t::format_color_text;
  static constexpr const icon_char_t* garage = icon_t::garage;
  static constexpr const icon_char_t* garage_open = icon_t::garage_open;
  static constexpr const icon_char_t* gas_cylinder = icon_t::gas_cylinder;
  static constexpr const icon_char_t* gate = icon_t::gate;
  static constexpr const icon_char_t* gate_open = icon_t::gate_open;
  static constexpr const icon_char_t* gauge = icon_t::gauge;
  static constexpr const icon_char_t* gesture_tap_button = icon_t::gesture_tap_button;
  static constexpr const icon_char_t* help_circle_outline = icon_t::help_circle_outline;
  static constexpr const icon_char_t* home = icon_t::home;
  static constexpr const icon_char_t* home_outline = icon_t::home_outline;
  static constexpr const icon_char_t* human_handsdown = icon_t::human_handsdown;
  static constexpr const icon_char_t* light_switch = icon_t::light_switch;
  static constexpr const icon_char_t* lightbulb = icon_t::lightbulb;
  static constexpr const icon_char_t* link_box_outline = icon_t::link_box_outline;
  static constexpr const icon_char_t* lock = icon_t::lock;
  static constexpr const icon_char_t* lock_open = icon_t::lock_open;
  static constexpr const icon_char_t* motion_sensor = icon_t::motion_sensor;
  static constexpr const icon_char_t* motion_sensor_off = icon_t::motion_sensor_off;
  static constexpr const icon_char_t* movie = icon_t::movie;
  static constexpr const icon_char_t* music = icon_t::music;
  static constexpr const icon_char_t* music_note = icon_t::music_note;
  static constexpr const icon_char_t* music_note_off = icon_t::music_note_off;
  static constexpr const icon_char_t* open_in_app = icon_t::open_in_app;
  static constexpr const icon_char_t* package = icon_t::package;
  static constexpr const icon_char_t* package_up = icon_t::package_up;
  static constexpr const icon_char_t* palette = icon_t::palette;
  static constexpr const icon_char_t* pause = icon_t::pause;
  static constexpr const icon_char_t* play = icon_t::play;
  static constexpr const icon_char_t* playlist_music = icon_t::playlist_music;
  static constexpr const icon_char_t* playlist_play = icon_t::playlist_play;
  static constexpr const icon_char_t* playlist_star = icon_t::playlist_star;
  static constexpr const icon_char_t* power = icon_t::power;
  static constexpr const icon_char_t* power_plug = icon_t::power_plug;
  static constexpr const icon_char_t* power_plug_off = icon_t::power_plug_off;
  static constexpr const icon_char_t* progress_alert = icon_t::progress_alert;
  static constexpr const icon_char_t* radiobox_blank = icon_t::radiobox_blank;
  static constexpr const icon_char_t* ray_vertex = icon_t::ray_vertex;
  static constexpr const icon_char_t* robot = icon_t::robot;
  static constexpr const icon_char_t* robot_vacuum = icon_t::robot_vacuum;
  static constexpr const icon_char_t* script_text = icon_t::script_text;
  static constexpr const icon_char_t* shield = icon_t::shield;
  static constexpr const icon_char_t* shield_airplane = icon_t::shield_airplane;
  static constexpr const icon_char_t* shield_home = icon_t::shield_home;
  static constexpr const icon_char_t* shield_lock = icon_t::shield_lock;
  static constexpr const icon_char_t* shield_moon = icon_t::shield_moon;
  static constexpr const icon_char_t* shield_off = icon_t::shield_off;
  static constexpr const icon_char_t* shuffle = icon_t::shuffle;
  static constexpr const icon_char_t* shuffle_disable = icon_t::shuffle_disable;
  static constexpr const icon_char_t* signal = icon_t::signal;
  static constexpr const icon_char_t* smog = icon_t::smog;
  static constexpr const icon_char_t* smoke_detector = icon_t::smoke_detector;
  static constexpr const icon_char_t* smoke_detector_alert = icon_t::smoke_detector_alert;
  static constexpr const icon_char_t* smoke_detector_variant = icon_t::smoke_detector_variant;
  static constexpr const icon_char_t* smoke_detector_variant_alert = icon_t::smoke_detector_variant_alert;
  static constexpr const icon_char_t* snowflake = icon_t::snowflake;
  static constexpr const icon_char_t* speaker_off = icon_t::speaker_off;
  static constexpr const icon_char_t* square = icon_t::square;
  static constexpr const icon_char_t* square_outline = icon_t::square_outline;
  static constexpr const icon_char_t* stop = icon_t::stop;
  static constexpr const icon_char_t* temperature_celsius = icon_t::temperature_celsius;
  static constexpr const icon_char_t* temperature_fahrenheit = icon_t::temperature_fahrenheit;
  static constexpr const icon_char_t* thermometer = icon_t::thermometer;
  static constexpr const icon_char_t* timer = icon_t::timer;
  static constexpr const icon_char_t* timer_outline = icon_t::timer_outline;
  static constexpr const icon_char_t* vibrate = icon_t::vibrate;
  static constexpr const icon_char_t* video = icon_t::video;
  static constexpr const icon_char_t* water = icon_t::water;
  static constexpr const icon_char_t* water_off = icon_t::water_off;
  static constexpr const icon_char_t* water_percent = icon_t::water_percent;
  static constexpr const icon_char_t* weather_cloudy = icon_t::weather_cloudy;
  static constexpr const icon_char_t* weather_fog = icon_t::weather_fog;
  static constexpr const icon_char_t* weather_hail = icon_t::weather_hail;
  static constexpr const icon_char_t* weather_lightning = icon_t::weather_lightning;
  static constexpr const icon_char_t* weather_lightning_rainy = icon_t::weather_lightning_rainy;
  static constexpr const icon_char_t* weather_night = icon_t::weather_night;
  static constexpr const icon_char_t* weather_partly_cloudy = icon_t::weather_partly_cloudy;
  static constexpr const icon_char_t* weather_partly_snowy_rainy = icon_t::weather_partly_snowy_rainy;
  static constexpr const icon_char_t* weather_pouring = icon_t::weather_pouring;
  static constexpr const icon_char_t* weather_rainy = icon_t::weather_rainy;
  static constexpr const icon_char_t* weather_snowy = icon_t::weather_snowy;
  static constexpr const icon_char_t* weather_sunny = icon_t::weather_sunny;
  static constexpr const icon_char_t* weather_sunset_down = icon_t::weather_sunset_down;
  static constexpr const icon_char_t* weather_sunset_up = icon_t::weather_sunset_up;
  static constexpr const icon_char_t* weather_windy = icon_t::weather_windy;
  static constexpr const icon_char_t* weather_windy_variant = icon_t::weather_windy_variant;
  static constexpr const icon_char_t* window_closed = icon_t::window_closed;
  static constexpr const icon_char_t* window_open = icon_t::window_open;
  static constexpr const icon_char_t* window_shutter = icon_t::window_shutter;
  static constexpr const icon_char_t* window_shutter_open = icon_t::window_shutter_open;

  static constexpr const icon_char_t* none = icon_t::none;

  // Additional commonly used icon aliases (based on icon map searches in types.h)
  // These may not exist in icon_t but are commonly referenced
}

} // namespace nspanel_lovelace
} // namespace esphome
