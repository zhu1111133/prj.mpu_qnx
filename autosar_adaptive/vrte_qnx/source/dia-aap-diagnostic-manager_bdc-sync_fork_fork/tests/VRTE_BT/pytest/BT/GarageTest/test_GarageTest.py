# @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
Garage Test
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.doip_low_level_if.VRTE_Flash_Prog_Lib import *
import json
import subprocess
import lib.utils as utils
from lib.udstest import UdsTestCase, tests, MissingTestDesign

class GarageTest(UdsTestCase):
    @MissingTestDesign()
    @tests('SB_rb_diag','SB_dia_vrteplugin_rbdiag_udsservices', 'SB_dia_vrte_rbdiag_diagnosticservices', 'SWS_DM_00128', 'SWS_DM_00137', 'SWS_DM_00141')
    @pytest.mark.skip(reason="Problem work item #10404 for the same is created")
    def test_GarageTest(self):
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        ##/* Memlay layout configuration of CB */
        # Size of each Software Blocks
        # HOUSEKEEPING_SYS - 2 MB
        # HOUSEKEEPING_PER - 20 MB
        # HOUSEKEEPING_DYN - 200 MB
        # FLEXSAFETY_1_IFS - 20 MB
        # FLEXSAFETY_1_SYS - 100MB
        # FLEXSAFETY_1_PER - 2 MB
        # FLEXSAFETY_1_DYN - 200 MB

        MemoryLayoutDatails=[
#['HOUSEKEEPING_SYS',
#   [
#       [1,'UCM_HOUSEKEEPING_SYS',0,0,r'sysfs-emmc-hk.json'],
#       [2,'BIN_HOUSEKEEPING_SYS',0,0,r'sysfs-emmc-hk.img']
#   ]
#],
#['HOUSEKEEPING_PER',
#   [
#       [1,'UCM_HOUSEKEEPING_PER',0,0,r'per-data-emmc-hk.json'],
#       [2,'BIN_HOUSEKEEPING_PER',0,0,r'per-data-emmc-hk.img']
#   ]
#],
#['HOUSEKEEPING_DYN',
#   [
#       [1,'UCM_HOUSEKEEPING_DYN',0,0,r'dyn-data-emmc-hk.json'],
#       [2,'BIN_HOUSEKEEPING_DYN',0,0,r'dyn-data-emmc-hk.img']
#   ]
#],
#['FLEXSAFETY_1_IFS',
#   [
#       [1,'UCM_FLEXSAFETY_1_IFS',0,0,r'ifs-emmc-fs1.json'],
#       [2,'BIN_FLEXSAFETY_1_IFS',0,0,r'ifs-emmc-fs1.img']
#   ]
#],
#['FLEXSAFETY_1_SYS',
#   [
#       [1,'UCM_FLEXSAFETY_1_SYS',0,0,r'sysfs-emmc-fs1.json'],
#       [2,'BIN_FLEXSAFETY_1_SYS',0,0,r'sysfs-emmc-fs1.img']
#   ]
#],
['FLEXSAFETY_1_PER',
    [
        [1,'UCM_FLEXSAFETY_1_PER',0,0, str(pathlib.Path(__file__).parent/'per-data-emmc-fs1.json')],
        [2,'BIN_FLEXSAFETY_1_PER',0,0, str(pathlib.Path(__file__).parent/'per-data-emmc-fs1.img')]
    ]
],
#['FLEXSAFETY_1_DYN',
#   [
#       [1,'UCM_FLEXSAFETY_1_DYN',0,0,r'dyn-data-emmc-fs1.json'],
#       [2,'BIN_FLEXSAFETY_1_DYN',0,0,r'dyn-data-emmc-fs1.img']
#   ]
#]
                            ]
        jsonFile=MemoryLayoutDatails[0][1][0][4]
        diskImage=MemoryLayoutDatails[0][1][1][4]
        f=open(jsonFile,)
        data = json.load(f)
        subdata=data['update_manifest']
        artifactdata = json.loads(subdata)
        i=artifactdata['artifacts'][0]['artifact_size']
        if os.name == "nt":
            with open(diskImage, "w") as f:
                for j in range (0,i):
                    f.write('\x00')
        else:
            cmd=f"dd if=/dev/zero of={diskImage}  bs=1 count=0 seek={i}"
            process=subprocess.run(cmd,shell=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)


        #c=ComATE(None)
        #self.setUp()
        try:

            flashConfigList=[]
            flashConfigList.append(flashConfig(MemoryLayoutDatails))
            print(time.time())
            secaPath=''#os.environ['TONUSERDIR']+ '\\TestDocuments\\DLLs\\DummySeedS17.dll'
            flsLib=VRTE_Flash_Prog_Lib(self.dc,self.dc,None,flashConfigList,secaPath)
            for i in range(0,1):
                try:

                    # init trace
                    # self.dc.send('BA 02 05')
                    # print('Send: '+'BA 02 05 '+'---> Set Trace Level')
                    # rsp=self.dc.receive('>')
                    # print (rsp.hex)

                    # self.dc.send('BA 01 01')
                    # print('Send: '+'BA 01 01 '+'---> Global traces on')
                    # rsp=self.dc.receive('>')
                    # print (rsp.hex)

                    #self.dc.send('BB 05 FF')
                    #print('Send: '+'BB 05 FF'+'---> Reset peak values')
                    #rsp=self.dc.receive('>')
                    #print(rsp.hex)

                    print('Program the ECU : %d'%i)
                    flsLib.ProgramFlash(0,TS_level=None,resetAfterProg=False,compression=False)
                    #flsLib.ProgramFlashInterrupted(0)

                    #self.dc.send('BB 05')
                    #print('Send: '+'BB 05 '+'---> Request peak values')
                    #rsp=self.dc.receive('>')
                    #print(rsp.hex)

                    test_step = 'Diagnostic_Session_Control-programming'
                    self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

                    test_step = 'Change_ControlDTCSetting_on'
                    self.assertTrue(utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'), msg=test_step)

                    test_step = 'Diagnostic_Session_Control-default'
                    self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

                    self.dc.close()
                except:
                    s=str(traceback.format_exc())
                    print(s)
                    self.dc.addErrorToLog(s)
                    try:
                        self.dc.close()
                    except:
                        s=str(traceback.format_exc())
                        print(s)
                        pass
        except:
            s=str(traceback.format_exc())
            print(s)
            pass


        test_step = 'Generate_Report'
        self.assertTrue(self.dc.generateReport(), msg=test_step)

if __name__ == '__main__':
    unittest.main()
