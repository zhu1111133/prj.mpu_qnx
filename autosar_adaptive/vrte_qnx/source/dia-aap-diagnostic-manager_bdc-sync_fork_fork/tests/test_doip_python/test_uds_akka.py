# -*- coding: utf-8 -*-
"""
Created on Tue Sep  4 12:54:17 2018

@author: ngq6si
"""
import test_uds
import time
import argparse
import socket
import sys

def Trace(info, source=""):
    print "["+str(time.time())+"][" + source + "]" + info

class Node_UDS(test_uds.TestNode):
    def __init__ (self, address, identification, tester):
        print "Node_UDS:__init__"
        test_uds.TestNode.__init__(self,address, identification, tester)
        self.state = "init"
        self.maxsequencetimer = None
        self.testerpresenttimer = None
    
    def ProductionSession(self):
        print "Node_UDS:ProductionSession"
        self.state = "ProductionSession"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x60)        
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
### UDS request messages
    def ReadDataByIdentifier(self):
        print "Node_UDS:ReadDataByIdentifier"
        self.state = "ReadDataByIdentifier"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x22)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def DiagnosticSessionControl_Extension(self):
        print "Node_UDS:DiagnosticSessionControl_Extension"
        self.state = "DiagnosticSessionControl_Extension"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x03)
        self.diagnosticRequest(self.identification.LogicalAddress, array)

    def RoutineControl_CheckProgramCheckPrecondition(self):
        print "Node_UDS:RoutineControl_CheckProgramCheckPrecondition"
        self.state = "RoutineControl_CheckProgramCheckPrecondition"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x31)    
        array.append(0x01)    
        array.append(0x03)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def ControlDTCSetting_DTCSettingON(self):
        print "Node_UDS:ControlDTCSetting_DTCSettingON"
        self.state = "ControlDTCSetting_DTCSettingON"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x85) 
        array.append(0x02) 
        self.diagnosticRequest(self.identification.LogicalAddress, array)

    def CommunicationControl_DisableNonDiagnosticCommunication(self):
        print "Node_UDS:CommunicationControl_DisableNonDiagnosticCommunication"
        self.state = "CommunicationControl_DisableNonDiagnosticCommunication"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x28)    
        array.append(0x01)    
        array.append(0x01)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def DiagnosticSessionControl_ProgramSession(self):
        print "Node_UDS:DiagnosticSessionControl_ProgramSession"
        self.state = "DiagnosticSessionControl_ProgramSession"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x02)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def SecurityAccess_RequestSession(self):
        print "Node_UDS:SecurityAccess_RequestSession"
        self.state = "SecurityAccess_RequestSession"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x27) 
        array.append(0x11)
        self.diagnosticRequest(self.identification.LogicalAddress, array)

    def SecurityAccess_TransferKey(self):
        print "Node_UDS:SecurityAccess_TransferKey"
        self.state = "SecurityAccess_TransferKey"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x27) 
        array.append(0x12)   
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def WriteByIdentifier_WriteFingerPrint(self):
        print "Node_UDS:WriteByIdentifier_WriteFingerPrint"
        self.state = "WriteByIdentifier_WriteFingerPrint"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x2E)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def RoutineControl_EraseMemory(self):
        print "Node_UDS:RoutineControl_EraseMemory"
        self.state = "RoutineControl_EraseMemory"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x31)  
        array.append(0x01)  
        array.append(0xFF)  
        array.append(0x00)  
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def RequestDownload(self):
        print "Node_UDS:RequestDownload"
        self.state = "RequestDownload"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x34)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def TransferData(self):
        print "Node_UDS:TransferData"
        self.state = "TransferData"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x36)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)

    def RequestTrasferExit(self):
        print "Node_UDS:RequestTrasferExit"
        self.state = "RequestTrasferExit"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x37)    
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def RoutineControl_CheckMemory(self):
        print "Node_UDS:RoutineControl_CheckMemory"
        self.state = "RoutineControl_CheckMemory"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x31) 
        array.append(0x01) 
        array.append(0x02)
        array.append(0x02)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def ECUReset(self):
        print "Node_UDS:ECUReset"
        self.state = "ECUReset"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x11)    
        array.append(0x01)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def CommunicationControl_EnableNonDiagCommunication(self):
        print "Node_UDS:CommunicationControl_EnableNonDiagCommunication"
        self.state = "CommunicationControl_EnableNonDiagCommunication"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x28)
        array.append(0x00)
        array.append(0x00)
        self.diagnosticRequest(self.identification.LogicalAddress, array)

    def ControlDTCSetting_DTCSettingOFF(self):
        print "Node_UDS:ControlDTCSetting_DTCSettingOFF"
        self.state = "ControlDTCSetting_DTCSettingOFF"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x85)
        array.append(0x01)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def DiagnosticSessionControl_DefaultSession(self):
        print "Node_UDS:DiagnosticSessionControl_DefaultSession"
        self.state = "DiagnosticSessionControl_DefaultSession"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x01)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
### CAl diagnostic message
        
    def SoftwareVersionInformation(self):
        print "Node_CAL:SoftwareVersionInformation"
        self.state = "SoftwareVersionInformation"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x0f)
        array.append(0x15)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def TesterPresent(self):
        print "Node_CAL:TesterPresent"
        self.state = "TesterPresent"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x3e)
        array.append(0x00)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def SessionDefaultReqest(self):
        print "Node_CAL:SessionDefaultReqest"
        self.state = "SessionDefaultReqest"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x01)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def SessionProgrammingRequest(self):
        print "Node_CAL:SessionProgramming"
        self.state = "SessionProgramming"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x02)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        
    def SessionExtendedRequest(self):
        print "Node_CAL:SessionExtendedRequest"
        self.state = "SessionExtendedRequest"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x03)
        self.diagnosticRequest(self.identification.LogicalAddress, array)
        

        
    def listCallingTest(self):
        time.sleep(1)
        self.ReadDataByIdentifier()
        time.sleep(1)
        self.DiagnosticSessionControl_Extension()
        time.sleep(1)
        self.RoutineControl_CheckProgramCheckPrecondition()
        time.sleep(1)
        self.ControlDTCSetting_DTCSettingON()
        time.sleep(1)
        self.CommunicationControl_DisableNonDiagnosticCommunication()
        time.sleep(1)
        self.DiagnosticSessionControl_ProgramSession()
        time.sleep(1)
        self.SecurityAccess_RequestSession()
        time.sleep(1)
        self.SecurityAccess_TransferKey()
        time.sleep(1)
        self.WriteByIdentifier_WriteFingerPrint()
        time.sleep(1)
        self.RoutineControl_EraseMemory()
        time.sleep(1)
        self.RequestDownload()
        time.sleep(1)
        self.TransferData()
        time.sleep(1)
        self.RequestTrasferExit()
        time.sleep(1)
        self.RoutineControl_CheckMemory()
        time.sleep(1)
        self.ECUReset()
        time.sleep(1)
        self.CommunicationControl_EnableNonDiagCommunication()
        time.sleep(1)
        self.ControlDTCSetting_DTCSettingOFF()
        time.sleep(1)
        self.DiagnosticSessionControl_DefaultSession()
    #===============================end
        
class Tester_UDS(test_uds.UdsTester):
    def __init__ (self, host, port, testerAddr, EID, GID):
        print "Tester_UDS:__init__"
        test_uds.UdsTester.__init__(self, host, port, testerAddr, EID, GID)
        
    def createNode(self, address, payload):
        Trace("Tester_UDS:createNode", str(address[0]))
        return Node_UDS(address, payload, self)
        
    def StartTestSequence(self):
        Trace("UdsTester:StartTestSequence", self.host)
        if self.targetEID != None or self.targetGID != None:
            Trace("StartTestSequence: got eid or gid");
            # only one specific node shall be flashed
            for node in self.nodes:
                Trace("StartTestSequence: check node");
                if self.targetEID == node.identification.EID or self.targetGID == node.identification.GID:
                    Trace("StartTestSequence: matching");
                else:
                    Trace("StartTestSequence: not matching");
                node.ProductionSession()
                node.listCallingTest()
        else:
            Trace("StartTestSequence: take all nodes");
            for node in self.nodes:
                Trace("StartTestSequence: take node");
                node.ProductionSession()
                node.listCallingTest()
        
############################################ MAIN #######################################

#scriptFinished = False

# HostID 
HostID = "test for fun"
#HostID = (sys.platform + "#" + (os.name + "#" + sys.version + "#" + str(os.uname())).replace(' ', '') + "#" + time.ctime()).replace('\n', '')

if __name__ == "__main__": # only run directly from command-line, allow this script to be imported in other modules

   cmdline = argparse.ArgumentParser()
   cmdline.add_argument("hostIP")
   cmdline.add_argument("testerAddr", type=int)
   cmdline.add_argument("--targetIP")
   cmdline.add_argument("--EID")
   cmdline.add_argument("--GID")
   cmdline.add_argument("--port", type=int)
   args = cmdline.parse_args()

   if args.port == None:
       args.port = 13400

   if args.targetIP == None:
       args.targetIP = '255.255.255.255' # broadcast to discover all entities


   print ""
   print "HostID=" + HostID
   print ""

   try:
       doiptester = Tester_UDS(args.hostIP, args.port, args.testerAddr, args.EID, args.GID)
   except socket.error as e:
       Trace(str(e), args.hostIP)
       sys.exit() # abort since communication channel cannot be established

   doiptester.discoverEntities(args.targetIP)
   time.sleep(1)
   doiptester.StartTestSequence()
   time.sleep(10)

   Trace("Script completed")
