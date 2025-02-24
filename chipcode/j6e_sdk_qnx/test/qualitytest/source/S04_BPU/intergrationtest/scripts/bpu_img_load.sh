#!/bin/bash


img_directory="/app/testcase/S04_BPU/testsuite/img/"
test_directory="/app/testcase/S04_BPU/bin/"
if [ -d "$img_directory" ]; then
    cd "$img_directory"
    echo "Enter dir: $img_directory"
else
    echo "Dir no fond: $img_directory"
fi

insmod bpu_framework.ko
insmod bpu_cores.ko
insmod hobot_ipc_bpu.ko
insmod bpu_hw_io_j6.ko

fw_size=`du -b bpu_apm.bin | awk '{print $1}'`

if [ $fw_size -lt 4194304 ]; then
apm_load_addr=0x9c000000
spu_load_addr=0x9e000000
else
apm_load_addr=0x9a000000
spu_load_addr=0x9d000000
fi

echo "bpu soft reset "
#bpu soft reset
devmem 0x28010000 32 0x3  #assert bpu30 soft reset
sleep 2s;
devmem 0x28010000 32 0x0  #deassert bpu30 soft reset

echo "Start load apm riscv img"
./risc_load_img bpu_apm.bin ${apm_load_addr}
echo "load apm riscv img addr ${apm_load_addr}"
echo "load apm riscv img finished"
./risc_load_img bpu_spu.bin ${spu_load_addr}
echo "load spu riscv img addr ${spu_load_addr}"
echo "load spu riscv img finished"
#riscv boot addr cfg
echo "riscv boot addr cfg"
devmem 0x28100008 32 ${apm_load_addr} #APM_BOOTADDR_LO
devmem 0x28100010 32 ${spu_load_addr} #SPU_BOOTADDR_LO
devmem 0x2810000c 32 0x0          #APM_BOOTADDR_HI
devmem 0x28100014 32 0x0          #SPU_BOOTADDR_HI
#reset top noc
echo "reset top noc"
devmem 0x28101FFC 32 0x42335541   #sysctrl passwd
devmem 0x28101014 32 0x8          #top noc clk enable
devmem 0x28101038 32 0x8          #top noc rstn assert
devmem 0x28101034 32 0x8          #top noc rstn deassert

#start apm
echo "start apm&spu"
#devmem 0x28100004 32 0x1          #APM_CLK_ENA
devmem 0x28100004 32 0x3          #APM_CLK_ENA
sleep 3s;
#devmem 0x28100000 32 0x1          #APM_RESETN
devmem 0x28100000 32 0x3          #APM_RESETN

sleep 100s

if [ -d "$test_directory" ]; then
    cd "$test_directory"
    echo "Enter dir: $test_directory"
else
    echo "Dir no fond: $test_directory"
fi

./test_bpu_api
