/* soc.h */
#pragma once
#include <stdint.h>

// --- UART REGISTERS (from before) ---
#define UART_BASE         0xF0000000
#define UART_RXTX         (*(volatile uint32_t*)(UART_BASE + 0x00))
#define UART_STATUS       (*(volatile uint32_t*)(UART_BASE + 0x04))
#define UART_STATUS_RX_EMPTY (1 << 0)
#define UART_STATUS_TX_FULL  (1 << 1)

// --- USB REGISTERS (for WangXuan95/FPGA-USB-Device core) ---
#define USB_BASE          0xF0010000
#define USB_CONFIG_REG    (*(volatile uint32_t*)(USB_BASE + 0x00))
#define USB_ADDRESS_REG   (*(volatile uint32_t*)(USB_BASE + 0x04))
#define USB_STATUS_REG    (*(volatile uint32_t*)(USB_BASE + 0x08))
#define USB_FRAME_NUM_REG (*(volatile uint32_t*)(USB_BASE + 0x0C))
#define USB_ENDPOINT_REG  (*(volatile uint32_t*)(USB_BASE + 0x10))
#define USB_EP_CONFIG_REG (*(volatile uint32_t*)(USB_BASE + 0x14))
#define USB_EP_STATUS_REG (*(volatile uint32_t*)(USB_BASE + 0x18))
#define USB_EP_DATA_REG   (*(volatile uint32_t*)(USB_BASE + 0x1C))

// Bit masks for CONFIG_REG
#define USB_CONFIG_PULLUP_EN (1 << 0)
#define USB_CONFIG_USB_EN    (1 << 1)

// Bit masks for STATUS_REG
#define USB_STATUS_SETUP_FLAG (1 << 0)
#define USB_STATUS_IN_FLAG    (1 << 1)
#define USB_STATUS_OUT_FLAG   (1 << 2)

// Bit masks for EP_CONFIG_REG
#define USB_EP_CONFIG_TYPE_ISO  (1 << 0)
#define USB_EP_CONFIG_TYPE_BULK (2 << 0)
#define USB_EP_CONFIG_TYPE_INT  (3 << 0)
#define USB_EP_CONFIG_DIR_IN    (1 << 2)

// Bit masks for EP_STATUS_REG
#define USB_EP_STATUS_BUSY   (1 << 0)
#define USB_EP_STATUS_STALL  (1 << 1)
#define USB_EP_STATUS_NAK    (1 << 2)
#define USB_EP_STATUS_VALID  (1 << 3)
#define USB_EP_STATUS_SIZE_MASK (0xFFF << 16)
#define USB_EP_STATUS_SIZE_SHIFT 16

