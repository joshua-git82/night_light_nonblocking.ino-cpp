// Non-blocking night light: Timer1 interrupt provides a 1 ms tick,
// loop() runs two tasks at different rates with no delay().

const int LDR_PIN       = A0;
const int LED_PIN       = 8;    // night-light LED
const int HEARTBEAT_PIN = 13;   // built-in LED

const int DARK_ON  = 300;       // LED on below this (darker)
const int DARK_OFF = 400;       // LED off above this (brighter)

const unsigned long SENSOR_MS    = 500;  // task A period
const unsigned long HEARTBEAT_MS = 250;  // task B period

volatile unsigned long ticks = 0;        // incremented every 1 ms by the ISR

bool nightLedOn = false;
bool heartbeatOn = false;
unsigned long lastSensor = 0;
unsigned long lastHeartbeat = 0;

// Runs every 1 ms. Kept as short as possible.
ISR(TIMER1_COMPA_vect) {
  ticks++;
}

// Safe read of a 32-bit value that the ISR also writes.
unsigned long nowMs() {
  noInterrupts();
  unsigned long t = ticks;
  interrupts();
  return t;
}

void setupTimer1() {
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = 249;                        // 16 MHz / 64 / (249+1) = 1000 Hz
  TCCR1B |= (1 << WGM12);              // CTC mode
  TCCR1B |= (1 << CS11) | (1 << CS10); // prescaler 64
  TIMSK1 |= (1 << OCIE1A);             // enable compare-match interrupt
  interrupts();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(HEARTBEAT_PIN, OUTPUT);
  Serial.begin(9600);
  setupTimer1();
}

void loop() {
  unsigned long now = nowMs();

  // Task A: read light sensor every 500 ms
  if (now - lastSensor >= SENSOR_MS) {
    lastSensor += SENSOR_MS;           // keeps the rate drift-free
    int value = analogRead(LDR_PIN);

    if (!nightLedOn && value < DARK_ON)  nightLedOn = true;
    if (nightLedOn  && value > DARK_OFF) nightLedOn = false;
    digitalWrite(LED_PIN, nightLedOn ? HIGH : LOW);

    Serial.print("LDR: ");
    Serial.print(value);
    Serial.print("  LED: ");
    Serial.println(nightLedOn ? "ON" : "OFF");
  }

  // Task B: toggle heartbeat LED every 250 ms
  if (now - lastHeartbeat >= HEARTBEAT_MS) {
    lastHeartbeat += HEARTBEAT_MS;
    heartbeatOn = !heartbeatOn;
    digitalWrite(HEARTBEAT_PIN, heartbeatOn ? HIGH : LOW);
  }
}
