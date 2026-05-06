#!/bin/sh

# Switch uart0 RX pin (peri_uart0_rxd) back to UART function via QNX pinctrl resmgr.
# The "rx_enabled" state is defined in the DTS under &uart0 pinctrl-1.
/bin/uart0_pinctrl_enable rx_enabled

# Re-enable UART receiver in termios for console input.
(exec </dev/ser1; stty cread)
