#ifndef QEZVM_NATIVE_TARGETS_H
#define QEZVM_NATIVE_TARGETS_H

#include <stdint.h> // Даёт переносимые фиксированные 32-битные идентификаторы.

#define QEZVM_NATIVE_PRINT_TARGET UINT32_MAX // Зарезервированная цель для __native_print.
#define QEZVM_NATIVE_PRINTLN_TARGET (UINT32_MAX - UINT32_C(1)) // Зарезервированная цель для __native_println.

#endif
