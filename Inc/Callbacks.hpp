#pragma once

#ifdef STM32H7A3xx

#include "u8g2.h"

namespace Display {

uint8_t u8x8_gpio_and_delay_stm32(
    u8x8_t* u8x8,
    uint8_t msg,
    uint8_t arg_int,
    void* arg_ptr);

uint8_t u8x8_byte_4wire_hw_spi(
    u8x8_t* u8x8,
    uint8_t msg,
    uint8_t arg_int,
    void* arg_ptr);

}

#endif