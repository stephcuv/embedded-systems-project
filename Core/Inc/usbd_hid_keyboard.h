#ifndef USBD_HID_KEYBOARD_H
#define USBD_HID_KEYBOARD_H

/* Library includes */
#include <stdint.h>
#include "usbd_hid.h"

/* Only the names that differ from the original ST usbd_hid.h */
extern USBD_ClassTypeDef usbd_hid_keyboard;
uint8_t USBD_HID_KBD_SendReport( USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len );
uint32_t USBD_HID_KBD_GetPollingInterval( USBD_HandleTypeDef *pdev );

#endif /* USBD_HID_KEYBOARD_H */
