###################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
###################################################################################################
#
#    __   __   ___  ___
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#
###################################################################################################
# Administrative Information (automatically filled in)
# $Filename__:SBLD_Prog_Lib.PY$
# $Author____:TER2SI$
# $Function__:ComATE Flashprogramming scripts for flashing$
# $Domain____:ARCUS$
# $User______:TER2SI$
# $Date______:11.05.2010$
# $Class_____:DOCU$
# $Name______:SBLD_Prog_Lib$
# $Variant___:7.10$
# $Revision__:1$
# $Type______:PY$
# $State_____:FIXED$
#
# List of changes
# $History___:
# 
# 7.10; 1     11.05.2010 TER2SI
#   Add Erase SWBLOCK Routine
# 
# 7.10; 0     07.05.2010 TER2SI
#   (CRQ316218)
#   Test of SBLD BMS B Sample for DA
# 
# $
###################################################################################################


# --- Python standard API imports
import os
import time

# --- import for CAN Emit-Streams
#from instruments_m import canbasic2
import random
import zlib
import string
import datetime
import binascii
import hashlib
import gc
import sys
#from box import *

from lib.doip_low_level_if.doipclient import *

RETVAL_READY = 0
RETVAL_FAILED = 1
RETVAL_INTERRUPTED = 2

##
class Box(object):
    def __init__(self,test):
        pass

## --- testcase class
## --- for CAN-testcases it is required to inherit from class "FlashTestCase"
class VRTE_Flash_Prog_Lib(object):


    tp = None
    can = None
    
    #Configure the Size of the CAN Buffer / Data that can transmitted with one Segmented Message
    Buffersize = 4095
    
    switchBox = None
    
    NumberOfInterruptions = 0
    InterruptTestActiv = False

        
    def TS(self,arg1,arg2=''):
        if self.flashcedereEnv:
            return TS(arg1,arg2)
        else:
            if type(arg1)!=type(''):
                self.tp.localAssrt(True,arg2,False)
            else:
                self.tp.localAssrt(True,arg1,False)
            return 1
    def TR(self,arg1,arg2=''):
        if self.flashcedereEnv:
            return TR(arg1)
        else:
            self.TS(arg1,arg2)
    def assrt(self,arg1,arg2=''):
        if self.flashcedereEnv:
            assrt(arg1,arg2)
        else:
            self.tp.localAssrt(arg1,arg2,False)
    def __init__(self,tp,can,dut,flashConfigList,secaDll,flashcedereEnv=False):
        self.fw = []
        self.InterruptHistory = []
        self.can = can
        self.tp=tp
        self.dut=dut
        self.SecaDll = secaDll
        self.switchBox=Box(None)
        self.NumberOfInterruptionsForProgService=5
        self.flashcedereEnv=flashcedereEnv
        self.tdInterruptCount=0
        #self.flashBlockDeatils=flashBlockDeatils
        for flashConfig in flashConfigList:
            self.fw.append(flashConfig)
        
        return
    def setNumberOfInterruptionsForProgService(self,number):
        self.NumberOfInterruptionsForProgService=number
        
    def setSwitchBox(self,ComateBox):
        self.switchBox=ComateBox
        return
    
    def Req(self,request, expected ='', comment = ' ', strc = TL_ALL):

       self.tp.send(hex = request , note = comment,trc = strc)
       response = self.tp.receive(template = expected,trc = strc )
       return response
    
    def ReqState(self,request, expected ='', comment = ' ', strc = TL_SUCCESS):

       self.tp.send(hex = request , note = comment,trc = strc)
       response = self.tp.receive(template = expected , skip=False,trc = strc)
       return response.outcome.ok

    def ReqFunc(self,request, expected ='', comment = ' ', strc = TL_SUCCESS):
        """
        Functinal request
        """
       
        response=None
        if expected!="NO_ANSWER":
           self.tp.send(hex = request , note = comment,trc = strc,ecu_logical_address=0xe000)
           response = self.tp.receive(template = expected , skip=False)
        else:
           self.can.flush()
           self.tp.send(hex = request , note = comment,trc = strc,ecu_logical_address=0xe000)
           response = self.can.receive(template = ">", timeout = 0.1, note = ('Resp. to functional request '+comment), skip=True, trc=TL_NONE)
           if (response.outcome.ok == False):
                self.assrt(True,'No answer was expected and no answer was received')
                response=True
           else:
                self.assrt(False,'No answer was expected and answer was received : %s'%response.hex)
                response=False
                
        return response    
    
    def getTesterIdentification(self):
        return '112233445566778899001122334455%0.2x'%random.randint(1,255)

    def getDate(self):
        t=time.localtime()
        date="%.2d"%t[2]
        date="%.2X%0.2X"%(ord(date[0]),ord(date[1]))
        month="%.2d"%t[1]
        month="%.2X%0.2X"%(ord(month[0]),ord(month[1]))
        year="%.4d"%t[0]
        year="%.2X%0.2X%.2X%0.2X"%(ord(year[0]),ord(year[1]),ord(year[2])+1,ord(year[3]))
        timeStr=date+month+year
        return timeStr

    def createFingerprint(self):
        
        return self.getDate() + self.getTesterIdentification()
        
    def ProgramFlashInterrupted(self, NumberOfFlashware = 0):
        """
        """
        if len(self.fw)>NumberOfFlashware:
            count=1
            self.InterruptTestActiv = True
            try:
                reportFilePath=os.path.join(os.path.split(self.tp.getLogFilePath())[0],'test_report_Interrupt_Test_%d.html'%count)
                self.tp.setReportFileName(reportFilePath,True)
            except:
                #raise
                pass
            TS_level=self.TS('Flash programming Interrupt Test : %d'%count)
            r=self.ProgramFlash(NumberOfFlashware,TS_level,compression=False)
            while count<25:#count(RETVAL_INTERRUPTED == r) or (RETVAL_FAILED == r):
                try:
                    reportFilePath=os.path.join(os.path.split(self.tp.getLogFilePath())[0],'test_report_Interrupt_Test_%d.html'%count)
                    self.tp.setReportFileName(reportFilePath,True)
                except:
                    #raise
                    pass
                TS_level=self.TS('Flash programming Interrupt Test : %d'%count)
                try:
                    r=self.ProgramFlash(NumberOfFlashware,TS_level,compression=False)
                except:
                    pass
                #pass
                count+=1
            self.InterruptTestActiv = False
        else:
            raise 'NumberOfFlashware value is out of range'
        return
    
    def eraseBlock(self, blockId):
        """
        """
        totalEraseTime=1
        if blockId==0: #CB
                totalEraseTime=3
        elif blockId==1: #ASW
                totalEraseTime=7
        elif blockId==2: #DS
                totalEraseTime=4
        
        t=time.time()
        #self.tp.send(hex = "31 01 FF 00 01 %02X"%(blockId) , note = 'Erasing of the Block %02d'%(blockId))
        self.tp.send(hex = "31 01 FF 00 %02X"%(blockId) , note = 'Erasing of the Block %02d'%(blockId))
##        for i in range(0,self.NumberOfInterruptionsForProgService):
##            delayTime=(float(random.randint(1,100))*totalEraseTime)/100.0
##            #print 'delayTime : %f'%delayTime
        if(self.InterruptSequence(SId = 0x31,SequenceId = 0,ModuleId=blockId,IndividualNumber=0,delayTime=0)):return RETVAL_INTERRUPTED
        response = self.tp.receive(template = '7101FF0000' , skip=False)
        self.assrt(True,'Erase time for block ID %d :  %f'%(blockId,time.time()-t))
        if  not response.outcome.ok:
            return RETVAL_FAILED
        return RETVAL_READY

    def CheckMemoryBlock(self, blockId,NRC=None):
        """
        """
        totalEraseTime=1
        if blockId==0: #CB
                totalEraseTime=0.1
        elif blockId==1: #ASW
                totalEraseTime=0.5
        elif blockId==2: #DS
                totalEraseTime=0.5
        
        
        self.tp.send(hex = "31 01 02 02 01 %02X"%(blockId) , note = 'Check Memory of the Block %02d'%(blockId))
        for i in range(0,self.NumberOfInterruptionsForProgService):
            delayTime=(float(random.randint(1,100))*totalEraseTime)/100.0
            #print 'delayTime : %f'%delayTime
            if(self.InterruptSequence(SId = 0x310202,SequenceId = 0,ModuleId=blockId,IndividualNumber=i,delayTime=0)):return RETVAL_INTERRUPTED
        response=None

        if NRC==None:
            response = self.tp.receive(template = '7101020200' , skip=False)
        else:
            response = self.tp.receive(template = '7101020201' , skip=False)
            
        if  not response.outcome.ok:
            return RETVAL_FAILED
        return RETVAL_READY    
    
    def requestTransferExit(self,blockID,NRC=None):
        """
        """
        totalRTETime=1
        if blockId==0: #CB
                totalRTETime=0.1
        elif blockId==1: #ASW
                totalRTETime=0.1
        elif blockId==2: #DS
                totalRTETime=0.1
        self.tp.send(hex = "37" , note = 'requestTransferExit of the Block %02d'%(blockId))
##        for i in range(0,self.NumberOfInterruptionsForProgService):
##            delayTime=(float(random.randint(1,100))*totalRTETime)/100.0
##            #print 'delayTime : %f'%delayTime
        if(self.InterruptSequence(SId = 0x37,SequenceId = 0,ModuleId=blockId,IndividualNumber=0,delayTime=0)):return RETVAL_INTERRUPTED
        response=None
        if NRC==None:
            response = self.tp.receive(template = '77' , skip=False)
        else:
            response = self.tp.receive(template = '7F37%0.2X'%NRC , skip=False)
        if  not response.outcome.ok:
            return RETVAL_FAILED
        return RETVAL_READY

    def JumpToCB2(self):
        """
        """
        self.can.flush()
        self.tp.flush()
        self.Req('1002','5002>','StartProgrammingSession')
        self.PerformSeca(0x01)
        #WriteFingerprint
        testerNumber = self.getTesterIdentification()
        self.ReqState('2EF198'+testerNumber, '6EF198', 'Write Tester Identification')
        programmingDate = self.getDate()
        self.ReqState('2EF199'+programmingDate, '6EF199', 'Write Programming date')
        retval=self.eraseBlock(0)
        self.Req('1101','51>','Reset the ECU after CB erase So that next Power on ECu control will be in CB2')
        time.sleep(1.0)
        self.can.flush()
        self.tp.flush()
        
    def ProgramFlash(self, NumberOfFlashConfig = 0,TS_level=None,subBlocksStartAddress=None,FailureSid=None,FailureSidNRC=None,resetAfterProg=True,compression=False,checkForDriveMode=False,updateSwPart=False,nameOfImage=None):
        """
        """
        
        #Start Programming Session
        if (TS_level==None):
            TS_level=self.TS('Flash programming process')
        
        l1=self.TS(TS_level,'<font color="blue" size="+1"><b>Pre Programming Step</b></font>')
        #self.can.flush()
        #self.tp.flush()
        l2=self.TS(l1,'Start Extended Diagnostic Session')
##        self.tp.send('BA 01 00')
##        rsp=self.tp.receive('>')
##        print rsp
##        self.tp.send('BA 01 01')
##        rsp=self.tp.receive('>')
##        print rsp
##        self.tp.send('BA 02 03')
##        rsp=self.tp.receive('>')
##        print rsp
        import datetime
        allTime=time.time()
        if not self.Req('1003','5003>','StartExtendedDiagnosticMode'): return RETVAL_FAILED
        l2=self.TS(l1,'ControlDTCSettings - DTC OFF')
        #self.ReqFunc('8582','NO_ANSWER','ControlDTCSettings - DTC OFF')
        self.Req('8502','C502','ControlDTCSettings - DTC OFF')
        l2=self.TS(l1,'DisableNonDiagnosticsMessages')
        #self.ReqFunc('288101','NO_ANSWER','DisableNonDiagnosticsMessages')
        #self.Req('280101','68>','DisableNonDiagnosticsMessages')
        l2=self.TS(l1,'Read ECU Info')
        didLits=[ ['F17E','Firmware Software Identification'],
                  ['F17F','Calibration Software Identification'],
                  ['F180','Boot Software Identification'],
                  ['f181','Application Software Identification'],
                  ['f185','Application Data Fingerprint ( CGW Serial No.)'],
                  ['f18c','Part Serial Number'],
                  #['F190','Vehicle Identification Number'],
                  ['F191','Vehicle Manufacturer ECU Hardware Number (Part Number)'],
                  ['f198','Tester Serial Number Data Identifier']]
        for did,didtext in didLits:
            self.Req('22'+did,'62%s>'%did,'ECU info DID 0x%s : %s'%(did,didtext))
        #if not self.ReqFunc('8582','NO_ANSWER','ControlDTCSettings - DTC OFF'): return RETVAL_FAILED
        #if not self.ReqFunc('288101','NO_ANSWER','DisableNonDiagnosticsMessages'): return RETVAL_FAILED
        l2=self.TS(l1,'TODO: Key update')
        #self.PerformSeca(0x01)
        #TODO: Key update


        l1=self.TS(TS_level,'<font color="blue" size="+1"><b>Programming Step</b></font>')
        
        l2=self.TS(l1,'Start Extended Diagnostic Session')
        self.Req('1003','5003>','StartExtendedDiagnosticMode')
        #unlock the ECU
        l2=self.TS(l1,'Perform security access')
        self.PerformSeca(0x01)
        l2=self.TS(l1,'Write Finger print')
        #WriteFingerprint
        testerNumber = self.getTesterIdentification()
        #self.Req('2EF198'+testerNumber, '6EF198', 'Write Tester Identification')
####        programmingDate = self.getDate()
####        self.Req('2EF199'+programmingDate, '6EF199', 'Write Programming date')
##        if (self.InterruptSequence(SId = 0x2E,SequenceId = 0,ModuleId=0,IndividualNumber=0 )): return RETVAL_INTERRUPTED
        
        #Jump to ProgrammingSession
        l2=self.TS(l1,'Start Programming Session')
        self.Req('1002','5002>','StartProgrammingSession')
        if (self.InterruptSequence(SId = 0x10,SequenceId = 0,ModuleId=0,IndividualNumber=0 )): return RETVAL_INTERRUPTED
        #unlock the ECU
        l2=self.TS(l1,'Perfrom security access')
        self.PerformSeca(0x03)
        testerNumber = self.getTesterIdentification()
        #self.Req('2EF198'+testerNumber, '6EF198', 'Write Tester Identification')
##        programmingDate = self.getDate()
##        self.Req('2EF199'+programmingDate, '6EF199', 'Write Programming date')
        if (self.InterruptSequence(SId = 0x2E,SequenceId = 0,ModuleId=0,IndividualNumber=0 )): return RETVAL_INTERRUPTED
        #loop over each flash block
        #print 'offset 0x%x'%(self.fw[NumberOfFlashConfig].offset)
        flsBlkList=[]
        
        if nameOfImage!=None:
            temp=self.fw[NumberOfFlashConfig].getFlashBlockByName(nameOfImage)
            if(temp==None):
                return RETVAL_FAILED
            flsBlkList.append(temp)
        else:
            flsBlkList=self.fw[NumberOfFlashConfig].getFlashBlocks()
        for flsBlk in flsBlkList:
##            try:
##                reportFilePath=os.path.join(os.path.split(self.tp.getLogFilePath())[0],'test_report_%s.html'%flsBlk.getBlockNumber())
##                self.tp.setReportFileName(reportFilePath,True)
##            except:
##                raise
##                pass
            #EraseMemory
            l1=self.TS(TS_level,'Programming of the Memory Area : %s'%flsBlk.getBlockNumber())
            print('Start of programmig block : %s %s' %(flsBlk.getBlockNumber(),datetime.datetime.now().isoformat().split('T')[1]))
        
            # 'Loop over SubBlocks'
            for subBlk in flsBlk.subBlocks:
                l2=self.TS(l1,'Erase - the Block with ID  : %0.2X and Name: %s'%(subBlk.id,subBlk.name))
                retval=self.eraseBlock(subBlk.id)
                if (retval==RETVAL_INTERRUPTED):
                    return retval
                address=subBlk.startAddress
                length=subBlk.size
                l2=self.TS(l1,'Programming of the Block : %s - [0x%08X - 0x%08X]'%(subBlk.name,address,(address+length-1)))
                print('Programming of the Block : %s - [0x%08X - 0x%08X]'%(subBlk.name,address,(address+length-1)))
                #request Download
                DFI="00"
                if compression:
                    DFI="10"
                #self.Req('221004', '>', 'read 20ms task counter just before request Download')
                rsp=self.Req("34%s44%08X%08X"%(DFI,subBlk.id,length),"74>","request Download")
                maxLength=0xFFF
                if rsp.outcome.ok:
                    maxLength=int(rsp.hex.replace(' ','')[4:],16)
                else:
                    maxLength=0xEE00
                    #return RETVAL_FAILED
                    #pass
                print('maxLength %04X'%maxLength)
                #maxLength=3700
                if (self.InterruptSequence(SId = 0x34,SequenceId = subBlk.id,ModuleId=subBlk.getBlockNumber(),IndividualNumber=0 )): return RETVAL_INTERRUPTED
                blockSequenceCounter=1
                maxLength = maxLength-2  # subtract two bytes for service id and block sequence number
##                mem=subBlk.getMemory()
##                if compression:
##                    mem=subBlk.getCompressedMemory()
##                    length=mem.getMemorySegments()[0].getLength()
                count=0
                self.assrt(True,'TransferData Start %s ,  file path :%s'%(time.ctime(),subBlk.fileName))
##                self.assrt(True,'.............')
##                self.assrt(True,'.............')
                t=time.time()
                
                f=open(subBlk.fileName,'rb')
                #firstOne=True
                while (length>0):
                    count+=1
                    if (length>maxLength):
                            currentLength=maxLength
                    else:
                            currentLength=length
                    #kkk=datetime.datetime.now().isoformat().split('T')[1]
                    #data = mem.getMemoryBlockAtAddressAsString(address,currentLength)
                    data= f.read(currentLength)
                    if len(data)!=currentLength:
                        print('File has less data'+filePath)
                    #kkk1=datetime.datetime.now().isoformat().split('T')[1]
                    bsc = '%02X'%blockSequenceCounter
                    #print bsc
                    self.assrt(True,'Programming TransferData request count  %d   -  0x%08x  --    0x%08x  : Time Stamp %s'%(count,address,currentLength,datetime.datetime.now().isoformat().split('T')[1]))
                    tddata='36'+bsc+ (binascii.hexlify(data).decode('utf-8'))
                    if count%5001==5000:
                        print('Programming TransferData request count  %d   -  0x%08x  --    0x%08x  : Time Stamp %s'%(count,address,currentLength,datetime.datetime.now().isoformat().split('T')[1]))
##                    if firstOne:
##                        time.sleep(1.0)
##                        if (self.InterruptSequence(SId = 0x36,SequenceId = 1,ModuleId=subBlk.getBlockNumber(),IndividualNumber=0 )): return RETVAL_INTERRUPTED
##                    if blockSequenceCounter%255==2:
##                        if (self.InterruptSequence(SId = 0x36,SequenceId = 1,ModuleId=subBlk.getBlockNumber(),IndividualNumber=blockSequenceCounter )): return RETVAL_INTERRUPTED
                    #kkk2=datetime.datetime.now().isoformat().split('T')[1]
                    #self.assrt(True,'%s --- %s ---%s'%(str(kkk),str(kkk1),str(kkk2)))
                    r=self.Req(tddata, '>','TransferData',strc = TL_FAILURE)
                    if not (r.outcome.ok):
                        self.assrt(False,'Programming is failed (1) at the TransferData request count %d '%count)
                        #return RETVAL_FAILED
                    else:
                         self.assrt(True,'Programming TransferData response ok: Time Stamp %s'%(datetime.datetime.now().isoformat().split('T')[1]))

                    if (r.hex!=None) and len(r.hex)>2 and r.hex.replace(' ','')[:4]=='7F36':
                        self.assrt(False,'Programming is failed (2) at the TransferData request count %d '%count)
                        self.assrt(False,'Programming request : %s '%htmlMsg(tddata,False))
                        try:
                            self.assrt(False,'Programming response : %s '%htmlMsg(r.hex,False))
                        except:
                            pass
                        #f.close()
                        print("!!!!!!!!!!!!!!!!!!!!!!!!!!!!")
                        print("!!! ERROR occurred - exit !!!")
                        print("!!!!!!!!!!!!!!!!!!!!!!!!!!!!")
                        break
                        #return RETVAL_INTERRUPTED#RETVAL_FAILED
                        #pass
##                    
#                    if(count%10 == 0): 
#                        sys.stdout.write('.')
                    for i in range(0,self.NumberOfInterruptionsForProgService):
                        
                        if((subBlk.size/maxLength)>1):
                            try:
                                if(count==random.randint(1,int(subBlk.size/maxLength))):
                                    if (self.InterruptSequence(SId = 0x36,SequenceId = 1,ModuleId=subBlk.getBlockNumber(),IndividualNumber=i )):
                                        self.assrt(True,'Programming is interupped at the TransferData request count %d '%count)
                                        return RETVAL_INTERRUPTED
                            except:
                                import traceback
                                s=str(traceback.format_exc())
                                print(s)
                                pass
                    address = address + currentLength;
                    length = length-currentLength
                    firstOne=False
                    blockSequenceCounter=blockSequenceCounter+1
                    if (blockSequenceCounter==0x100):
                            blockSequenceCounter=0x00
                
                self.assrt(True,'TrasferData End time %s'%(time.ctime()))
                self.assrt(True,'TrasferData execution Time %s'%(str(time.time()-t)))
                if (self.InterruptSequence(SId = 0x36,SequenceId = subBlk.startAddress,ModuleId=subBlk.getBlockNumber(),IndividualNumber=(self.NumberOfInterruptionsForProgService+1) )):
                    f.close()
                    return RETVAL_INTERRUPTED            
                self.assrt(True,'TransferData finished and the requests count %d '%count)
                f.close()
                if (subBlocksStartAddress==subBlk.startAddress) and ((FailureSid==0x37) and FailureSidNRC!=None):
                       self.Req('37','7F37%02X'%FailureSidNRC,'request Transfer Exit -ve response')
                       return RETVAL_READY
                else:
                    self.Req('37','77','request Transfer Exit')
                if (self.InterruptSequence(SId = 0x37,SequenceId = address,ModuleId=subBlk.getBlockNumber(),IndividualNumber=0 )):
                    return RETVAL_INTERRUPTED
            #Request for checkroutine
                l2=self.TS(l1,'Check the programmed Block %s with ID : %0.2X'%(subBlk.name,subBlk.getBlockNumber()))
                if (subBlocksStartAddress==subBlk.startAddress) and ((FailureSid==0x31) and FailureSidNRC!=None):
                            if not self.ReqState('3101020201%02X%08X'%(subBlk.getBlockNumber(),subBlk.crc),'7101020201','Check block +ve response with failed result'):
                                return RETVAL_FAILED
                            return RETVAL_READY
                else:
                    #self.Req('3101020201%02X%08X'%(subBlk.getBlockNumber(),subBlk.crc),'7101020200','Check Memory block')
                    self.Req('31010202%08X'%(subBlk.crc),'7101020200','Check Memory block')
    ##                if not self.ReqState('3101020201%0.2X'%flsBlk.getBlockNumber(),'7101020200','Check block'): return RETVAL_FAILED
                if (self.InterruptSequence(SId = 0x31010202,SequenceId = 0,ModuleId=subBlk.getBlockNumber(),IndividualNumber=0 )):
                    return RETVAL_INTERRUPTED
                print('\nEnd of programmig block : %s' %datetime.datetime.now().isoformat().split('T')[1])
        #resetAfterProg=False
        l2=self.TS(l1,'Check Programming Dependency')
        self.Req('3101FF01','7101FF01>','Check Programming Dependency')
        print('Time Before ECU reset : %s' %datetime.datetime.now().isoformat().split('T')[1])
        print('Programming time(before reset) : seconds ->',time.time()-allTime)
        if resetAfterProg:
            
            print('ECU reset request')
            l2=self.TS(l1,'ECU reset request')
            self.Req('1101','51>','ECU reset request')
            time.sleep(100.0)
            self.assrt(False,'no ECU reset- not working')
            
            l1=self.TS(TS_level,'<font color="blue" size="+1"><b>Post Programming Step</b></font>')
            l2=self.TS(l1,'Start Extended Diagnostic Session')
            if not self.Req('1003','5003>','StartExtendedDiagnosticMode'): return RETVAL_FAILED
            l2=self.TS(l1,'EnableNonDiagnosticsMessages')
            #self.ReqFunc('288001','NO_ANSWER','EnableNonDiagnosticsMessages')
            #self.Req('280001','68>','EnableNonDiagnosticsMessages')
            l2=self.TS(l1,'ControlDTCSettings - DTC OFF')
            #self.ReqFunc('8581','NO_ANSWER','ControlDTCSettings - DTC ON')
            self.Req('8501','C5>','ControlDTCSettings - DTC ON')
            l2=self.TS(l1,'Read ECU Info')
            #didLits=['F17E','F17F','F780','f181','f185','f18c','F190','F191','f198']
            didLits=['F17E','F17F','F780','f181','f185','f18c','F191','f198']
            for did in didLits:
                self.Req('22'+did,'62%s>'%did,'ECU info DID 0x%s'%did)
            l2=self.TS(l1,'Start Default Diagnostic Session')
            if not self.Req('1001','5001>','Start Default Diagnostic Session'): return RETVAL_FAILED
            l2=self.TS(l1,'Clear DTC ')
            self.Req('14','54','Clear DTC')
            l2=self.TS(l1,'Read DTC - TODO')
            self.Req('19','>','Read DTC')

        partB=False
        if updateSwPart:
            l1=self.TS(TS_level,'Software Part request')
            self.tp.send(hex = '22F19A' , note = 'Software Part request')
            response = self.tp.receive(template = '62F19A>', note = 'Software Part response' )
            l1=self.TS(TS_level,'Software Part : %s'%response.hex[9:])
            if response.hex[9:].replace(' ','')=='01':
                self.tp.send(hex = '2EF19A00' , note = 'Software Part Writerequest - PART A activated')
                response = self.tp.receive(template = '6EF19A', note = 'Software Part response' )
            else:
                self.tp.send(hex = '2EF19A01' , note = 'Software Part Writerequest - PART B activated')
                response = self.tp.receive(template = '6EF19A', note = 'Software Part response' )
                partB=True
            
        if resetAfterProg:
            #l1=self.TS(TS_level,'Programming End')
            self.Req('1101','51>','Jump Back To ASW')
            time.sleep(2.0)
            
            if not self.ReqFunc('288101','NO_ANSWER','DisableNonDiagnosticsMessages'): return RETVAL_FAILED
            time.sleep(0.5)
            
        
        time.sleep(1.0)
        if updateSwPart:
            self.switchBox.all_off(1)
            time.sleep(1.0)
            self.switchBox.all_on(1)
            time.sleep(1.0)
            l1=self.TS(TS_level,'Software Part request')
            self.tp.send(hex = '22F19A' , note = 'Software Part request')
            response = self.tp.receive(template = '62F19A>', note = 'Software Part response' )
            l1=self.TS(TS_level,'Software Part  after Reset: %s'%response.hex[9:])
            if partB:
                self.assrt((response.hex[9:].replace(' ','')=='01'),"Software Part Writerequest - PART B activated")
            else:
                self.assrt((response.hex[9:].replace(' ','')=='00'),"Software Part Writerequest - PART A activated")
            time.sleep(1.0)
##        if checkForDriveMode:
##            l1=self.TS(TS_level,'Check Controle is  in ASW or not')
##            self.Req('37','7F3711','Check RTE is service is supported or not. DRIVE mode service is not supported.')
##        else:
##            l1=self.TS(TS_level,'Check Controle is  in CB or not')
##            rsp=self.Req('37','>','Check RTE is service is supported or not. DRIVE mode service is not supported.')
##            if rsp.outcome.ok:
##                if rsp.hex[:2]=="7F" and rsp.hex.replace(" ","")[-2:]!="11":
##                    self.assrt(True,"ECU is in CB")
##                else:
##                    self.assrt(False,"ECU is not in CB")
##                    
        return RETVAL_READY

    def InterruptSequence(self,SId,SequenceId,ModuleId,IndividualNumber,delayTime=None ):#Service ID ,Sequence Number(Before/afterSend), Module Id, IndividualNumber
       
       AutoConf = True
       BreakWithoutReset = False

       if (self.InterruptTestActiv == False):
          #print 'Interrupt Test not activ'
          return False
       
       PositionIdentifier = '%X %X %X %X'%(SId,SequenceId,ModuleId,IndividualNumber)
       self.TR('array %s'%str(self.InterruptHistory))
       if (((AutoConf)and(PositionIdentifier not in self.InterruptHistory))
            or ((AutoConf == False)and(PositionIdentifier in self.InterruptControlConfig )and(PositionIdentifier not in self.InterruptHistory))):
        
         if(BreakWithoutReset):
            print('Interrupt Programming without Reset : Position is %s'%PositionIdentifier)
            self.TR('Interrupt Programming without Reset   : Position is %s'%PositionIdentifier)
            
         else:
            print('Interrupt Programming and restart again  : Position is %s'%PositionIdentifier)
            self.TR('Interrupt Programming and restart again  : Position is %s'%PositionIdentifier)
            if delayTime!=None:
                time.sleep(delayTime)
                self.switchBox.kl15_off(2)
                self.switchBox.kl30_off(2)
                self.switchBox.kl30_on(2)
                self.switchBox.kl15_on(2)
                #self.switchBox.kl30_reset(1,1)
            else:
                self.switchBox.kl15_off(2)
                self.switchBox.kl30_off(2)
                self.switchBox.kl30_on(2)
                self.switchBox.kl15_on(2)
                
                #self.switchBox.kl30_reset(1,1)
            #self.tp.receive(template = '>' ,trc = TL_NONE,timeout = 0.1, skip=False)
            #self.can.receive(template = '>' ,trc = TL_NONE,timeout = 0.1,  skip=False)
            self.TR('waiting for 35 seconds :Start')
            print('waiting for 35 seconds :Start')
            try:
                self.tp.close()
            except:
                pass
            self.tp.__state=0
            time.sleep(35)
            self.TR('waiting for 35 seconds  :Done')
            print('waiting for 35 seconds  :Done')
            print(self.tp.connect())
            self.tp.flush()
            #self.can.flush()
            time.sleep(0.2)
            self.NumberOfInterruptions +=1
            print('This is the %i interrupt'%self.NumberOfInterruptions)
            
         self.InterruptHistory.append(PositionIdentifier)
         return True
       else:
         return False

    def PerformSeca(self, AccessMode, comment='', waitifnecessary  = True, ErrorIfAlreadyUnlocked = True):
       """
       Perfom a security access, including request seed, send Key and, if neccessary, wait for delay time

       Arguments:<BR>
       AccessMode: Access level for Security Access. e.g. 5 for 2705<BR>
       comment: String that shall be output as a teststep comment<BR>
       Returns: True if SecurityAccess Performed successfully<BR>
       """
       
       # --- get access to the ComATE Utility Library
       #prof = Winprof()

       # --- init path to the WinProf-DLL
       
       #dllpath=os.path.split(self.SecaDll)[0]
       #filename=os.path.split(self.SecaDll)[1]
       #retVal = prof.setDLL(path = dllpath, filename = filename)
##       if (retVal[0] == False):
##           self.assrt(False, retVal[1])
##       else:
##           self.assrt(True, 'Path to WinProf-DLL successfully set: %s'%self.SecaDll)

       debugactive = False
       #print AccessMode
       Request = '27 %.2X'%AccessMode
       seedRec = False
       self.tp.send(hex = Request , note = comment)
       response = self.tp.receive(template = '>' , skip=False)
       try:
          while (waitifnecessary) and (response.hex == '7F 27 37'):
             self.assrt(True,'NRC: 37; Wait for 10 Sec delay.')
             time.sleep(2.0)
             self.tp.send(hex = Request , note = comment)
             response = self.tp.receive(template = '>' , skip=False)

          if response.hex[:2] != '67':
             nrc = response.hex[6:8]
             self.assrt(False,"NRC: %s ! Security Access not Possible"%nrc)
          elif response.hex == '67 %.2X 00 00 00 00 00 00 00 00 00 00'%AccessMode:
             #seca already granted, do not call Send Key
             if ErrorIfAlreadyUnlocked == True:
                self.assrt(False, 'ECU has not been Locked!!!')
             result = True
          else:
             seedRec = True
          if seedRec == True:
             Ecuseed = response.hex[6:]
            #dummy seca 
             #key = prof.calcKey(seed = Ecuseed)
             #diag-test-app
             #key = "FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF"
             #cust-diag
             # key length 40 bytes for 20-06
             #key = "01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08"

             # key length 72 bytes since 20-08
             #key = "01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08"
             
             # key length 288 bytes
             key = "01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08"
             #key = "01 02 03 04 05 06 07 08"
             SendKey = '27 %.2X %s'%((AccessMode+1),key)
             self.tp.send(hex = SendKey , note = comment)
             response = self.tp.receive(template = '>' , skip=False)

             if response.hex[:5] == '67 %.2X'%(AccessMode+1):
                result = RETVAL_READY
       except:
          self.assrt(False,'SecurityAccess failed')
          return RETVAL_FAILED

       return RETVAL_READY

class flashSubBlock(object):
    """
    """
    def __init__ (self,id,startAddress,size,memory,compressedMemory=None,name='',crc=0,md5Value="",fileName=""):
        """
        """
        self.id=id
        self.startAddress=startAddress
        self.size=size
        self.memory=memory
        self.name=name
        self.compressedMemory=compressedMemory
        self.crc=crc
        self.md5Value=md5Value
        self.fileName=fileName
        
    def getMemory(self):
        return self.memory
    def getCompressedMemory(self):
        return self.compressedMemory
    def getBlockNumber(self):
        return self.id
    def getCrc(self):
        return self.crc
    def getMd5Value(self):
        return self.md5Value
    
class flashBlock(object):
    """
    Class that represents one SoftwareBlock
    """
    Identifier = None
    Checksum = ''
    Signature = ''
    MemorySegments = None #memory.Memory()
    fingerprint = None

    def __init__ (self,Identifier):
        """
        """
        print('Create a SoftwareBlock with Identifier:',Identifier)
        self.Identifier = Identifier
        self.subBlocks=[]
        
    def getBlockNumber(self):

        return self.Identifier

    def addSubBlock(self,subBlock):
        
        self.subBlocks.append(subBlock)
    
##        return self.MemorySegments.getMemorySegments()

class flashConfig(object):
    """
    A class that provides all information that is needed for a certain Hexfile
    """


    
    HexFileNameAndPath = ""
    def __init__ (self,MemoryLayoutDatails,offset=0,alwaysReadFromHex=False):
        #print HexFile
        #self.HexFileNameAndPath = HexFile
        self.MemoryLayoutDatails = MemoryLayoutDatails
        self.flashBlocks=[]
        self.offset=offset
        self.autoRead(alwaysReadFromHex)
        return

    def autoRead(self,alwaysReadFromHex=False):
        """
        Function to read and analyse a hexfile
        """
        for i,k in self.MemoryLayoutDatails:
            flsBlk=flashBlock(i)
            for id,name,start,size,filePath in k:
                print("Reading the File : %s"%filePath)
##                binhex=binaryhex.BinaryHex(start)
##                binhex.readFile(filePath)
##                subBlockMem=binhex.getMemory()
                
                    
##                subBlockMem.prettyStringForSegmentInformation()
##                subBlockMemComp=subBlockMem
##                size=subBlockMem.getSegmentList()[0].getLength()
                f=open(filePath,'rb')
                s=f.read()
                f.close()
                size=len(s)
                
                #print "Size %d"%size
                #crcObj=crc.CRC32()
                #crcObj.crc32SetStartValue(0l)
                #result = crcObj.crc32(start,size,subBlockMem)
                print("Start : 0x%X and Size :0x%X"%(start,size))
                result=(int(binascii.crc32(s,0))&0xffffffff)
                print("CRC32 : 0x%X"%result)
                md5Value=binascii.hexlify(hashlib.md5(s).digest())
                print("MD5: %s"%(md5Value.upper()))
                s=None
                gc.collect()
                subBlock=flashSubBlock(id,start,size,None,None,name,result,md5Value,filePath)
                flsBlk.addSubBlock(subBlock)
            self.flashBlocks.append(flsBlk)
                
##        fileName=os.path.split(self.HexFileNameAndPath)[1][:-4]
##        timestampdir = 'c:\\temp\\timestampdir_do_not_use_this_created_by_comate_test_script_'+fileName
##        # Check if the input file was already processed
##        filetime = os.path.getmtime(self.HexFileNameAndPath)
##        skipreading = False
##        if os.path.exists(timestampdir):
##            timestamp = os.path.getmtime(timestampdir)
##            if (timestamp>filetime):
##                        skipreading=True
##        if alwaysReadFromHex:
##            skipreading=False
##            try:
##                if os.path.exists(timestampdir):
##                    os.rmdir(timestampdir)
##            except:
##                pass
##        if (skipreading==False):
##            # Read the new file and compress the blocks, store the binary images to the temp directory for each memory subblock
##            hexfileHandler=intelhex.IntelHex()
##            print "read:"+self.HexFileNameAndPath
##            hexfileHandler.readFile(self.HexFileNameAndPath)
##            hexfileMemory=hexfileHandler.getMemory()
##            compress_obj=compress.Compress()
##            for SWBlockNr in self.MemoryLayoutDatails:
##                flsBlk=flashBlock(SWBlockNr)
##                for [id,start,size] in self.MemoryLayoutDatails.get(SWBlockNr):
##                    subBlockMem = memory.Memory()
##                    subBlockMemComp = memory.Memory()
##                    data=hexfileMemory.getMemoryBlockAtAddress(start+self.offset,size)
##                    subBlockMem.addMemBlock(start,data)
##                    subBlockMem.addMemBlock(start+len(data),''.join(['%02X'%(0x00) for i in range(start+len(data),start+size)]))
##                    
##                    subBlockMemComp=compress_obj.compressMemoryRegion(subBlockMem,start,size)
##                    subBlock=flashSubBlock(id,start,size,subBlockMem,subBlockMemComp)
##                    flsBlk.addSubBlock(subBlock)
##                    #store file with binary  data
##                    binfileHandler=binaryhex.BinaryHex(start)
##                    binfileHandler.setMemory(subBlockMem)
##                    subblockfilename = "c:\\temp\\%s_0x%8X_0x%8X_%s.bin"%(id,start,start+size-1l,fileName)
##                    if os.path.exists(subblockfilename):
##                            os.remove(subblockfilename)
##                    binfileHandler.writeFile(subblockfilename)
##                    #store file with binary compressed data
##                    binfileHandler1=binaryhex.BinaryHex(start)
##                    binfileHandler1.setMemory(subBlockMemComp)
##                    subblockfilename = "c:\\temp\\%s_0x%8X_0x%8X_%s_comp.bin"%(id,start,start+size-1l,fileName)
##                    if os.path.exists(subblockfilename):
##                            os.remove(subblockfilename)
##                    binfileHandler1.writeFile(subblockfilename)
##                self.flashBlocks.append(flsBlk)
##            #set timestamp for later comparision
##            if os.path.exists(timestampdir):
##                    os.removedirs(timestampdir)
##            os.mkdir(timestampdir)
##        else:
##            print "reading existing binary files"
##            for SWBlockNr in self.MemoryLayoutDatails:
##                flsBlk=flashBlock(SWBlockNr)
##                for [id,start,size] in self.MemoryLayoutDatails.get(SWBlockNr):
##                    # read already created binary files
##                    binfileHandler=binaryhex.BinaryHex(start)
##                    subblockfilename = "c:\\temp\\%s_0x%8X_0x%8X_%s.bin"%(id,start,start+size-1l,fileName)
##                    binfileHandler.readFile(subblockfilename)
##                    subBlockMem=binfileHandler.getMemory()
##                    binfileHandlerComp=binaryhex.BinaryHex(start)
##                    subblockfilename = "c:\\temp\\%s_0x%8X_0x%8X_%s_comp.bin"%(id,start,start+size-1l,fileName)
##                    binfileHandlerComp.readFile(subblockfilename)
##                    subBlockMemComp=binfileHandlerComp.getMemory()
##                    subBlock=flashSubBlock(id,start,size,subBlockMem,subBlockMemComp)
##                    flsBlk.addSubBlock(subBlock)
##                self.flashBlocks.append(flsBlk)
       
    def addFlashBlock(self, BlockIdentifier, BlockMemory, Checksum = '', Signature = ''):
       """
       """
       newSWBlock = SoftwareBlock(BlockIdentifier)
       newSWBlock.MemorySegments = BlockMemory
       newSWBlock.Checksum = Checksum
       newSWBlock.Signature = Signature
       self.softwareBlocks.append(newSWBlock)
       
    def setMemoryCell(self,address,value):
        """
        """
        for flsBlk in self.flashBlocks:
            for subBlock in flsBlk.subBlocks:
                if address>=subBlock.startAddress and address<=(subBlock.startAddress+subBlock.size-1):
                    subBlock.memory.setByteAtAddress(address,value)
                    return True
        return False
    
    def getMemoryCell(self,address):
        """
        """
        for flsBlk in self.flashBlocks:
            for subBlock in flsBlk.subBlocks:
                if address>=subBlock.startAddress and address<=(subBlock.startAddress+subBlock.size-1):
                    return subBlock.memory.getByteAtAddress(address)
                    #eturn True
        return None
    
    def getFlashBlocks(self):
        return self.flashBlocks
    
    def getFlashBlockByName(self,name):
        for i in self.flashBlocks:
            if i.Identifier==name:
                return i
        return None


