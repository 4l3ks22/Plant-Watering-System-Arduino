# Automatic plant watering system

An Arduino controller that waters a plant when the soil is dry. It also measures how much water is left in the tank, stops the pump when the tank is empty and shows the status on a small display.

Built by [Alexander Kuba](https://github.com/4l3ks22) and Alin Gusanu as a specialization project in the Computer Science master's programme at Roskilde University, spring 2026.

## How it works

Every two seconds, the controller:

1. Reads the soil moisture.
2. Measures the distance to the water surface with an ultrasonic sensor. It measures twice and uses the average for a steadier value.
3. Turns the pump on if the soil is dry and there is water in the tank. Otherwise it turns the pump off.
4. Updates the display with the soil moisture and water level, and asks for a refill if the tank is empty.

If the distance sensor gives no valid reading, the pump stays off.

## Hardware

| Part | Connected to |
| --- | --- |
| Arduino Uno | |
| Soil moisture sensor | A2 |
| Ultrasonic distance sensor, trigger | 9 |
| Ultrasonic distance sensor, echo | 10 |
| Relay for the water pump | 12 (on when the pin is low) |
| SSD1306 OLED display, 128 x 64 | I2C (SDA and SCL) |

## Run it

The project uses [PlatformIO](https://platformio.org/), which also installs the display library (U8g2).

```bash
pio run --target upload
pio device monitor
```

You can also open the folder in VS Code with the PlatformIO extension and press Upload. The serial monitor runs at 9600 baud and prints the raw moisture and distance values.

## Adjust it to your plant and tank

The limits at the top of `src/main.cpp` fit our sensor, plant and tank, so expect to change them:

| Setting | Value | Meaning |
| --- | --- | --- |
| `wetThreshold` | 350 | Water the plant when the moisture reading is above this. A higher reading means drier soil. |
| `emptyWaterLevel` | 7.8 cm | The tank counts as empty at this distance or more |
| `lowWaterLevel` | 6.5 cm | Low water |
| `mediumWaterLevel` | 5.0 cm | Medium water |
| `checkInterval` | 2000 ms | Time between measurements |

To find your own values, open the serial monitor and note the readings for dry soil, wet soil, a full tank and an empty tank.
