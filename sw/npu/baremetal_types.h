/* Freestanding RV32 (ilp32): no newlib/stdint.h required for Ubuntu multilib gcc. */
#ifndef BASIC_NPU_BAREMETAL_TYPES_H
#define BASIC_NPU_BAREMETAL_TYPES_H

typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned int uint32_t;
typedef signed int int32_t;
typedef unsigned long long uint64_t;
typedef signed long long int64_t;
typedef unsigned int uintptr_t;

#endif
