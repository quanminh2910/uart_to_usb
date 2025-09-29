/* usb_control.c */
#include "usb_control.h"
#include "usb_descriptors.h"
#include <stdbool.h>

static bool is_configured = false;

// Helper to send data on Endpoint 0, handling multi-packet transfers
static void usb_control_send(const uint8_t* data, uint16_t len) {
    uint16_t bytes_to_send = len;
    while (bytes_to_send > 0) {
        uint16_t chunk_size = (bytes_to_send > 64) ? 64 : bytes_to_send;
        usb_ep_write(EP0_CONTROL, data, chunk_size);
        data += chunk_size;
        bytes_to_send -= chunk_size;
    }
}

void usb_handle_setup_request() {
    setup_packet_t pkt;
    usb_get_setup_packet(&pkt);

    switch (pkt.bRequest) {
        case 0x06: // GET_DESCRIPTOR
        {
            uint8_t desc_type = pkt.wValue >> 8;
            uint16_t requested_len = pkt.wLength;
            const uint8_t* desc_ptr = NULL;
            uint16_t desc_len = 0;

            if (desc_type == 0x01) { // Device
                desc_ptr = device_descriptor;
                desc_len = sizeof(device_descriptor); 
            } else if (desc_type == 0x02) { // Configuration
                desc_ptr = config_descriptor;
                desc_len = sizeof(config_descriptor);
            }
            
            if (desc_ptr) {
                if (requested_len < desc_len) {
                    desc_len = requested_len;
                }
                usb_control_send(desc_ptr, desc_len);
            } else {
                usb_ep_stall(EP0_CONTROL);
            }
            break;
        }

        case 0x05: // SET_ADDRESS
        {
            usb_set_address(pkt.wValue & 0x7F);
            // Send zero-length status packet
            usb_ep_write(EP0_CONTROL, NULL, 0); 
            break;
        }

        case 0x09: // SET_CONFIGURATION
        {
            is_configured = (pkt.wValue != 0);
            if (is_configured) {
                // Configure our data endpoints now that enumeration is complete
                usb_ep_config(EP1_BULK_OUT, USB_EP_CONFIG_TYPE_BULK, 0, 64);
                usb_ep_config(EP2_BULK_IN, USB_EP_CONFIG_TYPE_BULK, USB_EP_CONFIG_DIR_IN, 64);
                usb_ep_config(EP3_INT_IN, USB_EP_CONFIG_TYPE_INT, USB_EP_CONFIG_DIR_IN, 8);
            }
            // Send zero-length status packet
            usb_ep_write(EP0_CONTROL, NULL, 0);
            break;
        }

        // --- CDC Specific Requests ---
        // (We just need to acknowledge them for a simple bridge)
        case 0x20: // SET_LINE_CODING
        case 0x22: // SET_CONTROL_LINE_STATE
        {
            // We receive the data phase but do nothing with it
            // Then send zero-length status packet
            usb_ep_write(EP0_CONTROL, NULL, 0);
            break;
        }
        case 0x21: // GET_LINE_CODING
        {
             // Respond with some default serial settings (e.g., 115200 8N1)
             const uint8_t line_coding[7] = {0x00, 0xC2, 0x01, 0x00, 0x00, 0x00, 0x08};
             usb_control_send(line_coding, sizeof(line_coding));
             break;
        }

        default:
        {
            // Stall on any unsupported request
            usb_ep_stall(EP0_CONTROL);
            break;
        }
    }
}

bool usb_is_configured() {
    return is_configured;
}
