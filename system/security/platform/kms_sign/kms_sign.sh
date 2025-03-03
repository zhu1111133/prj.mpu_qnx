#!/usr/bin/expect
set timeout -1
set max_retries 1
set retry_count 0
set TARGET_DEPLOY_DIR [lindex $argv 0]
set IN_FILE [lindex $argv 1]
set OUT_FILE [lindex $argv 2]
set PART_COMMON_HEADER_PRIV_KEY [lindex $argv 3]
set PART_COMMON_HEADER_PUB_KEY [lindex $argv 4]
set SmartCartPin [lindex $argv 5]
set MAGIC [lindex $argv 6]
set LOAD_ADDRESS [lindex $argv 7]
while { $retry_count < $max_retries } {
    spawn python3 hobot_build_tool/mk_hb_img_bosch_adapted.py  ${TARGET_DEPLOY_DIR}/${IN_FILE}   ${TARGET_DEPLOY_DIR}/${OUT_FILE} ${PART_COMMON_HEADER_PRIV_KEY} ${LOAD_ADDRESS} 1 ${PART_COMMON_HEADER_PUB_KEY} 0 0 3 ${MAGIC}
    expect {
        "Enter your ESCRYPT smartcard PIN:" {
            send "$SmartCartPin\r"
            exp_continue
        }
        eof {
            catch wait ret
            if { [lindex $ret 3] != 0 } {
                puts "python3 hobot_build_tool/mk_hb_img_bosch_adapted.py ${TARGET_DEPLOY_DIR}/${IN_FILE} ${TARGET_DEPLOY_DIR}/${OUT_FILE} ${PART_COMMON_HEADER_PRIV_KEY} ${LOAD_ADDRESS} 1 ${PART_COMMON_HEADER_PUB_KEY} 0 0 3 ${MAGIC}. Retry count: $retry_count"
                incr retry_count
                continue
            } else {
                puts "Command:mk_hb_img.py ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6e-bl31.dtb ${TARGET_DEPLOY_DIR}/acore_cfg/hobot-j6e-bl31.img.dtb ${PART_COMMON_HEADER_PRIV_KEY} 0xAB000000 1 ${PART_COMMON_HEADER_PUB_KEY} 0 0 3 ACFG succeeded."
                exit 0
            }
        }
    }
}
puts "Command failed after $max_retries retries. Exiting..."
exit 1