#!/bin/hbsh
echo "System resumed at $(date)" >> /var/log/system-resume.log

### clear the boot count ###
dd if=/usr/hobot/share/ota/aonreg_write_cmd of=/dev/block/platform/by-name/flashcmd bs=256k &

/usr/hobot/bin/hobot_security_tool --optee_enable_ipc
systemctl start hobot-hbst.service
systemctl start hobot-log-hsm.service

### record reset reason ###
hobot-log record_reset_reason &

cat /sys/class/boardinfo/bootdevice_name | grep -q scsi || {
        echo "start eMMC training..."
        ### trigger a read action for emmc resume ###
        blkid /dev/mmcblk0 > /dev/null
        echo 999 > /sys/kernel/debug/mmc0/phy/training
}
### resume userspace stl ###
/usr/hobot/bin/stl_service_tool -F 200

### GPU resume workaround ###
/usr/bin/hobot-gpu-module-ctl.sh -c 1
