#!/bin/sh

PINMUX=/sys/kernel/debug/pinctrl@25009000-peri/pinmux-select

mode="${1:-rx_enabled}"

case "$mode" in
	rx_enabled)
		# Switch RX pin to UART function.
		echo "peri_uart0_rxd peri_uart0" > "$PINMUX" || {
			echo "Failed to switch uart0 pinctrl to rx_enabled" >&2
			exit 1
		}
		;;
	default)
		# Switch RX pin to GPIO function.
		echo "peri_uart0_rxd peri_gpio" > "$PINMUX" || {
			echo "Failed to switch uart0 pinctrl to default" >&2
			exit 1
		}
		;;
	*)
		echo "Usage: $0 [rx_enabled|default]" >&2
		exit 2
		;;
esac

exit 0
