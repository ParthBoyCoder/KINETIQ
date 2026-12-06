# KINETIQ

KINETIQ is an Arduino Nano-based experimental physics instrument for measuring
motion with two reflective infrared (IR) obstacle sensors used as optical
gates. Its firmware includes two experiment modes:

- **Friction:** estimates a moving object's speed at two points, acceleration,
  and kinetic friction coefficient.
- **Collision:** estimates two blocks' velocities before and after a collision,
  then reports momentum, kinetic energy, and coefficient of restitution.

The project contains three firmware revisions in `KINETIQ_V1`, `KINETIQ_V2`,
and `KINETIQ_V3`. V3 is the latest revision and is the recommended starting
point.

> **Experimental use:** Results depend on sensor alignment, calibration, track
> geometry, and the assumptions described below. Treat the configured
> dimensions and masses as provisional; validate measurements independently
> before using them as scientific results.

## Repository layout

```text
KINETIQ/
|-- KINETIQ_V1/
|   `-- KINETIQ/        Arduino sketch and supporting headers
|-- KINETIQ_V2/
|   `-- KINETIQ/        Arduino sketch and supporting headers
|-- KINETIQ_V3/
|   `-- KINETIQ/        Arduino sketch and supporting headers
|-- LICENSE
`-- README.md
```

Each version's `KINETIQ` folder is a complete Arduino sketch. The main sketch
is `KINETIQ.ino`; `Config.h`, `Sensors.h`, `Physics.h`, and `Display.h` provide
configuration, sensor acquisition, calculations, and OLED screens.

## Hardware

The firmware is configured for:

- Arduino Nano with ATmega328P
- Two digital-output IR obstacle sensor modules
- SSD1306 128 x 64 I2C OLED at address `0x3C`
- Momentary normally-open pushbutton for V2 and V3
- Breadboard, jumper wires, and a track/guide for the test objects

The supplied illustrated build guide describes a cardboard track and rail
construction. Its build document is separate from this firmware repository.
The sensor spacing and object dimensions in the firmware must match the
physical build you use.

The guide's example setup uses a cardboard channel with openings for the two
sensors, mounted so each sensor can detect an object passing through its gate.
Keep the track clear of loose glue, rough edges, and other obstructions that
could change the object's motion or interfere with the sensor readings.

### Wiring

| Component | Connection |
|---|---|
| Sensor A `OUT` | Nano D2 (interrupt input; first gate in friction mode) |
| Sensor B `OUT` | Nano D3 (interrupt input; second gate in friction mode) |
| Both sensor `VCC` | Nano 5V |
| Both sensor `GND` | Nano GND |
| OLED `SDA` | Nano A4 |
| OLED `SCL` | Nano A5 |
| OLED `GND` | Nano GND |
| OLED `VCC` | Nano supply appropriate for your display module |
| V2/V3 pushbutton | Between Nano D4 and GND |

The firmware enables `INPUT_PULLUP` for the IR inputs and button. The default
IR active level is `LOW`; check your particular modules and change
`SENSOR::ACTIVE_LEVEL` in that version's `Config.h` if needed. Confirm the
OLED module's supply requirements before connecting power.

For collision mode, put Gate A to the left and Gate B to the right of the
collision area. Each block must pass through its own gate on the way in and
again on its way back.

## Software and upload

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In the Arduino Library Manager, install:
   - **Adafruit GFX Library**
   - **Adafruit SSD1306**
3. Open the `KINETIQ.ino` file in the version you want to use, for example
   `KINETIQ_V3/KINETIQ/KINETIQ.ino`.
4. Select **Arduino Nano** and the correct serial port. Choose the processor
   and bootloader setting that matches your board; some Nano-compatible boards
   require **ATmega328P (Old Bootloader)**.
5. Compile and upload. Open Serial Monitor at **115200 baud** for status and
   measurements.

The OLED is optional at runtime. If it is not detected, firmware prints a
warning and continues to report through Serial Monitor.

## Using the firmware

### V1 controls

V1 has no physical mode button. Send one of these characters in Serial Monitor
at 115200 baud:

| Command | Action |
|---|---|
| `F` | Select friction mode |
| `C` | Select collision mode |
| `N` | Reset the current trial |
| `H` | Return to the home screen |

### V2 and V3 controls

Connect a normally-open momentary button between D4 and GND:

- **Short press and release:** cycle Home -> Friction -> Collision -> Home.
- **Hold for one second:** reset the current trial.

For these versions the serial monitor is **output-only**; use the button to
change modes and reset trials.

### Friction mode

Send one object through Gate A and then Gate B, travelling in the positive
direction (Gate B downhill from Gate A for an inclined track). The firmware
uses the beam-block duration at each gate to estimate speed, then calculates
acceleration and the kinetic friction coefficient.

The calculations use `v = effective length / blocked time`,
`a = (vB^2 - vA^2) / (2 * gate spacing)`, and
`mu_k = (g * sin(angle) - a) / (g * cos(angle))`.

### Collision mode

Each gate must record two passages:

1. Block 1 approaches the collision zone through Gate A, then returns through
   Gate A.
2. Block 2 approaches through Gate B, then returns through Gate B.

The sign convention is rightward-positive: Gate A's first and return passages
are positive and negative respectively; Gate B's first and return passages
are negative and positive respectively. The reported collision results are
only meaningful when the physical event sequence matches this convention.
The firmware reports momentum and kinetic energy before and after the
collision, their momentum difference and percentage error, and the coefficient
of restitution.

## Calibration and configuration

Edit the `Config.h` in the version you upload. The configuration units are
metres, kilograms, seconds, and degrees.

Important values include:

- `SENSOR::ACTIVE_LEVEL` and `SENSOR::MIN_BLOCK_US`: sensor polarity and
  minimum accepted beam-block duration.
- `FRICTION::OBJECT_LENGTH_A_M` and `OBJECT_LENGTH_B_M`: effective optical
  lengths used to convert blocked time to speed.
- `FRICTION::GATE_SPACING_M`: distance between the sensor beam centres.
- `FRICTION::ANGLE_DEG`: incline angle; zero is horizontal, positive means
  Gate B is downhill from Gate A.
- `COLLISION::BLOCK_1_LENGTH_M`, `BLOCK_2_LENGTH_M`, and block masses:
  dimensions and masses used in collision calculations.

The speed estimate is `effective length / beam-block time`. For reflective IR
modules, effective optical length may differ from the object's measured
physical length. Adjust and test each sensor so it detects the object
reliably, then calibrate the effective lengths against a known distance/time
or another trusted speed measurement. Also measure the beam-centre spacing,
object lengths, and masses rather than relying on example values.

V3's checked-in example values are provisional: 0.045 m object lengths,
0.120 m gate spacing, and 0.035 kg block masses. V1 and V2 use different
example values. Replace the values in the selected version's configuration
with measurements from your own setup.

Friction calculations assume sliding (not rolling), approximately constant
acceleration between gates, and the configured incline angle. Collision
calculations assume the sensor passage order and directions described above.
Sensor queue overflow is reported over Serial; repeat the trial if an overflow
warning appears.

## Version history

| Version | Main changes |
|---|---|
| **V1** | Serial-command mode selection and trial reset; no physical mode button. |
| **V2** | Adds a D4 pushbutton for mode selection and long-press trial reset; serial becomes output-only. |
| **V3** | Retains V2 controls and rejects calculated speeds above 100 m/s as invalid measurements. |

## License

This project is released under the MIT License. See [LICENSE](LICENSE).
