#ifndef _USB_DRIVER_H_
#define _USB_DRIVER_H_

bool get_usb_mounted(void);
bool get_usb_suspended(void);
bool get_usb_unmount_requested(void);
void request_usb_disconnect(void);
bool get_usb_shutdown_complete(void);
void set_usb_shutdown_complete(void);

#endif // #ifndef _USB_DRIVER_H_