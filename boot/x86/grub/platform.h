#ifndef _PLATFORM_H
#define _PLATFORM_H

#include <kernel/types.h>

#define INT16_TO_LE_BYTES(x)  \
    (u8)((x) & 0xFF),         \
    (u8)(((x) >> 8) & 0xFF)

#define INT16_TO_BE_BYTES(x)  \
    (u8)(((x) >> 8) & 0xFF),  \
    (u8)((x) & 0xFF)


#define INT32_TO_LE_BYTES(x)  \
    (u8)((x) & 0xFF),         \
    (u8)(((x) >> 8) & 0xFF),  \
    (u8)(((x) >> 16) & 0xFF), \
    (u8)(((x) >> 24) & 0xFF)

#define INT32_TO_BE_BYTES(x)  \
    (u8)(((x) >> 24) & 0xFF), \
    (u8)(((x) >> 16) & 0xFF), \
    (u8)(((x) >> 8) & 0xFF),  \
    (u8)((x) & 0xFF)


#define INT64_TO_LE_BYTES(x)  \
    (u8)((x) & 0xFF),         \
    (u8)(((x) >> 8) & 0xFF),  \
    (u8)(((x) >> 16) & 0xFF), \
    (u8)(((x) >> 24) & 0xFF), \
    (u8)(((x) >> 32) & 0xFF), \
    (u8)(((x) >> 40) & 0xFF), \
    (u8)(((x) >> 48) & 0xFF), \
    (u8)(((x) >> 56) & 0xFF)

#define INT64_TO_BE_BYTES(x)  \
    (u8)(((x) >> 56) & 0xFF), \
    (u8)(((x) >> 48) & 0xFF), \
    (u8)(((x) >> 40) & 0xFF), \
    (u8)(((x) >> 32) & 0xFF), \
    (u8)(((x) >> 24) & 0xFF), \
    (u8)(((x) >> 16) & 0xFF), \
    (u8)(((x) >> 8) & 0xFF),  \
    (u8)((x) & 0xFF)

#endif
