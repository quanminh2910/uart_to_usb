/* main.c */
#include "uart.h"
#include "usb.h" // USB handling
#include "usb_control.h" // USB control request handling
#include "ring_buffer.h" // Software FIFO buffers

// Declare two software buffers, one for each data direction
ring_buffer_t uart_to_usb_buffer; // Data from UART to USB
ring_buffer_t usb_to_uart_buffer; // Data from USB to UART

int main() {
    // 1. Initialization
    rb_init(&uart_to_usb_buffer);
    rb_init(&usb_to_uart_buffer);
    // uart_init(); // Add if your UART needs setup (e.g., baud rate)
    usb_init();
    
    // Connect to the host PC by enabling the D+ pull-up resistor
    usb_connect(true);

    // 2. Main Super-Loop
    while (1) {
        // --- Task 1: Always service USB control requests ---
        if (usb_is_setup_packet_available()) {
            usb_handle_setup_request();
        }

        // --- Task 2: Handle data transfer only after enumeration is complete ---
        if (usb_is_configured()) {
            // --- USB to UART data path ---
            uint8_t usb_rx_buf[64];
            int usb_rx_len = usb_ep_read(EP1_BULK_OUT, usb_rx_buf);
            if (usb_rx_len > 0) {
                for (int i = 0; i < usb_rx_len; i++) {
                    rb_put(&usb_to_uart_buffer, usb_rx_buf[i]);
                }
            }
            
            uint8_t uart_tx_char;
            if (rb_get(&usb_to_uart_buffer, &uart_tx_char)) {
                // Check if the UART TX hardware is ready before sending
                if (!(UART_STATUS & UART_STATUS_TX_FULL)) {
                    uart_putc(uart_tx_char);
                }
            }

            // --- UART to USB data path ---
            if (!(UART_STATUS & UART_STATUS_RX_EMPTY)) {
                rb_put(&uart_to_usb_buffer, uart_getc());
            }

            // If the USB IN endpoint is not busy and we have data to send...
            if (!usb_ep_is_busy(EP2_BULK_IN) && !rb_is_empty(&uart_to_usb_buffer)) {
                uint8_t usb_tx_buf[64];
                int usb_tx_len = 0;
                while (usb_tx_len < 64 && rb_get(&uart_to_usb_buffer, &usb_tx_buf[usb_tx_len])) {
                    usb_tx_len++;
                }
                if (usb_tx_len > 0) {
                    usb_ep_write(EP2_BULK_IN, usb_tx_buf, usb_tx_len);
                }
            }
        }
    }
    return 0;
}
