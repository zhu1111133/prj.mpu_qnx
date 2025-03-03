#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the component tests - script is located and executed in the "_ct" folder

import os
import sys
import argparse
import logging
import shutil
import time
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement

ct_dir = Path.cwd()
ct_logs_dir = ct_dir/"logs"
ct_reports_dir = ct_dir/"CTReports"

if __name__ == '__main__':
    parser = argparse.ArgumentParser("ct_run")
    parser.add_argument("--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
    args=parser.parse_args()

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # Restore variant data.
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path.cwd(), from_store=True)

    # target info
    target_info = variant_management.variant_data.target_info
    logging.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # create log files dir from scratch
    if ct_logs_dir.exists():
        shutil.rmtree(ct_logs_dir)
    ct_logs_dir.mkdir()

    # create report files dir from scratch
    if ct_reports_dir.exists():
        shutil.rmtree(ct_reports_dir)
    ct_reports_dir.mkdir()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(ct_dir/'qemu-disk.qcow2', ct_dir/'qemu-disk-ct-tmp.qcow2')

    # start target (QEMU)
    qemu = QemuCtrl("qemu-config.json")
    qemu.start()

    # Remove root pw under QNX
    if target_info.operating_system.name == 'Neutrino':
        print("\n=> Remove root pw")
        result = os.system("sshpass -p 'root' ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost /opt/vrte/share/test/remove_pw.sh")
        print('ssh remove_pw.sh returned value:', result)
        if(result != 0): sys.exit(1)

    # Execute CTs
    print("\n=> Execute CTs")
    result = os.system("ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost \"(cd /opt/vrte/share/test && ./run_all_ct_batches.sh)\"")
    print('ssh run_all_ct_batches.sh returned value:', result)

    # Collect intermediate files from target
    result1 = os.system("scp -q -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 root@localhost:/opt/vrte/share/test/ct/*.xml CTReports")
    print('scp *.xml returned value:', result1)
    result2 = os.system("scp -q -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 root@localhost:/opt/vrte/share/test/ct/*.txt CTReports")
    print('scp *.txt returned value:', result2)

    # Wait until rb-dm is ready
    print("\n=> Wait until rb-dm is ready.")
    print("\n=> Sleep for 50s to let the rb-dm startup completely.")
    time.sleep(50)

    # Execute CTs
    print("\n=> Shutdown rb-dm.")
    check_for_rb_dm_cmd = ''
    rb_dm_after_slay_cmd = ''
    if target_info.operating_system.name == 'Neutrino':
        check_for_rb_dm_cmd = "ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost 'pidin -f n | grep -q rb-dm'"
        rb_dm_after_slay_cmd = "ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost 'pidin | grep rb-dm > /tmp/pidin_rb_dm_after_slay.log'"
        tmp_result = os.system("ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost slay rb-dm")
        print('1st. slay rb-dm returned value:', (tmp_result >> 8), end = '')
        print(' (number processes successfully slayed)')
    else:
        check_for_rb_dm_cmd = "ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost 'pidof rb-dm > /dev/null'"
        rb_dm_after_slay_cmd = "ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost 'ps | grep -v grep | grep rb-dm > /tmp/pidin_rb_dm_after_slay.log'"
        tmp_result = os.system("ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost 'kill $(pidof rb-dm)'")
        print('kill $(pidof rb-dm) returned value:', tmp_result)

    print("\n=> Sleep up to 30s to let the rb-dm time for shutting down ", end = '')
    rbDmSlayError = True
    timeout = 30 # seconds
    for i in range(timeout):
        print(".", end = '')
        if os.system(check_for_rb_dm_cmd) != 0:
            rbDmSlayError = False
            print("\nrb-dm is shut down.")
            break
        time.sleep(1)
    if rbDmSlayError:
        print("\nError shutting down rb-dm!")

    tmp_result = os.system(rb_dm_after_slay_cmd)
    print(f'{rb_dm_after_slay_cmd} returned value: ', (tmp_result >> 8), end = '')
    print(' (expected is return code 1 from grep meaning no rb-dm in process list)')

    # Copy log files
    print("\n=> Get the logs from the target")
    result = os.system("scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 -r root@localhost:/tmp/*.log logs/")
    print('copy logs returned value:', result)
    print("\n=> Get the profiler files from the target")
    result = os.system("scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 -r root@localhost:/tmp/*.json logs/")
    print('copy profiler json files returned value:', result)
    result = os.system("scp -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 -r root@localhost:/tmp/*.csv logs/")
    print('copy profiler csv files returned value:', result)

    print("\n=> analyze rb_dm1.log and rb_dm2.log with logAnalyzer script")
    if(result == 0):
       result = os.system("python3 -O logAnalyzer/testPlugins.py -i logs --name1 rb_dm1.log --name2 rb_dm2.log > logs/rb_dm_logAnalysis.log")
       print('logAnalyzer returned value:', result)
       if(result != 0):
          print('\nERROR: logAnalyzer found errors while startup-/shutdown test (see rb_dm_logAnalysis.log).')
          print('\nDump of rb_dm_logAnalysis.log:\n')
          result_CatlogAnalysis = os.system("cat logs/rb_dm_logAnalysis.log")
          print('cat rb_dm_logAnalysis.log returns value:', result_CatlogAnalysis)

    if result != 0:
        print("\nExecution failure")
        result = os.system("cp execution_error.xml CTReports")
        print('cp execution_error.xml returned value:', result)
    else:
        result = os.system("mv logs/Plugins_CT_report.xml CTReports")
        print('mv logs/Plugins_CT_report.xml returned value:', result)

    if args.wait:
        input("Press Enter to terminate QEMU ...")
