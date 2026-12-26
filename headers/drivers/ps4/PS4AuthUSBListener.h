#ifndef _PS4AUTHUSBLISTENER_H_
#define _PS4AUTHUSBLISTENER_H_

#include "usblistener.h"
#include "PS4Driver.h"
#include "PS4Auth.h"

typedef enum {
    no_nonce = 0,
    receiving_nonce = 1,
    nonce_ready = 2,
    signed_nonce_ready = 3,
    sending_nonce = 4
} PS4State;

struct PS4AuthCaps {
    bool f0;
    bool f1;
    bool f2;
    bool f3;
    bool definition;
};

// Upper bound on remembered PS4-family dongle interfaces. Must be >= CFG_TUH_HID
// (enforced by a static_assert in PS4AuthUSBListener.cpp).
#define PS4_MAX_DONGLE_CANDIDATES 8

class PS4AuthUSBListener : public USBListener {
public:
    virtual void setup();
    virtual void mount(uint8_t dev_addr, uint8_t instance, uint8_t const* desc_report, uint16_t desc_len);
    virtual void xmount(uint8_t dev_addr, uint8_t instance, uint8_t controllerType, uint8_t subtype){}
    virtual void unmount(uint8_t dev_addr);
    virtual void disconnect();
    virtual void report_received(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len) {}
    virtual void report_sent(uint8_t dev_addr, uint8_t instance, uint8_t const* report, uint16_t len) {}
    virtual void set_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len);
    virtual void get_report_complete(uint8_t dev_addr, uint8_t instance, uint8_t report_id, uint8_t report_type, uint16_t len);
    void process(); // add things to process
    void setAuthData(PS4AuthData * authData) { ps4AuthData = authData; }
    void resetHostData();
private:
    bool host_get_report(uint8_t report_id, void* report, uint16_t len);
    bool host_set_report(uint8_t report_id, void* report, uint16_t len);
    void bind(uint8_t dev_addr, uint8_t instance);
    bool rotateCandidate();
    uint8_t otherCandidateDevices() const;
    void dongleFailed(bool nonce_intact);
    PS4AuthCaps scanFeatureReports(const uint8_t* d, uint16_t len);
    uint8_t ps_dev_addr; // TinyUSB Address (USB)
    uint8_t ps_instance; // TinyUSB Instance (USB)
    PS4AuthData * ps4AuthData;      // PS4 Authentication Data
    uint8_t nonce_page;             // PS4 Encryption Nonce Page (Max 5)
    uint8_t nonce_chunk;            // PS4 Encryption Nonce Chunk (Max 19)
    uint8_t report_buffer[PS4_ENDPOINT_SIZE];   // Report buffer
    bool awaiting_cb;   // Global call-back wait
    uint32_t awaiting_since_ms; // When awaiting_cb was last set (for timeout)
    uint32_t last_signing_poll_ms; // Start of the signing-state polling delay
    uint8_t timeout_retries;    // Consecutive completion timeouts
    uint8_t signing_errors;     // Consecutive signing errors from the bound dongle
    bool need_definition;       // PS4_DEFINITION still to be requested for the bound dongle
    uint8_t rotations;          // Dongle rotations for the current console nonce
    uint8_t rotation_nonce_id;  // Console nonce_id that rotations counts against
    struct { uint8_t dev_addr; uint8_t instance; bool has_reset; bool has_definition; } candidates[PS4_MAX_DONGLE_CANDIDATES];
    uint8_t num_candidates;     // PS4-family dongle interfaces currently mounted
    uint8_t noncelen;   // process(): nonce-len
    uint32_t crc32;     // process(): crc32
    PS4State dongle_state;

    bool has_reset;       // auth can be reset
    bool has_definition; // likely a third party controller. has capability info.

    uint32_t pages_seen; 
    uint8_t f1_reads;
};

#endif // _PS4AUTHUSBLISTENER_H_
