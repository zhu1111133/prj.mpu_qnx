#!/bin/bash
echo "power on Max96793:GPIO483, I2C4"
gpio_debug -g 483 0 0
sleep 0.1
gpio_debug -g 483 0 1
sleep 0.1

dev_id=$(i2ctransfer -f -y 4 w2@0x42 0x00 0x0d r1)
if [ "$dev_id" == "0xb7" ]; then
	echo "Find MAX96793 On I2C4!"
	echo "Init MAX96793.."
	#MAX96793 0x42
	i2ctransfer -f -y 4 w3@0x42 0x14  0xCE  0x19   # Enable GMSL Negative Output (SION pin) in Coax Mode for Optimal Performance
	i2ctransfer -f -y 4 w3@0x42 0x03  0x30  0x08   # Reset MIPI PHY Set PHY to 1x4 mode
	i2ctransfer -f -y 4 w3@0x42 0x03  0x31  0x30   # 4 lanes 
	i2ctransfer -f -y 4 w3@0x42 0x03  0x83  0x80   # DPHY   Tunnenling Mode 


	i2ctransfer -f -y 4 w3@0x42 0x03  0x25  0x80   #FORCE_START_MIPI_FRONTTOP 
	sleep 0.1
	i2ctransfer -f -y 4 w3@0x42 0x03  0x30  0x00   # Release MIPI PHY   Set PHY to 1x4 mode

	#disable 793 mipiout
	i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x03
	sleep 0.1
	#enable 793 mipiout
	i2ctransfer -f -y 4 w3@0x42 0x00 0x02 0x43

	#MAX96724 0x27
	#i2ctransfer -f -y 3 w3@0x27 0x08  0xA9  0xC8   # Copy Port A to Port B

	echo "Auto recover MAX96793 Video at background"
	MAX96793_auto_recovery.sh &
fi


