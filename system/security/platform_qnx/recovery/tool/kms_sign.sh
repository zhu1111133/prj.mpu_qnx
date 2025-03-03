#!/usr/bin/expect
set timeout -1
set DATA_FILE_PATH [lindex $argv 0]
set BIN_SIGNATURE_PATH [lindex $argv 1]
set SmartCartPin [lindex $argv 2]

spawn kms-api-tool --sign-data -i $DATA_FILE_PATH -a SHA512  -p PSS -k 6022768 -o $BIN_SIGNATURE_PATH -v
expect -nocase -re "Enter.*smartcard pin:"
send "$SmartCartPin\r"
expect eof
catch wait ret
puts $ret
exit [lindex $ret 3]
