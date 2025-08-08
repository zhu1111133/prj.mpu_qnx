#!/bin/sh

# UFS configuration
devmem 0x39ff6010 0x33 > /dev/null  2>&1 &
devmem 0x39ff6014 0x33 > /dev/null  2>&1 &
touch /dev/shmem/ufs_pinmux.done
echo "UFS pinmux configuration done" > /dev/shmem/ufs_pinmux.done

#peri mux congfiguration
devmem 0x39ff5060 0 > /dev/null  2>&1 &
devmem 0x39ff5064 0 > /dev/null  2>&1 &
devmem 0x39ff5068 0 > /dev/null  2>&1 &
devmem 0x39ff506c 0 > /dev/null  2>&1 &

devmem 0x39ff5070 3 > /dev/null  2>&1 &
devmem 0x39ff5074 3 > /dev/null  2>&1 &
devmem 0x39ff5078 3 > /dev/null  2>&1 &
devmem 0x39ff507c 3 > /dev/null  2>&1 &
 
devmem 0x39ff5080 3 > /dev/null  2>&1 &
devmem 0x39ff5084 3 > /dev/null  2>&1 &
devmem 0x39ff5088 0 > /dev/null  2>&1 &
devmem 0x39ff508c 0 > /dev/null  2>&1 &

devmem 0x39ff5090 0 > /dev/null  2>&1 &
devmem 0x39ff5094 0 > /dev/null  2>&1 &
devmem 0x39ff5098 3 > /dev/null  2>&1 &
devmem 0x39ff509c 3 > /dev/null  2>&1 &

devmem 0x39ff50a0 0 > /dev/null  2>&1 &
devmem 0x39ff50a4 0 > /dev/null  2>&1 &
devmem 0x39ff50a8 0 > /dev/null  2>&1 &
devmem 0x39ff50ac 3 > /dev/null  2>&1 &

devmem 0x39ff50b0 3 > /dev/null  2>&1 &
devmem 0x39ff50b4 0 > /dev/null  2>&1 &
devmem 0x39ff50b8 0 > /dev/null  2>&1 &
devmem 0x39ff50bc 0 > /dev/null  2>&1 &

devmem 0x39ff50c0 3 > /dev/null  2>&1 &
devmem 0x39ff50c4 3 > /dev/null  2>&1 &
devmem 0x39ff50c8 0 > /dev/null  2>&1 &
devmem 0x39ff50cc 0 > /dev/null  2>&1 &

devmem 0x39ff50d0 0 > /dev/null  2>&1 &
devmem 0x39ff50d4 0 > /dev/null  2>&1 &
devmem 0x39ff50d8 0 > /dev/null  2>&1 &
devmem 0x39ff50dc 3 > /dev/null  2>&1 &

devmem 0x39ff50e0 3 > /dev/null  2>&1 &
devmem 0x39ff50e4 0 > /dev/null  2>&1 &
devmem 0x39ff50e8 0 > /dev/null  2>&1 &
devmem 0x39ff50ec 3 > /dev/null  2>&1 &

devmem 0x39ff50f0 3 > /dev/null  2>&1 &
devmem 0x39ff50f4 3 > /dev/null  2>&1 &
devmem 0x39ff50f8 3 > /dev/null  2>&1 &
devmem 0x39ff50fc 3 > /dev/null  2>&1 &

#peri conf configuration
devmem 0x39ff6018 0x30 > /dev/null  2>&1 &
devmem 0x39ff601c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6020 0x32 > /dev/null  2>&1 &
devmem 0x39ff6024 0x58 > /dev/null  2>&1 &
devmem 0x39ff6028 0x58 > /dev/null  2>&1 &
devmem 0x39ff602c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6030 0x32 > /dev/null  2>&1 &
devmem 0x39ff6034 0x58 > /dev/null  2>&1 &
devmem 0x39ff6038 0x58 > /dev/null  2>&1 &
devmem 0x39ff603c 0x58 > /dev/null  2>&1 &

devmem 0x39ff6040 0x58 > /dev/null  2>&1 &
devmem 0x39ff6044 0x58 > /dev/null  2>&1 &
devmem 0x39ff6048 0x32 > /dev/null  2>&1 &
devmem 0x39ff604c 0x50 > /dev/null  2>&1 &

devmem 0x39ff6050 0x50 > /dev/null  2>&1 &
devmem 0x39ff6054 0x31 > /dev/null  2>&1 &
devmem 0x39ff6058 0x32 > /dev/null  2>&1 &
devmem 0x39ff605c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6060 0x32 > /dev/null  2>&1 &
devmem 0x39ff6064 0x32 > /dev/null  2>&1 &
devmem 0x39ff6068 0x32 > /dev/null  2>&1 &
devmem 0x39ff606c 0x31 > /dev/null  2>&1 &

devmem 0x39ff6070 0x32 > /dev/null  2>&1 &
devmem 0x39ff6074 0x32 > /dev/null  2>&1 &
devmem 0x39ff6078 0x32 > /dev/null  2>&1 &
devmem 0x39ff607c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6080 0x32 > /dev/null  2>&1 &
devmem 0x39ff6084 0x52 > /dev/null  2>&1 &
devmem 0x39ff6088 0x52 > /dev/null  2>&1 &
devmem 0x39ff608c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6080 0x32 > /dev/null  2>&1 &
devmem 0x39ff6084 0x52 > /dev/null  2>&1 &
devmem 0x39ff6088 0x52 > /dev/null  2>&1 &
devmem 0x39ff608c 0x32 > /dev/null  2>&1 &

devmem 0x39ff6090 0x32 > /dev/null  2>&1 &
devmem 0x39ff6094 0x52 > /dev/null  2>&1 &
devmem 0x39ff6098 0x52 > /dev/null  2>&1 &
devmem 0x39ff609c 0x32 > /dev/null  2>&1 &

devmem 0x39ff60a0 0x32 > /dev/null  2>&1 &
devmem 0x39ff60a4 0x32 > /dev/null  2>&1 &
devmem 0x39ff60a8 0x32 > /dev/null  2>&1 &
devmem 0x39ff60ac 0x32 > /dev/null  2>&1 &

#peri pwr configuration
devmem 0x39ff5040 0x1 > /dev/null  2>&1 &

#video mux congfiguration
devmem 0x36090060 3 > /dev/null  2>&1 &
devmem 0x36090064 3 > /dev/null  2>&1 &
devmem 0x36090068 3 > /dev/null  2>&1 &
devmem 0x3609006c 3 > /dev/null  2>&1 &

devmem 0x36090070 3 > /dev/null  2>&1 &
devmem 0x36090074 3 > /dev/null  2>&1 &
devmem 0x36090078 3 > /dev/null  2>&1 &
devmem 0x3609007c 3 > /dev/null  2>&1 &

devmem 0x36090080 3 > /dev/null  2>&1 &
devmem 0x36090084 3 > /dev/null  2>&1 &
devmem 0x36090088 3 > /dev/null  2>&1 &
devmem 0x3609008c 3 > /dev/null  2>&1 &

devmem 0x36090090 3 > /dev/null  2>&1 &
devmem 0x36090094 3 > /dev/null  2>&1 &
devmem 0x36090098 3 > /dev/null  2>&1 &
devmem 0x3609009c 3 > /dev/null  2>&1 &

devmem 0x360900a0 3 > /dev/null  2>&1 &

#video conf configuration
devmem 0x360a0010 0x32 > /dev/null  2>&1 &
devmem 0x360a0014 0x52 > /dev/null  2>&1 &
devmem 0x360a0018 0x32 > /dev/null  2>&1 &
devmem 0x360a001c 0x32 > /dev/null  2>&1 &

devmem 0x360a0020 0x32 > /dev/null  2>&1 &
devmem 0x360a0024 0x32 > /dev/null  2>&1 &
devmem 0x360a0028 0x32 > /dev/null  2>&1 &
devmem 0x360a002c 0x32 > /dev/null  2>&1 &

devmem 0x360a0030 0x32 > /dev/null  2>&1 &
devmem 0x360a0034 0x32 > /dev/null  2>&1 &
devmem 0x360a0038 0x32 > /dev/null  2>&1 &
devmem 0x360a003c 0x32 > /dev/null  2>&1 &

devmem 0x360a0040 0x32 > /dev/null  2>&1 &
devmem 0x360a0044 0x32 > /dev/null  2>&1 &
devmem 0x360a0048 0x32 > /dev/null  2>&1 &
devmem 0x360a004c 0x32 > /dev/null  2>&1 &

devmem 0x360a0050 0x32 > /dev/null  2>&1 &

#video pwr configuration
devmem 0x36090040 0 > /dev/null  2>&1 &

#cam mux congfiguration
devmem 0x370f3060 0 > /dev/null  2>&1 &
devmem 0x370f3064 0 > /dev/null  2>&1 &
devmem 0x370f3068 0 > /dev/null  2>&1 &
devmem 0x370f306c 3 > /dev/null  2>&1 &

devmem 0x370f3070 0 > /dev/null  2>&1 &
devmem 0x370f3074 3 > /dev/null  2>&1 &
devmem 0x370f3078 3 > /dev/null  2>&1 &
devmem 0x370f307c 3 > /dev/null  2>&1 &

devmem 0x370f3080 0 > /dev/null  2>&1 &
devmem 0x370f3084 0 > /dev/null  2>&1 &
devmem 0x370f3088 0 > /dev/null  2>&1 &
devmem 0x370f308c 0 > /dev/null  2>&1 &

devmem 0x370f3090 0 > /dev/null  2>&1 &
devmem 0x370f3094 0 > /dev/null  2>&1 &
devmem 0x370f3098 0 > /dev/null  2>&1 &
devmem 0x370f309c 0 > /dev/null  2>&1 &

devmem 0x370f30a0 0 > /dev/null  2>&1 &
devmem 0x370f30a4 0 > /dev/null  2>&1 &

#cam conf configuration
devmem 0x370f4010 0x31 > /dev/null  2>&1 &
devmem 0x370f4014 0x31 > /dev/null  2>&1 &
devmem 0x370f4018 0x31 > /dev/null  2>&1 &
devmem 0x370f401c 0x31 > /dev/null  2>&1 &

devmem 0x370f4020 0x31 > /dev/null  2>&1 &
devmem 0x370f4024 0x31 > /dev/null  2>&1 &
devmem 0x370f4028 0x31 > /dev/null  2>&1 &
devmem 0x370f402c 0x31 > /dev/null  2>&1 &

devmem 0x370f4030 0x31 > /dev/null  2>&1 &
devmem 0x370f4034 0x31 > /dev/null  2>&1 &
devmem 0x370f4038 0x31 > /dev/null  2>&1 &
devmem 0x370f403c 0x31 > /dev/null  2>&1 &

devmem 0x370f4040 0x31 > /dev/null  2>&1 &
devmem 0x370f4044 0x31 > /dev/null  2>&1 &
devmem 0x370f4048 0x31 > /dev/null  2>&1 &
devmem 0x370f404c 0x31 > /dev/null  2>&1 &

devmem 0x370f4050 0x31 > /dev/null  2>&1 &
devmem 0x370f4054 0x31 > /dev/null  2>&1 &

#cam pwr configuration
devmem 0x370f3040 0 > /dev/null  2>&1 &
