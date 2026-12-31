#ifndef KEYBOARD_LUT_H
#define KEYBOARD_LUT_H

/* Library includes */
#include <stdint.h>

#define lutMOD_NONE     ( 0x00U )
#define lutMOD_SHIFT    ( 0x02U )    /* Left Shift */
#define lutMOD_ALTGR    ( 0x40U )    /* Right Alt */
#define lutTABLE_SIZE   ( 128U )     /* 7-bit ASCII */

typedef struct
{
    uint8_t ucKeycode;     /* USB HID keycode, 0 = unsupported */
    uint8_t ucModifier;    /* lutMOD_NONE, lutMOD_SHIFT or lutMOD_ALTGR */
    uint8_t ucDeadKey;     /* 1 = press Space afterwards */
} AsciiHidKey_t;

extern const AsciiHidKey_t xLutKeys[ lutTABLE_SIZE ];

#endif /* KEYBOARD_LUT_H */
