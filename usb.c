/* usb.c */
#include "usb.h"
#include "soc.h"

// Helper function to select an endpoint for subsequent operations
static void usb_ep_select(uint8_t ep) {
    USB_ENDPOINT_REG = ep;
}

void usb_init() {
    // Disable USB core and pull-up
    USB_CONFIG_REG = 0;
    USB_ADDRESS_REG = 0;
}

void usb_connect(bool connect) {
    if (connect) {
        USB_CONFIG_REG |= USB_CONFIG_PULLUP_EN;
    } else {
        USB_CONFIG_REG &= ~USB_CONFIG_PULLUP_EN;
    }
}

void usb_set_address(uint8_t address) {
    USB_ADDRESS_REG = address;
    // Enable the USB core to start processing packets
    USB_CONFIG_REG |= USB_CONFIG_USB_EN;
}

bool usb_is_setup_packet_available() {
    // Check the global status flag for a SETUP transaction
    return (USB_STATUS_REG & USB_STATUS_SETUP_FLAG);
}

void usb_get_setup_packet(setup_packet_t* pkt) {
    // SETUP packets are always 8 bytes
    uint32_t word1 = USB_EP_DATA_REG;
    uint32_t word2 = USB_EP_DATA_REG;

    uint8_t* buf = (uint8_t*)pkt;
    buf[0] = (word1 >> 0)  & 0xFF;
    buf[1] = (word1 >> 8)  & 0xFF;
    buf[2] = (word1 >> 16) & 0xFF;
    buf[3] = (word1 >> 24) & 0xFF;
    buf[4] = (word2 >> 0)  & 0xFF;
    buf[5] = (word2 >> 8)  & 0xFF;
    buf[6] = (word2 >> 16) & 0xFF;
    buf[7] = (word2 >> 24) & 0xFF;
    
    // Clear the flag by writing 1 to it
    USB_STATUS_REG = USB_STATUS_SETUP_FLAG;
}

void usb_ep_config(uint8_t ep, uint32_t type, uint32_t dir, uint16_t max_size) {
    usb_ep_select(ep);
    // This core uses a single config register per endpoint
    USB_EP_CONFIG_REG = (max_size << 16) | dir | type;
}

int usb_ep_read(uint8_t ep, uint8_t* buffer) {
    usb_ep_select(ep);
    // Check if there is valid data in the endpoint's FIFO
    if (!(USB_EP_STATUS_REG & USB_EP_STATUS_VALID)) {
        return 0; // No data
    }

    uint32_t size = (USB_EP_STATUS_REG & USB_EP_STATUS_SIZE_MASK) >> USB_EP_STATUS_SIZE_SHIFT;
    
    for (int i = 0; i < size; i += 4) {
        uint32_t word = USB_EP_DATA_REG;
        buffer[i + 0] = (word >> 0)  & 0xFF;
        if (i + 1 < size) buffer[i + 1] = (word >> 8)  & 0xFF;
        if (i + 2 < size) buffer[i + 2] = (word >> 16) & 0xFF;
        if (i + 3 < size) buffer[i + 3] = (word >> 24) & 0xFF;
    }

    // Acknowledge the read, clearing the VALID flag
    usb_ep_ack(ep);
    return size;
}

void usb_ep_write(uint8_t ep, const uint8_t* data, int len) {
    usb_ep_select(ep);
    
    // Wait for the endpoint to be not busy
    while (USB_EP_STATUS_REG & USB_EP_STATUS_BUSY);

    for (int i = 0; i < len; i += 4) {
        uint32_t word = 0;
        word |= (uint32_t)data[i + 0] << 0;
        if (i + 1 < len) word |= (uint32_t)data[i + 1] << 8;
        if (i + 2 < len) word |= (uint32_t)data[i + 2] << 16;
        if (i + 3 < len) word |= (uint32_t)data[i + 3] << 24;
        USB_EP_DATA_REG = word;
    }

    // Trigger the send by setting the VALID bit
    USB_EP_STATUS_REG = USB_EP_STATUS_VALID;
}

void usb_ep_stall(uint8_t ep) {
    usb_ep_select(ep);
    USB_EP_STATUS_REG = USB_EP_STATUS_STALL;
}

void usb_ep_ack(uint8_t ep) {
    usb_ep_select(ep);
    // Acknowledge by clearing the valid bit
    USB_EP_STATUS_REG = 0; 
}

bool usb_ep_is_busy(uint8_t ep) {
    usb_ep_select(ep);
    return (USB_EP_STATUS_REG & USB_EP_STATUS_BUSY);
}
