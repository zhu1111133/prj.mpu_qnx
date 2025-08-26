# How to build and run RTs
Note: All commands in description need to be run in dsomeip directory.

# 1. Building RTs
Run a following script. The script is based on a script of BTs, so almost all formats of logs and generated files/directories are the same to BTs.

```
QNX:
./dev/bt/build/bt_build.sh qnx
Linux:
./dev/bt/build/bt_build.sh linux
```

BTs is built also when you run this script. You can prevent this by remove some rows of CMakeLists.txt.

```
$ gedit tests/CMakeLists.txt
add_subdirectory(BTs/utils)
add_subdirectory(BTs_DSOMEIP)
　----->
# add_subdirectory(BTs/utils)
# add_subdirectory(BTs_DSOMEIP)
```

# 2. Running RTs
The scripts of RTs are based on a script of BTs, so almost all formats of logs and generated files/directories are the same to BTs.

## 2.1. RT_High_Stress
Run a following script.

```
pytest -c pytest_rt_scapy.ini tests/RTs/scapy/py_tests/test_scapy.py
```

Default settings are below.

- Interval(Short): 200 milliseconds
- Interval(Long): 1000 milliseconds
- Interval(Large): 5000 milliseconds
- Duration(Short): 900 seconds
- Duration(Long): 43200 seconds
- Size(Small): 500 Bytes
- Size(Big): 2097152 Bytes
- Times(Large): 100 times

These settings are located to class settings of tests/RTs/scapy/py_tests/test_scapy.py. Modifying it does not require re-building. If you extend duration, you may need to extend timeout of pytest by modifying tests/RTs/scapy/py_tests/test_scapy.py also. It recommends that you extend interval in case of increasing the size. The size cannot be larger than 2MB. If you need large size which exceeds 2MB, you need to modify the size configuration of com_app-design_interface files also.

Be aware that the total duration the test is twice of duration of settings. Because, The test runs using TCP and UDP separately.

In addition, tcpdump can be collected by modifying tests/RTs/scapy/py_tests/test_scapy.py but it cannot be recommended. Because tcpdump will be huge size and it consumes all spaces of the disk of a qemu machine. You can try collecting it by increasing the interval and decreasing the duration.

## 2.2. Other tests run for radar
Run a following script.

```
pytest -c pytest_rt_scapy.ini tests/RTs/scapy/py_tests/test_scapy_radar.py
```

# 3. Checking reports
Some tests generate additional reports.

## 3.1. RT_High_Stress
Results are displayed on a console window after the test finishes. Following log files are created either the test succeeded or not.

- _test_reports/_rt_reports/fusion1.log
- _test_reports/_rt_reports/fusion2.log
- _test_reports/_rt_reports/fusion3.log
- _test_reports/_rt_reports/fusion4.log
- _test_reports/_rt_reports/radar1.log
- _test_reports/_rt_reports/radar2.log
- _test_reports/_rt_reports/radar3.log
- _test_reports/_rt_reports/radar4.log

The number of log files means instance id. The log files store following contents.

- Settings and number of times of sending Events/Methods
- Costing time of sending/receiving Events/Methods
- Summary of individual tests
