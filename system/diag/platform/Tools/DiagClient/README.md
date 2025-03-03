# Introduction

Simple script to send UDS req and receive resp via DoIP. This script could process NRC 0x78 and enable functional addressed tester present.
For Wave3 project, this script could pull log from master or slave soc respectively.

# Config

There is a Config.py file include basic config for DoIP and uds. Please confirm items is configured properly before run script, especially about ip address, port and logical address.
Please pay attention that the ip address for ADCC target and real vehicle is different.
In addition, tester_present_flag is for enabling func addressed tester present and tester_present_interval control the interval time for tester present req.

# DoIP Log

The DoIP layer log is saved in doip_log folder. A new log file named by time will be created every time socket connect success. 
Current log level is error. The different level content is showed below:
* Error: only for doip client went wrong, like payload exam failed, timeout etc.
* WARNING: print DoIP tx and rx message with limited length.
* INFO: print more log of DoIP process include whole doip message and tcp message.

# Usage

There are different ways to interact with target by this script:

## Command Line

run DiagClient.py by python and input each request manually. Input 'exit' or ctrl+c could stop this script.

Example:
```
python .\DiagClient.py
time:2024-04-12 14:26:20 tcp connect to 192.168.69.11 succeed
Routing activation success
please input require: 1060
uds req: 10 60 -
uds resp: 50 60 00 32 01 f4 -
please input require: 22fd00
uds req: 22 fd 00 -
uds resp: 62 fd 00 30 2e 30 2e 30 30 30 2e 58 30 2e 58 58 58 2e 30 30 30 30 2e 30 30 30 2e 78 - 0.0.000.X0.XXX.0000.000.x
please input require: 22f186
uds req: 22 f1 86 -
uds resp: 62 f1 86 60 - `
please input require: exit
```

## UDS req txt file

This script could send multiple requests in order by provide req file like below:

Example file:
```
cat .\test.txt
1060
2761
2762ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff
22f186
```

Script will send req of test.txt to target using command below:

```
cat .\test.txt | python .\DiagClient.py
```

# Special Command

There are several secial command for different feature. These commad should input when script running like below:
```
please input require: [command]
```

* 'exit' -> end script
* 'pull master log' and 'pull slave log' -> these two commands is for Wave3 specially, for collect log file of soc.
* 'read file' and 'delete file' -> these two commmands is for read or delete file of target, user need to input absolute path of file as console hint

## Log Collecting (Wave3)

Plese note that pull log command can only be used after enter bosch session (1060) and bosch sec is unlocked (2761/62).
Log collecting mainly include three part:

* RID gathering log: using rid FE35 to start log packaging and send reuest result every 5s to check untile target give back a final result
* 38, 36, 37 pulling log: after 3804 get a positive resp, this script will send 36 req periodically untile 36 get nrc. Then 37 is sent and check file size with 38 resp.
* delete log package: no matter log collecting is success or not, log package of targt will be deleted by 3802

## auto-complete dummpy key of sendKey of SecurityAccess
This tool will complete the key automatically if func id of sendKey is 02/12/62 and securityKey[] length is 1 byte, like 2762FF.The default keys length are defined in Config.py of corresponding sec levels. The Dummy key will be filled by the last byte of req, 27 62 FF -> 27 62 FF FF FF ...(length defined in Config.py).
The sendKey req will be completed if these below conditions are met:

* SID is 0x27
* subucntion id is 02/12/62
* length of req is 3 bytes (including SID and subucntion)
