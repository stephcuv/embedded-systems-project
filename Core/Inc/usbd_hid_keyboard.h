#ifndef USBD_HID_KEYBOARD_H
#define USBD_HID_KEYBOARD_H

#include "usbd_hid.h"

/* enkel wat veranderd is in .c file tov origineel */
extern USBD_ClassTypeDef usbd_hid_keyboard;
uint8_t  USBD_HID_KBD_SendReport(USBD_HandleTypeDef *pdev, uint8_t *report, uint16_t len);
uint32_t USBD_HID_KBD_GetPollingInterval(USBD_HandleTypeDef *pdev);

#endif /* USBD_HID_KEYBOARD_H */
