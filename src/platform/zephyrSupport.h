#ifndef TASKMANAGER_IO_ZEPHYR
#define TASKMANAGER_IO_ZEPHYR

#include <stdint.h>
#include <cstddef>
#include <cctype>

#include <zephyr/kernel.h>

#define PROGMEM
#define BOARD_SUPPORTS_PROPER_CAS
typedef uint32_t pintype_t;
#include "platform/wrapAtomic.h"

inline uint32_t millis() {
    return k_uptime_get_32();
}

inline uint32_t micros() {
#ifdef CONFIG_TIMER_HAS_64BIT_CYCLE_COUNTER
    return static_cast<uint32_t>(k_cyc_to_us_floor64(k_cycle_get_64()));
#else
    return k_cyc_to_us_floor32(k_cycle_get_32());
#endif
}

inline void yield() {
    k_yield();
}

inline void delayMicroseconds(uint32_t delay) {
    k_busy_wait(delay);
}

inline void delay(uint32_t millisToDelay) {
    k_sleep(K_MSEC(millisToDelay));
}

#endif
