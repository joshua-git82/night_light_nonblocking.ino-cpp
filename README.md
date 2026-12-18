# Non-Blocking Night Light (Level 2)

Rewrite of the Level 1 night light so nothing blocks. A hardware timer
interrupt gives a 1 ms tick, and two tasks run at different rates:

| Task | Rate | What it does |
|---|---|---|
| Sensor + night light | every 500 ms | reads the LDR, switches the LED |
| Heartbeat | every 250 ms | blinks the built-in LED on pin 13 |

## Wiring
![Wiring diagram](docs/wiring.png)

Same circuit as Level 1: photoresistor from 5V to A0, 10 kΩ from A0 to
GND, D8 through a 220 Ω resistor to the LED, LED cathode to GND.
Heartbeat uses the built-in LED on pin 13.

Circuit link: <paste your Tinkercad share link here>

## How to run
1. Open the Tinkercad link and click **Start Simulation**.
2. Watch the built-in LED blink steadily.
3. Move the light slider: the night-light LED reacts while the
   heartbeat keeps blinking.
4. Open the Serial Monitor for live readings.

## Why non-blocking
`delay(500)` freezes the whole program: the heartbeat would stop and
the board could not react to anything for half a second. Here `loop()`
never waits, so both tasks stay on time.

## Decisions
- **Timer1 CTC interrupt at 1 ms:** a steady hardware time base that
  does not depend on loop speed.
- **Tiny ISR:** it only increments a counter, so it never delays the
  main code.
- **`volatile` and atomic read:** `ticks` is shared with the ISR, and
  the 8-bit AVR reads a 32-bit value in several steps, so interrupts
  are paused briefly while copying it.
- **`last += period`:** keeps each task's rate drift-free.
- **Two rates (500 ms and 250 ms):** shows tasks running independently.
