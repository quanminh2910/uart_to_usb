/* usb.h */
#pragma once
#include <stdint.h>
#include <stdbool.h>

#define EP0_CONTROL 0
#define EP1_BULK_OUT 1
#define EP2_BULK_IN  2
#define EP3_INT_IN  3

typedef struct {
    uint8_t bmRequestType;
    uint8_t bRequest;
    uint16_t wValue;
    uint16_t wIndex;
    uint16_t wLength;
} __attribute__((packed)) setup_packet_t;


void usb_init();
void usb_connect(bool connect);
void usb_set_address(uint8_t address);
bool usb_is_setup_packet_available();
void usb_get_setup_packet(setup_packet_t* pkt);

void usb_ep_config(uint8_t ep, uint32_t type, uint32_t dir, uint16_t max_size);
int  usb_ep_read(uint8_t ep, uint8_t* buffer);
void usb_ep_write(uint8_t ep, const uint8_t* data, int len);
void usb_ep_stall(uint8_t ep);
void usb_ep_ack(uint8_t ep);
bool usb_ep_is_busy(uint8_t ep);
