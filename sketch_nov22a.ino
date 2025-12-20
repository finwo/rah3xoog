#define BAUD 9600

#define PRESCALER_1    1
#define PRESCALER_8    2
#define PRESCALER_64   3
#define PRESCALER_256  4
#define PRESCALER_1024 5

uint32_t total_time = 0;
uint32_t total_loops = 0;

#ifndef cbi
#define cbi(sfr, bit) (_SFR_BYTE(sfr) &= ~_BV(bit))
#endif
#ifndef sbi
#define sbi(sfr, bit) (_SFR_BYTE(sfr) |= _BV(bit))
#endif

void setup() {

  // Debug connection
  Serial.begin(9600);

  // Disable arduino-native time tracking which uses timer 0, we're doing that ourselves
  #if defined(TIMSK) && defined(TOIE0)
    cbi(TIMSK, TOIE0);
  #elif defined(TIMSK0) && defined(TOIE0)
    cbi(TIMSK0, TOIE0);
  #endif

  // Initialize timer1 to track cpu cycles
  TCCR1A = 0;           // (normal)(normal)
  TCCR1B = PRESCALER_1; // (no isr)(1x prescaler)
  TCCR1C = 0;           // (no force)
  TIMSK1 = 0;           // (no interrupts)
  TCNT1  = 0;           // Start counting from here
}

void loop() {
  // Keep track of time
  cli(); // Disable interrupts during this counter manipulation
  uint16_t elapsed_time = TCNT1;
  TCNT1 = 1; // 1, because read + reset takes a cycle
  sei(); // Resume interrupts;

  // Debug, testing cpu speed
  total_time  += elapsed_time;
  total_loops += 1;
  if (total_time >= F_CPU) {
    total_time -= F_CPU;
    Serial.print("Loops during time slot: ");
    Serial.println(total_loops, DEC);
    total_loops = 0;
  }

}
