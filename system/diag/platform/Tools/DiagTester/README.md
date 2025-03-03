Usage Link: https://inside-docupedia.bosch.com/confluence/display/wave3/Diag+Tools
V1.7
add diag tools for qnx version

V1.6
add DiagTester.config for doip cfg info like: ip, port, logic address etc. This cfg file path of DiagTester is ../etc/DiagTester.config

V1.5
port DiagTester to J6E Linux aarch64

V1.4
send 3E 80(session maintance) with function address(E400)
update 3E 80 transmission frequency to 2s

V1.3
add function to load uds instruction from a .uds file and send instruction to doip server with fixed frequency(500ms)

V1.2
change session maintance period to 3s/frame
add handler for "Ctrl C" keyboard action

V1.1
when send 2ef011+120 bytes, will append 780 bytes ff

V1.0
first version
can keep current session
when send 2762, will append 450 bytes 00