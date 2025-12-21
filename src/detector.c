#ifdef __cplusplus
extern "C" {
#endif

#include "m_usb.h"

#define PRESCALER_1    1
#define PRESCALER_8    2
#define PRESCALER_64   3
#define PRESCALER_256  4
#define PRESCALER_1024 5

uint32_t total_time = 0;
uint32_t total_loops = 0;

uint8_t state = 0;

// Wiring:
//
// TRX <> PIN <> MCU
//
// RO     IO6    PD7
// RE#    IO7    PE6
// DE     IO8    PB4
// DI     IO9    PB5

int main(void) {

  // Initialize usb debug connection
  m_usb_init();
  while(!m_usb_isconnected()); // Wait for usb connection

  // Initialize timer1 to track cpu cycles
  TCCR1A = 0;           // (normal)(normal)
  TCCR1B = PRESCALER_1; // (no isr)(1x prescaler)
  TCCR1C = 0;           // (no force)
  TIMSK1 = 0;           // (no interrupts)
  TCNT1  = 0;           // Start counting from here

  // Pins connected to RS485-trx
  DDRD &= 0b01111111; // Set PD7 / IO6 to input
  DDRE |= 0b01000000; // Set PE6 / IO7 to output
  DDRB |= 0b00110000; // Set PB4+PB5 / IO8+IO9 to output

  // Set TRX to receive
  PORTE &= 0b10111111; // Clear PE6 / IO7 / #RE
  PORTB &= 0b11101111; // Clear PB4 / IO8 / DE
  PORTB &= 0b11011111; // Clear PB5 / IO9 / DI

  // Current state
  state = PIND & 0b10000000;

  while(1) {

    // Keep track of time
    uint16_t elapsed_time = TCNT1;
    TCNT1 = 1; // 1, because read + reset takes a cycle

    // Debug, testing toggle speed
    total_time += elapsed_time;

    // Monitor PD7 / RO for change
    if ((PIND & 0b10000000) != state) {
      m_usb_tx_long(total_time * 1000000 / F_CPU);
      m_usb_tx_string("us\r\n");
      state = PIND & 0b10000000;
      total_time = 0;
    }

  }

}

#ifdef __cplusplus
} // extern "C"
#endif
