import os
from shutil import copy


# change target folder depending on current settings
# for this to work, also the launcher needs to be changed according to
# the desired test case that we want to measure the performance of
target_folder = 'two_cores_big'
os.system(f'mkdir {target_folder}')
src_folder = '_test_reports/_bt_reports'


for k in range(20):
    os.system('rm -rf _pytatoo_variant_store*; rm -rf _test_reports/; pytest -x -c pytest_bt_scapy.ini tests/COMMON_BT/scapy/py_tests/vsomeip_tests/test_vsomeip.py')
    files = os.listdir(src_folder)
    files = [file for file in files if '2210' in file or '2211' in file]
    for file in files:
        temp_file = f'RUN_{k}_' + str(file)
        copy(f'{src_folder}/{file}', f'{target_folder}/{temp_file}')