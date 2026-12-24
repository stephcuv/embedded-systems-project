#ifndef KEYBOARD_LUT_H
#define KEYBOARD_LUT_H

#include <stdint.h>

#define MOD_NONE    0x00
#define MOD_SHIFT   0x02    // Left Shift
#define MOD_ALTGR   0x40    // Right Alt

typedef struct
{
    uint8_t keycode;    // USB HID keycode, 0 = unsupported
    uint8_t modifier;   // MOD_NONE, MOD_SHIFT or MOD_ALTGR
    uint8_t dead_key;   // 1 = press Space afterwards
} AsciiHidKey;

extern const AsciiHidKey LUT[128];

#endif // KEYBOARD_LUT_H
