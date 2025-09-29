/* usb_descriptors.c */
#include "usb_descriptors.h"

// Standard Device Descriptor
const uint8_t device_descriptor[] = {
    18,         // bLength
    0x01,       // bDescriptorType (Device)
    0x00, 0x02, // bcdUSB 2.0
    0x02,       // bDeviceClass (CDC - Communications Device Class)
    0x00,       // bDeviceSubClass
    0x00,       // bDeviceProtocol
    64,         // bMaxPacketSize0 (64 bytes for Endpoint 0)
    0xD0, 0x16, // idVendor (e.g., 0x16D0)
    0x3B, 0x0F, // idProduct (e.g., 0x0F3B)
    0x00, 0x01, // bcdDevice (version 1.0)
    1,          // iManufacturer
    2,          // iProduct
    3,          // iSerialNumber
    1           // bNumConfigurations
};

// Configuration Descriptor (contains all interface and endpoint descriptors)
const uint8_t config_descriptor[] = {
    // Configuration Descriptor
    9,          // bLength
    0x02,       // bDescriptorType (Configuration)
    67, 0,      // wTotalLength (this must be the total size of this array)
    2,          // bNumInterfaces
    1,          // bConfigurationValue
    0,          // iConfiguration
    0x80,       // bmAttributes (Bus-powered)
    50,         // bMaxPower (100mA)

    // Interface Association Descriptor (IAD)
    8,          // bLength
    0x0B,       // bDescriptorType (IAD)
    0,          // bFirstInterface
    2,          // bInterfaceCount
    0x02,       // bFunctionClass (CDC)
    0x02,       // bFunctionSubClass (ACM)
    0x01,       // bFunctionProtocol (AT Commands)
    0,          // iFunction

    // --- Communication Class Interface ---
    9,          // bLength
    0x04,       // bDescriptorType (Interface)
    0,          // bInterfaceNumber
    0,          // bAlternateSetting
    1,          // bNumEndpoints
    0x02,       // bInterfaceClass (CDC)
    0x02,       // bInterfaceSubClass (ACM)
    0x01,       // bInterfaceProtocol (AT Commands)
    0,          // iInterface

    // CDC Functional Descriptors
    5, 0x24, 0x00, 0x10, 0x01, // Header
    4, 0x24, 0x02, 0x02,       // ACM
    5, 0x24, 0x06, 0, 1,        // Union

    // Interrupt IN Endpoint
    7,          // bLength
    0x05,       // bDescriptorType (Endpoint)
    0x83,       // bEndpointAddress (EP3 IN)
    0x03,       // bmAttributes (Interrupt)
    8, 0,       // wMaxPacketSize (8 bytes)
    10,         // bInterval (10ms)

    // --- Data Class Interface ---
    9,          // bLength
    0x04,       // bDescriptorType (Interface)
    1,          // bInterfaceNumber
    0,          // bAlternateSetting
    2,          // bNumEndpoints
    0x0A,       // bInterfaceClass (CDC Data)
    0x00,       // bInterfaceSubClass
    0x00,       // bInterfaceProtocol
    0,          // iInterface

    // Bulk OUT Endpoint
    7,          // bLength
    0x05,       // bDescriptorType (Endpoint)
    0x01,       // bEndpointAddress (EP1 OUT)
    0x02,       // bmAttributes (Bulk)
    64, 0,      // wMaxPacketSize (64 bytes)
    0,          // bInterval

    // Bulk IN Endpoint
    7,          // bLength
    0x05,       // bDescriptorType (Endpoint)
    0x82,       // bEndpointAddress (EP2 IN)
    0x02,       // bmAttributes (Bulk)
    64, 0,      // wMaxPacketSize (64 bytes)
    0           // bInterval
};

// Note: String descriptors are omitted for simplicity, but a real
// product would include them. The host will still work without them.
