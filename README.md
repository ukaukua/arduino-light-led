# Light-Sensing LED Controller (bare-metal C on Arduino Uno)

A small embedded project in which an Arduino Uno R3 (ATmega328P) turns its on-board LED on when it gets dark and off when it is bright. The firmware is written in plain C directly against the microcontroller's registers, without the Arduino IDE or the Arduino libraries. It is built with `avr-gcc` and `make` and flashed with `avrdude`.

I built it to learn how a microcontroller works at the register level, and to practise using AI tools in a way that teaches me something instead of just producing code.

## What it does

- Reads a light-dependent resistor (LDR) through the ADC.
- Turns the LED on in the dark and off in the light, using **hysteresis** (two thresholds) so the LED does not flicker when the light level is near the limit.
- Prints every ADC reading over UART so the thresholds can be calibrated with real data.

## Hardware

| Part | Notes |
|---|---|
| Arduino Uno R3 | ATmega328P, 16 MHz |
| LDR (photoresistor) | Light sensor |
| 10 kΩ resistor | Lower half of the voltage divider |
| Breadboard, jumper wires, USB cable | |

The LED is the Uno's on-board LED (`L`), connected to **D13 = PB5**, so no external LED is needed.

### Wiring

```
 5V ──[ LDR ]──┬──[ 10 kΩ ]── GND
               │
               └── A0 (PC0 / ADC0)
```

The LDR and the resistor form a voltage divider. In bright light the LDR's resistance drops and the voltage at A0 rises. In the dark the voltage falls.

## How it works

| Part | Implementation |
|---|---|
| **ADC** | Reference voltage AVcc (`REFS0`), channel A0 (`MUX3:0 = 0`), left-adjusted result (`ADLAR`) so the top 8 bits are read from `ADCH`. ADC clock = 16 MHz / 128 = 125 kHz, which is inside the 50–200 kHz range the datasheet requires for full resolution. |
| **Thresholds** | 8-bit reading (0–255). LED on when the reading is below 100, off when it is above 128. Between the two thresholds the LED keeps its previous state. Values were tuned experimentally from the UART output. |
| **LED** | `DDRB` sets PB5 as an output once at start-up. `PORTB` sets the pin level. |
| **UART** | USART0 in asynchronous mode at 9600 baud. The baud-rate register value is computed from `F_CPU` and `BAUD`: `UBRR = F_CPU / (16 × BAUD) − 1`. The sender waits for `UDRE0` (data register empty) before writing each byte to `UDR0`. Numbers are converted to ASCII digits by hand. Lines end with `\r\n`. |
| **Build** | A `Makefile` compiles each `.c` file to an object file, links them, creates the Intel HEX file and flashes it. Header dependencies are tracked automatically (`-MMD -MP`). |

## Project structure

```
.
├── main.c      # application logic: read sensor, control LED, print value
├── adc.c/.h    # ADC initialisation and single-conversion read
├── uart.c/.h   # USART0 transmit: char, string, number
├── config.h    # F_CPU, BAUD, pin and threshold definitions
├── Makefile
└── README.md
```

## Build and flash

Tested on Linux. Required tools:

```bash
sudo apt install gcc-avr avr-libc avrdude make
```

```bash
make                          # build main.hex
make size                     # show flash/RAM usage
make flash PORT=/dev/ttyACM0  # upload to the board
make clean
```


### Watching the output

```bash
screen /dev/ttyACM0 9600      # exit with Ctrl-A, then K
```

Close the terminal program before flashing, because it keeps the port busy.

Example output:

```
Analog to digital conversion result: 87
Analog to digital conversion result: 86
Analog to digital conversion result: 212
```

## Roadmap

Planned next steps, not yet implemented:

- Interrupt-driven ADC and a timer interrupt instead of polling and `_delay_ms`.
- Sleep modes between measurements, with measured current consumption.

## References

- [ATmega328P datasheet (DS40002061)](https://www.microchip.com/DS40002061)
- [AVR Libc user manual](https://avr-libc.nongnu.org/user-manual/modules.html)
- [Arduino Uno R3 datasheet and pinout](https://docs.arduino.cc/resources/datasheets/A000066-datasheet.pdf)
- [avrdude manual](https://dyn.manpages.debian.org/trixie/avrdude/avrdude.1)

## AI Use
- This README was produced by AI based on the notes and conversations about the project.
