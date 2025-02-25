#!/usr/bin/python

import os
import sys
import time
import binascii
import doip
import doiptypes
#import udstypes
import argparse
import socket
from threading import Timer


verbose = False


def Trace(info, source=""):
    print ("["+str(time.time())+"][" + source + "]" + info)



class TestNode(doip.Node):
    def __init__ (self, address, identification, tester):
        print ("TestNode:__init__")
        doip.Node.__init__(self, address, identification, tester)
        self.state = "init"
        self.maxsequencetimer = None
        self.testerpresenttimer = None
        
        #######  command sequence when node is programmed  ##########

    def ProductionSession(self):
        print ("TestNode:ProductionSession")
        self.state = "ProductionSession"
        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(0x10)
        array.append(0x60)
        self.diagnosticRequest(self.identification.LogicalAddress, array)


    def TesterPresent(self):
        print ("TestNode:TesterPresent")
        self.state = "TesterPresent"
        if verbose:
            Trace(self.state, str(self.address[0]))
            array = bytearray()
            array.append(0x3E)
            array.append(0x00)
            self.diagnosticRequest(self.identification.LogicalAddress, array)


    def ReadSWVersion(self):
        print ("TestNode:ReadSWVersion")
        self.state = "ReadSWVersion"
        DIA_C_U8_UDS_SID_ROUTINE_CONTROL=0x31
        DIA_C_U8_UDS_RTCTRL_ROUTINE_START=0x01
        DIA_C_U16_DID_RBCM_RTCTRL_GET_PROC_STAT_BY_PROCESSNAME=0xD012
#        Trace(self.state, str(self.address[0]))
        array = bytearray()
        array.append(DIA_C_U8_UDS_SID_ROUTINE_CONTROL)
        array.append(DIA_C_U8_UDS_RTCTRL_ROUTINE_START)
        array.append(DIA_C_U16_DID_RBCM_RTCTRL_GET_PROC_STAT_BY_PROCESSNAME >> 8)
        array.append(DIA_C_U16_DID_RBCM_RTCTRL_GET_PROC_STAT_BY_PROCESSNAME & 0xFF)
        array.extend("procdiagnosis_out.out")
        
#        array.append(0x22)
#        array.append(0x70)
#        array.append(0x00)
        self.diagnosticRequest(self.identification.LogicalAddress, array)

       
       
           

    ##########   common DoIP callbacks ################
    
    def diagnosticResponse(self, payload, address):
        print ("TestNode:diagnosticResponse")
        if payload.data[0] != 0x7f:
            
            ### responses
           
            if self.state == "ProductionSession":
                self.ReadSWVersion()
                
            elif self.state == "ReadSWVersion":
                ecuswversion = str(payload.data[3:len(payload.data)])
                Trace(self.state + "ECUSWVersion: received (" + ecuswversion + ") from", str(self.address[0]))
                self.testerpresenttimer = Timer(5, self.TesterPresent)
                self.testerpresenttimer.start()
                

            elif self.state == "TesterPresent":
                self.testerpresenttimer.start() # keep the channel open
            else:
                Trace(self.state + "unexpected state", str(self.address[0]))
               
               
                ### something went wrong
        else:
            Trace(self.state + " rejected [" + binascii.hexlify(payload.data) + "]", str(self.address[0]))
            self.state = "TestFailed"
            if self.testerpresenttimer != None:
                self.testerpresenttimer.cancel()
                self.testerpresenttimer = None
                if self.maxinstalltimer != None:
                    self.maxinstalltimer.cancel()
                    self.maxinstalltimer = None


    def diagnosticAck(self, payload, address):
        print ("TestNode:diagnosticAck")
        #print "["+str(time.time())+"]ACK"
        return
        
    def diagnosticNack(self, payload, address):
        print ("TestNode:diagnosticNack")
        Trace(self.state + "NACK", str(self.address[0]))
        self.state = "TestFailed"
        if self.testerpresenttimer != None:
            self.testerpresenttimer.cancel()
            self.testerpresenttimer = None
            if self.maxinstalltimer != None:
                self.maxinstalltimer.cancel()
                self.maxinstalltimer = None


class UdsTester(doip.Tester):
    def __init__ (self, host, port, testerAddr, EID, GID):
        print ("UdsTester:__init__")
        doip.Tester.__init__(self, host, port, testerAddr)
        self.targetEID = EID # [6]byte
        self.targetGID = GID # [6]byte

    def createNode(self, address, payload):
        Trace("UdsTester:createNode", str(address[0]))
        return TestNode(address, payload, self)

    def discoveredEntityInd(self, node):
        Trace("UdsTester:discoveredEntityInd:" + str(node), str(node.address[0]))
        node.entityStatusReq()

    def entityStatusInd(self, node):
        Trace("UdsTester:entityStatusInd:" + str(node), str(node.address[0]))
        node.powerModeReq()

    def powerModeInd(self, node):
        Trace("UdsTester:powerModeInd:" + str(node), str(node.address[0]))
        if node.powerMode == 0x00:
            # poll for readiness
            Timer(1, node.powerModeReq).start()
        else:
            # node is ready or power mode is not supported > continue
            node.connect()
            
    def entityConnectInd(self, node):
        Trace("UdsTester:UdsTester:Connected:" + str(node), str(node.address[0]))
        node.routingActivationReq(0x02, bytearray(4))

    def routingActivationInd(self, node, actType, respType):
        Trace("UdsTester:routingActivationInd(" + str(actType) + " (" +  hex(actType) + ")): " + doiptypes.actRespType2Str[respType], str(node.address[0]))
        # wait for all nodes to reply, sequence will be triggered from MAIN
        
                
    def StartTestSequence(self):
        Trace("UdsTester:StartTestSequence", self.host)
        if self.targetEID != None or self.targetGID != None:
            Trace("StartTestSequence: got eid or gid");
            # only one specific node shall be flashed
            for node in self.nodes:
                Trace("StartTestSequence: check node");
                if self.targetEID == node.identification.EID or self.targetGID == node.identification.GID:
                    Trace("StartTestSequence: matching");
                    node.ProductionSession()
                else:
                    Trace("StartTestSequence: not matching");
                    node.ProductionSession()
        else:
            Trace("StartTestSequence: take all nodes");
            for node in self.nodes:
                Trace("StartTestSequence: take node");
                node.ProductionSession()

############################################ MAIN #######################################
if __name__ == "__main__": # only run directly from command-line, allow this script to be imported in other modules
    #hostIF   = 'eth0'
    #hostIP   = '192.168.1.8'
    #targetIP = '192.168.1.40'
    #port     = 13400
    #respPend = bytearray(3)

    scriptFinished = False

    # HostID string is used for fingerprint
    HostID = (sys.platform + "#" + (os.name + "#" + sys.version + "#" + str(os.uname())).replace(' ', '') + "#" + time.ctime()).replace('\n', '')

    cmdline = argparse.ArgumentParser()
    cmdline.add_argument("--hostIP", default='172.17.0.5',help="Host IP, default value: 172.17.0.5")
    cmdline.add_argument("--testerAddr", default='172.17.0.111',help="Target IP, default value: 172.17.0.111")
    cmdline.add_argument("--targetIP")
    cmdline.add_argument("--EID")
    cmdline.add_argument("--GID")
    cmdline.add_argument("--port", type=int)
    args = cmdline.parse_args()

    if args.port == None:
        args.port = 13400

    if args.targetIP == None:
        args.targetIP = '255.255.255.255' # broadcast to discover all entities


    print ("")
    print ("HostID=" + HostID)
    print ("")

    try:
        doiptester = UdsTester(args.hostIP, args.port, args.testerAddr, args.EID, args.GID)
    except socket.error as e:
        Trace(str(e), args.hostIP)
        sys.exit() # abort since communication channel cannot be established

    doiptester.discoverEntities(args.targetIP)
    time.sleep(1)
    doiptester.StartTestSequence()
    time.sleep(10)

    Trace("Script completed")
