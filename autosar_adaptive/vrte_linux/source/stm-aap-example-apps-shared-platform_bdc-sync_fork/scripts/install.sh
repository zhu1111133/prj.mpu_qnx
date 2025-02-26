#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
echo "Run $0 (date: `date`, user: `whoami`, node: `hostname`)"

TARGET_USER=root
TARGET_PASS=root
TARGET_HOST=localhost
TARGET_PORT=2210

INSTALL_DIR=/opt/vrte/share/test/stm-app-example-apps/bin
SRC_DIR="$(pwd)/_bin/share/stm-test-apps/bin/*"

# Some apps have to be killed first
sshpass -p "${TARGET_USER}" ssh -p ${TARGET_PORT} ${TARGET_USER}@${TARGET_HOST} 'if uname -a | grep -q "QNX"; then slay ara-netapp; else kill -9 $(pidof ara-netapp); fi'

sshpass -p "${TARGET_USER}" scp -P ${TARGET_PORT} ${SRC_DIR} ${TARGET_USER}@${TARGET_HOST}:${INSTALL_DIR}
