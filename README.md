# Smart Blind System

An ESP32-based automatic window blind that reads ambient light from a BH1750 sensor and moves a servo to a light-dependent position. The sketch applies a PID-style controller to move toward the calculated target angle.

## Hardware and wiring

- ESP32 development board
- BH1750 light sensor over I2C: SDA GPIO 21, SCL GPIO 22
- 270-degree servo signal: GPIO 18
- Power the servo from an appropriate external supply; connect grounds as required by your wiring. Do not draw servo motor current from an ESP32 GPIO.

## Arduino libraries

Install these libraries through Arduino IDE's Library Manager:

- BH1750
- ESP32Servo

Select your ESP32 board and serial port.

## Behavior

The sketch reads light levels in lux and selects a target angle: below 5 lux it targets 0 degrees (closed); from 5 through 200 lux it targets 270 degrees (open); between 200 and 1850 lux it gradually adjusts the target; at 1850 lux and above it targets 90 degrees. A PID calculation limits each servo movement step to 15 degrees. The angle ranges assume a servo configured for 270-degree travel.

## Upload and use

1. Open `blind_final.ino` in Arduino IDE.
2. Install the libraries listed above and check the wiring.
3. Upload to the ESP32.
4. Open Serial Monitor at 115200 baud to see lux, target angle, PID output, and servo position.

The PID gains, lux thresholds, pin assignments, and servo range are defined near the top of the sketch and can be tuned for your setup.


## Interpreting the control trace

`calculateTargetAngle()` converts lux to a target. The loop compares that target with the previous software command, clamps the integral to ±100 and the update to ±15, then writes the new command. The serial `Servo` field reports this commanded value. Physical travel above 180° needs verification against the installed servo library and actuator. The sketch reads no shaft-position sensor.
