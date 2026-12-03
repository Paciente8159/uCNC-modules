# About joystick_v2 for µCNC

This module adds support for using an analog joystick for jogging input. Supports a
maximum of 6 analog inputs. This module can also be configured for virtual input (i.e. input from another module).
Based on joystick module from Patryk Mierzyński

## Changelog

### 2026-12-03

- fixed joystick dead zone that was only applied when it was disabled and that did not rescale the input outside of the dead zone
- fixed multi axis jog distance expression that prevented the module from building with `JOYSTICK_ALLOW_MULTI_AXIS_JOG` enabled
- fixed wrong preprocessor guards of the mapped axis cases for inputs 3, 4 and 5
- added missing `stdbool` include
- documentation updated to match the module default configuration

### 2025-05-23

- Initial release

