# Electronics

Hands-on Arduino and ESP32 projects, from blinking a single LED to combining motion, temperature and display modules in one build. Each folder covers one idea and pairs the sketch with a [Wokwi](https://wokwi.com) circuit, so you can run almost everything in a browser without buying hardware.

![Stepper motor controlled by a joystick and potentiometer, simulated in Wokwi](<Joystick and Potentiometer to Control DC or Stepper Motor Speed and Direction/Design.png>)

**54 project folders** · **Arduino Uno, Arduino Nano and ESP32** · **C/C++ (Arduino)** · **MIT licensed**

## Contents

- [Quick start](#quick-start)
- [Featured projects](#featured-projects)
- [All projects](#all-projects)
- [Libraries](#libraries)
- [What's in a folder](#whats-in-a-folder)
- [Good to know](#good-to-know)
- [Credits](#credits)
- [License](#license)

## Quick start

### In the browser (no hardware)

1. Create a new project on [wokwi.com](https://wokwi.com) for the board the project uses: Uno, Nano or ESP32.
2. Copy the folder's `.ino` code into the sketch tab and its `diagram.json` into the diagram tab.
3. If the folder has a `libraries.txt`, add those libraries in the Library Manager tab.
4. If the diagram uses custom chips, add the matching `*.chip.c` and `*.chip.json` files with the same names.
5. If the folder has `dht.h` and `dht.cpp`, add those too.
6. Start the simulation.

### On a real board

```bash
git clone https://github.com/Haseebi-khan/Electronics.git
```

1. Open the project's `.ino` file in the Arduino IDE. If it offers to move the sketch into a folder of the same name, accept, then copy any `.h` and `.cpp` files in beside it.
2. Install the [libraries](#libraries) the project needs.
3. Wire the circuit using `diagram.json` or the design image.
4. Select your board and port, then upload.
5. For projects that print output, open the Serial Monitor at the baud rate set in `Serial.begin()`. Most use 9600; some use 115200.

## Featured projects

| Project | What it does |
|---|---|
| [Vibration and environment monitor](<Vibration Sensor>) | Shows acceleration, temperature, humidity, vibration and motion status on an OLED, using an MPU6050, DHT22 and PIR sensor |
| [MPU6050 motion analysis](<MPU6050 Advanced Sensor Data Acquisition & Motion Analysis>) | Calculates roll, pitch and total acceleration, and flags significant motion and possible free fall |
| [BMP280 weather display](<Barometric Pressure Sensors BMP280>) | Shows temperature, pressure and approximate altitude on an OLED |
| [Joystick and potentiometer motor control](<Joystick and Potentiometer to Control DC or Stepper Motor Speed and Direction>) | Sets stepper speed from the average of two analog inputs |
| [Battery and power supply simulation](<battery-power-supply>) | Models a 9V battery feeding an MB102 breadboard supply, with a low-battery warning. Has its own README |

![Vibration monitor circuit with OLED, MPU6050, PIR and DHT22](<Vibration Sensor/Design.png>)

## All projects

The groups run roughly from beginner to advanced. Projects use an Arduino Uno unless marked otherwise.

### 1. LEDs and digital output

| Project | What it covers |
|---|---|
| [LED blinking](1_LED_Blinking.ino) | First sketch: `digitalWrite()` and `delay()` |
| [Multiple LEDs](3_LED_Blub) | Blink patterns, SOS in Morse code and binary counting |
| [Analog output](Analog) | Setting LED brightness with `analogWrite()` |
| [RGB LEDs](<Understanding RGB LEDs>) | Choosing a colour by typing its name |
| [Mixing colours](<Mixing Primary Colors with an RGB LEDs>) | Combining red, green and blue |

### 2. Serial communication and programming basics

| Project | What it covers |
|---|---|
| [Serial print](<Serial Port and Print Commands>) | Printing text, variables and a calculated circle area |
| [Reading numbers](<Reading Num from the Serial Monitor>) | Blinking an LED the number of times you enter |
| [Reading strings](<Reading String from the Serial Monitor>) | Text input, and choosing an LED by colour |
| [If statements](<If Statements>) | Switching an LED at voltage thresholds |
| [For loops](<For Loops>) | Repeating blinks and counting |
| [While loops](<While Loop>) | Repeating while a condition holds |
| [Plotting functions](<Plotting Sine, Cosine and Parabolla>) *(Nano)* | Sine, cosine and parabola data for the Serial Plotter |

### 3. Analog input

| Project | What it covers |
|---|---|
| [Analog reading](AnalogReading) | Converting `analogRead()` values to volts |
| [Potentiometers](<Understanding Potentiometers>) | Reading a variable voltage |
| [Dimmable LED](<Dimmable LED Project>) | Potentiometer-controlled brightness |
| [Photoresistors](<Photoresistors and Photo Detectors>) | Switching LEDs by light level |
| [Joysticks](Joysticks) | Reading the X axis, Y axis and switch |

### 4. Buttons, switches and sound

| Project | What it covers |
|---|---|
| [Simple pushbutton](<Simplest Way to Use a Pushbutton Switch>) | Using the internal pull-up resistor |
| [Pull-up and pull-down resistors](<Pushbuttons and Pull Up and Pull Down Resistors>) | Getting stable button readings |
| [Toggle switch](<Pushbutton as a Toggle Switch>) | Detecting a state change to latch an LED |
| [Button dimmer](<Push Buttons to Create Dimmable LED>) | Brightness up and down, with a beep at the limits |
| [Tilt switch](<Use Tilt Switches>) | Showing tilt state on two LEDs |
| [Buzzer](<Active Buzzers to Add Sound>) | Sounding a tone when a typed number is above 10 |
| [Buzzer with potentiometer](<Active Buzzers to Add Sound with Potentiometer>) | Sounding a tone above an analog threshold |
| [Buzzer with photoresistor](<Photoresistors with Buzzer>) | Changing the beep rate with light |

### 5. Binary, hexadecimal and shift registers

| Project | What it covers |
|---|---|
| [Number systems](<Hexadecimal Numbers in MicroControllers>) | Counting in decimal, binary and hexadecimal |
| [74HC595 shift register](<Serial to Parallel Shift Register (74HC595)>) | Driving 8 LEDs from 3 pins |
| [Logical shifts](<Logical Shift Left and Logical Shift Right with the 74HC595>) | Shifting bits by multiplying and dividing by 2 |
| [Bit flipper](<Binary and Hexadecimal Bit Flipper>) | Inverting a byte with `~` |

### 6. Servos and motors

| Project | What it covers |
|---|---|
| [Servo basics](Servos) | Moving between 0° and 180° |
| [Servo with photoresistor](<Servos with Photoresistor>) | Mapping light level to an angle |
| [Two servos with a joystick](<Servos with a Joystick>) | Two-axis control, with a buzzer on the joystick switch |
| [DC motor control](<How to Control DC Motors>) | Speed and direction signals, shown on LEDs in the simulation |
| [Stepper motor on 9V](<How to Use a Arduino Stepper Motor 9v Battery>) | Driving a stepper through a ULN2003, with a direction button |
| [Stepper revolutions](<Stepper Motor PerRevolution>) | One full turn each way |
| [Motor with pushbuttons](<Controlling DC Motor Speed and Direction with Pushbuttons>) | Stepper speed up, speed down and direction |
| [Motor with joystick](<Joystick to Control DC Motor Speed and Direction>) | Analog stepper speed control |
| [Motor with joystick and potentiometer](<Joystick and Potentiometer to Control DC or Stepper Motor Speed and Direction>) | Combining two speed inputs |

### 7. LCD displays

| Project | What it covers |
|---|---|
| [LCD1602 basics](<Connecting and Using an LCD Display>) | Printing text on a 16×2 display |
| [Simple calculator](<Build a Simple Calculator with LCD Display>) | Add, subtract, multiply or divide two preset numbers with four buttons |
| [Temperature and humidity display](<DHT11 Temperature and Humidity Sensor with LCD Display>) *(Nano)* | Live DHT readings on the LCD |

### 8. Sensors and modules

| Project | What it covers |
|---|---|
| [HC-SR04 basics](<Connecting the HC-SR04 Sensor>) *(Nano)* | Ultrasonic distance in cm and inches |
| [HC-SR04 calculation and graph](<Measuring Distance in inches With HC-SR04 Ultrasonic Sensor>) *(Nano)* | Working out distance from the speed of sound |
| [VL53L0X distance sensor](<Distance sensor VL53L0X>) | Laser distance, with an LED for objects closer than 1 m |
| [DHT temperature and humidity](<Using the DHT11 Temperature and Humidity Sensor>) *(Nano)* | Readings in °C and °F |
| [BMP280 pressure sensor](<Barometric Pressure Sensors BMP280>) | Temperature, pressure and altitude over SPI |
| [PIR motion sensor](<Using Passive Infrared (PIR) motion sensor.>) *(Nano)* | Turning on an LED when motion is detected |
| [MQ2 gas sensor](<Using and Understand MQ2 Gas Sensor module>) *(Nano)* | Smoke detection from the digital output |
| [Infrared remote](<Using and Creating Useful Commands  from the Infrared (IR) Remote>) *(Nano)* | Decoding remote buttons into the numbers 0–9 |
| [MPU6050 basics](<Using and Understanding MPU6050 Sensor>) *(Nano)* | Reading 3-axis acceleration |
| [MPU6050 motion analysis](<MPU6050 Advanced Sensor Data Acquisition & Motion Analysis>) *(Nano)* | Orientation, motion and free-fall detection |
| [NEO-6M GPS](<Neo6m - GPS with ESP32>) *(ESP32)* | Location, altitude, speed, date and time |
| [Vibration and environment monitor](<Vibration Sensor>) | Several sensors combined on an OLED |

### 9. Custom power supply chips

| Project | What it covers |
|---|---|
| [First chip tests](<Testing power suply and 9v battery custom chips>) | Trying out the custom battery and power supply chips |
| [Battery and MB102 supply](<battery-power-supply>) | The full version, with wiring, simulation and real-hardware notes |

## Libraries

Install these from the Arduino IDE's Library Manager when a project needs them.

| Library | Used for |
|---|---|
| LiquidCrystal | LCD1602 displays |
| Servo | Servo motors |
| Stepper | Stepper motors |
| IRremote | Infrared remote, MPU6050 basics |
| Adafruit MPU6050 and Adafruit Unified Sensor | MPU6050 projects |
| Adafruit BMP280 Library and U8glib | BMP280 display |
| Adafruit SSD1306, Adafruit GFX Library and DHT sensor library | Vibration monitor |
| VL53L0X (Pololu) | Laser distance sensor |
| TinyGPSPlus | GPS |

`Wire` and `SPI` come with the board packages. DHTlib is already included in the two DHT11 folders.

## What's in a folder

Not every folder has every file.

| File | Purpose |
|---|---|
| `*.ino` | Arduino sketch |
| `diagram.json` | Wokwi circuit |
| `libraries.txt` | Libraries for Wokwi |
| `*.chip.c`, `*.chip.json` | Custom Wokwi chip code and controls |
| `*.png`, `*.jpeg` | Circuit images, output, notes and calculations |

## Good to know

- **Folders with more than one sketch:** `sketch2.ino` and similar files are separate programs. Run one at a time, because the Arduino IDE tries to combine all `.ino` files in a folder.
- **DHT11 and DHT22:** the two DHT11 folders simulate a DHT22 and call `read22()`. For a real DHT11, change this to `read11()`.
- **"DC motor" folders:** the pushbutton and joystick versions drive a stepper motor through a ULN2003.
- **Real motors:** don't power a motor directly from an Arduino pin. Use a suitable driver and an external supply with a shared ground.
- **Gas sensor:** the MQ2 project is for learning and isn't a safety alarm.

## Credits

- [DHTlib](https://github.com/RobTillaart/DHTlib) by Rob Tillaart (MIT), included in the DHT11 folders
- [Wokwi](https://wokwi.com), used for the circuit simulations
- NEO-6M custom chip based on work by Uri Shaked and Chiranjiv Nagarajan

## License

Released under the [MIT License](LICENSE). Included third-party files keep their own licenses.

---

Built by [@Haseebi-khan](https://github.com/Haseebi-khan). If this helped you learn something, consider giving the repo a star.
