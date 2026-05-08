#!/bin/sh

echo "peri_uart0_rxd peri_uart0" > /sys/kernel/debug/pinctrl@25009000-peri/pinmux-select
