#ifndef _GPUSBDEVICEEVENT_H_
#define _GPUSBDEVICEEVENT_H_

class GPUSBDeviceDisconnectEvent : public GPEvent {
    public:
        GPUSBDeviceDisconnectEvent() {}
        virtual ~GPUSBDeviceDisconnectEvent() {}

        GPEventType eventType() { return this->_eventType; }
    private:
        GPEventType _eventType = GP_EVENT_USB_DEVICE_DISCONNECT;
};

#endif
