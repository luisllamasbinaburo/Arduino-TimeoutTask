# Arduino TimeoutTask

Poll a condition for a bounded microsecond interval, then call a success or timeout handler.

![TimeoutTask — an Arduino library by Luis Llamas](docs/images/cover.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-TimeoutTask/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-TimeoutTask/actions/workflows/ci.yml)

TimeoutTask packages a short polling window into one call. It supports a reusable object and a static convenience function. Both use `micros()` and accept optional result callbacks.

**`Run()` blocks the caller while polling.** It does not schedule background work. Keep intervals and condition functions short when the rest of the application needs frequent servicing.

## Quick start

This complete sketch waits up to 10 milliseconds for an input to go low. On an Arduino Uno, connect digital pin 4 to GND to satisfy the condition. The built-in LED turns on when successful.

```cpp
#include <TimeoutTask.h>

#ifdef LED_BUILTIN
const int ledPin = LED_BUILTIN;
#else
const int ledPin = 2; // Generic ESP32: choose a suitable output for your board.
#endif

const int inputPin = 4;
bool pressed() { return digitalRead(inputPin) == LOW; }
void success() { digitalWrite(ledPin, HIGH); }
void timedOut() { digitalWrite(ledPin, LOW); }

void setup() {
  pinMode(inputPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  TimeoutTask::Run(10000UL, pressed, success, timedOut);
}

void loop() {}
```

## Input wiring

![GPIO 4 connected to GND with a jumper](docs/images/wiring.svg)

| Board | Input connection | Result LED |
| --- | --- | --- |
| Uno | Digital 4 to GND | Built-in LED, pin 13 |
| ESP8266 NodeMCU | GPIO4 (D2) to GND | Board-defined `LED_BUILTIN` |
| ESP32 | GPIO4 to GND | `LED_BUILTIN`, or configurable GPIO2 fallback |

Use the numeric GPIO number in the sketch. Some ESP boards have an active-low LED, so its visible state is inverted. Change `inputPin` if your board reserves GPIO4. Generate this illustration with `python tools/simulator/generate_wiring.py` from the repository root.

## How it works

![Success and timeout callbacks traced from the real library](docs/images/timeline.svg)

`Run()` records `micros()` and repeatedly checks elapsed time before evaluating the condition. The first true result ends polling and invokes the success callback. If the interval expires, it invokes the timeout callback. Unsigned subtraction tolerates one clock rollover.

A zero timeout calls the timeout callback without evaluating the condition. A null condition stays false. Either callback may be `nullptr`; no call is made for that result.

The interval bounds the polling loop, not a blocking condition or callback. A condition can finish after the deadline and still return success because the clock is checked before invoking it. Callbacks run synchronously and their time is outside the polling window. The clock must keep advancing: do not call this code with interrupts disabled if your core's `micros()` depends on interrupts.

## API reference

Include `TimeoutTask.h`. Conditions have signature `bool condition()` and callbacks have signature `void callback()`.

| API | Behavior |
| --- | --- |
| `TimeoutTask(unsigned long timeout, bool (*conditionFunc)(), void (*okCallback)(), void (*timeoutCallback)())` | Store an interval in microseconds and three function pointers |
| `void Run() const` | Poll using the stored configuration |
| `static void Run(unsigned long timeout, ConditionFunc conditionFunc, CallbackAction okCallback, CallbackAction timeoutCallback)` | Run directly without storing an object |

`ConditionFunc` and `CallbackAction` are private aliases in the class; supply matching free functions or non-capturing lambdas. The library itself does not allocate memory. Use timeouts much shorter than the `unsigned long` clock period (about 71.6 minutes for a 32-bit microsecond clock).

## Examples

| Example | Demonstrates | Hardware |
| --- | --- | --- |
| [TimeoutTask](examples/TimeoutTask/TimeoutTask.ino) | Reusable object, complete 10-byte packet | Serial Monitor, 115200 baud |
| [StaticTimeoutTask](examples/StaticTimeoutTask/StaticTimeoutTask.ino) | Static call with the same packet check | Serial Monitor, 115200 baud |
| [Watchdog](examples/Watchdog/Watchdog.ino) | Bounded input check and LED result | Built-in LED, pin 4 to GND |

The packet examples initialize Serial first and compare the available **byte count** against the buffer size. They wait only 50 ms after setup, so sending data later will time out; reset the board when testing. The Watchdog example demonstrates a software timeout in `setup()`; it is not an independent hardware watchdog.

## Installation

Download this repository as a ZIP and choose **Sketch > Include Library > Add .ZIP Library** in the Arduino IDE. Include the header shown in the quick start.

For PlatformIO, use the repository directly:

```ini
lib_deps = https://github.com/luisllamasbinaburo/Arduino-TimeoutTask.git
```

## Platforms

| Target | Requirements | Validation |
| --- | --- | --- |
| Arduino Uno / AVR | Arduino core, C++11 | CI compiles every example |
| ESP8266 NodeMCU | ESP8266 Arduino core | CI compiles every example |
| ESP32 | ESP32 Arduino core | CI compiles every example |
| Other Arduino boards | Standard Arduino time functions | Intended portable; verify on your board |

No third-party libraries are required. The Uno built-in LED and Serial Monitor are enough to try the examples. LED polarity can differ across boards. On cores without `LED_BUILTIN` (including generic ESP32), the LED examples use GPIO2 as a configurable fallback. Select a suitable output and attach an LED with a series resistor if your board has no built-in LED there.

## Tests and visualization

Native tests use a deterministic fake clock and compile the actual library sources. They cover timing boundaries, rollover and the regression cases fixed in 1.0.1.

```sh
cmake -S extras/test -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

See [the timeline simulator](tools/simulator/README.md) to regenerate the SVG from library execution. Hardware timing and electrical behavior still require a real board.

## License

[Apache-2.0](LICENSE), by [Luis Llamas](https://www.luisllamas.es/). See [CHANGELOG.md](CHANGELOG.md) for release changes.
