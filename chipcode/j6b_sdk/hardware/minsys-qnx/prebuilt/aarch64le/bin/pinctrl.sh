#!/bin/sh

board_id=$(cat /sys/class/boardinfo/adc_boardid | tr -d ' \n')

case "$board_id" in
    0x17)
		echo "1Box B2 pinctrl adaption"
		#peri pin conf configuration
		devmem 0x25008010 0x14 > /dev/null  2>&1 &
		devmem 0x25008014 0x14 > /dev/null  2>&1 &
		devmem 0x25008018 0x14 > /dev/null  2>&1 &
		devmem 0x2500801c 0x14 > /dev/null  2>&1 &
		devmem 0x25008020 0x14 > /dev/null  2>&1 &
		devmem 0x25008024 0x14 > /dev/null  2>&1 &
		devmem 0x25008028 0x14 > /dev/null  2>&1 &
		devmem 0x25008034 0x12 > /dev/null  2>&1 &
		devmem 0x25008038 0x12 > /dev/null  2>&1 &
		devmem 0x2500803c 0x12 > /dev/null  2>&1 &
		devmem 0x2500805c 0x32 > /dev/null  2>&1 &
		devmem 0x25008060 0x12 > /dev/null  2>&1 &
		devmem 0x25008064 0x12 > /dev/null  2>&1 &
		devmem 0x25008068 0x12 > /dev/null  2>&1 &
		devmem 0x2500806c 0x12 > /dev/null  2>&1 &
		devmem 0x25008070 0x12 > /dev/null  2>&1 &
		devmem 0x25008074 0x12 > /dev/null  2>&1 &
		devmem 0x250080a8 0x18 > /dev/null  2>&1 &
		devmem 0x250080ac 0x18 > /dev/null  2>&1 &
		devmem 0x250080b4 0x18 > /dev/null  2>&1 &
		devmem 0x250080b8 0x18 > /dev/null  2>&1 &
		devmem 0x250080bc 0x18 > /dev/null  2>&1 &
		devmem 0x250080dc 0x12 > /dev/null  2>&1 &
		devmem 0x250080e8 0x12 > /dev/null  2>&1 &
		#cam pin conf configuration
		devmem 0x24061014 0x52 > /dev/null  2>&1 &
		devmem 0x24061018 0x12 > /dev/null  2>&1 &
		devmem 0x2406101c 0x12 > /dev/null  2>&1 &
		devmem 0x24061024 0x12 > /dev/null  2>&1 &
		devmem 0x24061028 0x12 > /dev/null  2>&1 &
        ;;
    0x14|0xCC1|0xCC2|0x114)
        echo "2Box B2 pinctrl adaption"
		#peri pin conf configuration
		devmem 0x25008010 0x14 > /dev/null  2>&1 &
		devmem 0x25008014 0x14 > /dev/null  2>&1 &
		devmem 0x25008018 0x14 > /dev/null  2>&1 &
		devmem 0x2500801c 0x14 > /dev/null  2>&1 &
		devmem 0x25008020 0x14 > /dev/null  2>&1 &
		devmem 0x25008024 0x14 > /dev/null  2>&1 &
		devmem 0x25008028 0x14 > /dev/null  2>&1 &
		devmem 0x2500802c 0x52 > /dev/null  2>&1 &
		devmem 0x25008030 0x52 > /dev/null  2>&1 &
		devmem 0x25008034 0x52 > /dev/null  2>&1 &
		devmem 0x2500803c 0x52 > /dev/null  2>&1 &
		devmem 0x2500805c 0x32 > /dev/null  2>&1 &
		devmem 0x25008060 0x12 > /dev/null  2>&1 &
		devmem 0x25008064 0x12 > /dev/null  2>&1 &
		devmem 0x25008068 0x12 > /dev/null  2>&1 &
		devmem 0x2500806c 0x12 > /dev/null  2>&1 &
		devmem 0x25008070 0x12 > /dev/null  2>&1 &
		devmem 0x25008074 0x12 > /dev/null  2>&1 &
		devmem 0x250080a4 0x18 > /dev/null  2>&1 &
		devmem 0x250080a8 0x18 > /dev/null  2>&1 &
		devmem 0x250080ac 0x18 > /dev/null  2>&1 &
		devmem 0x250080b0 0x18 > /dev/null  2>&1 &
		devmem 0x250080b4 0x18 > /dev/null  2>&1 &
		devmem 0x250080b8 0x18 > /dev/null  2>&1 &
		devmem 0x250080bc 0x18 > /dev/null  2>&1 &
		devmem 0x250080dc 0x12 > /dev/null  2>&1 &
		devmem 0x250080e8 0x12 > /dev/null  2>&1 &
		#cam pin conf configuration
		devmem 0x24061014 0x52 > /dev/null  2>&1 &
		devmem 0x24061018 0x12 > /dev/null  2>&1 &
		devmem 0x2406101c 0x52 > /dev/null  2>&1 &
		devmem 0x24061020 0x52 > /dev/null  2>&1 &
		devmem 0x24061024 0x52 > /dev/null  2>&1 &
		devmem 0x24061028 0x52 > /dev/null  2>&1 &
		devmem 0x2406102c 0x12 > /dev/null  2>&1 &
        ;;
    *)
        echo "Pinctrl not adaption board id: $board_id"
		exit 1
        ;;
esac
