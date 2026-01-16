#!/bin/sh

echo "Chery 2Box-b1 pinctrl"
#peri pin conf configuration
devmem 0x25008010 0x14 > /dev/null  2>&1 &
devmem 0x25008014 0x14 > /dev/null  2>&1 &
devmem 0x25008018 0x14 > /dev/null  2>&1 &
devmem 0x2500801c 0x14 > /dev/null  2>&1 &
devmem 0x25008020 0x14 > /dev/null  2>&1 &
devmem 0x25008024 0x14 > /dev/null  2>&1 &
devmem 0x25008028 0x14 > /dev/null  2>&1 &
devmem 0x2500802c 0x12 > /dev/null  2>&1 &
devmem 0x25008030 0x52 > /dev/null  2>&1 &
devmem 0x25008034 0x52 > /dev/null  2>&1 &
devmem 0x2500803c 0x52 > /dev/null  2>&1 &
devmem 0x250080a8 0x18 > /dev/null  2>&1 &
devmem 0x250080ac 0x18 > /dev/null  2>&1 &
devmem 0x250080b4 0x18 > /dev/null  2>&1 &
devmem 0x250080b8 0x18 > /dev/null  2>&1 &
devmem 0x250080bc 0x18 > /dev/null  2>&1 &
devmem 0x250080dc 0x12 > /dev/null  2>&1 &
devmem 0x250080e8 0x12 > /dev/null  2>&1 &
devmem 0x24061014 0x52 > /dev/null  2>&1 &
devmem 0x24061018 0x12 > /dev/null  2>&1 &
devmem 0x2406101c 0x52 > /dev/null  2>&1 &
devmem 0x24061020 0x12 > /dev/null  2>&1 &
devmem 0x24061024 0x12 > /dev/null  2>&1 &
devmem 0x24061028 0x12 > /dev/null  2>&1 &
devmem 0x2406102c 0x12 > /dev/null  2>&1 &
