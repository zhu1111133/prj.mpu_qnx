#!/bin/hbsh
echo "System suspend at $(date)" >> /var/log/system-suspend.log

### GPU suspend workaround ###
/usr/bin/hobot-gpu-module-ctl.sh -c 2

systemctl stop hobot-log-hsm.service
systemctl stop hobot-hbst.service
/usr/hobot/bin/hobot_security_tool --optee_thread_count_read
