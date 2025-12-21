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

  while(1) {

    // Keep track of time
    uint16_t elapsed_time = TCNT1;
    TCNT1 = 1; // 1, because read + reset takes a cycle






    // Debug, testing cpu speed
    total_time  += elapsed_time;
    total_loops += 1;
    if (total_time >= F_CPU) {
      total_time -= F_CPU;
      // m_usb_tx_string("Loops during time slot: ");
      m_usb_tx_long(total_loops);
      m_usb_tx_string("\r\n");
      total_loops = 0;
    }

  }

}

#ifdef __cplusplus
} // extern "C"
#endif
