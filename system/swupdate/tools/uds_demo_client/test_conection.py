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
import traceback

verbose = False
numBytesDiagAckNack=20
doipMaxRequestBytes=65535 # 0xFFFF


def U16ToByteArray(u16):
    res=bytearray([(u16 >> 8) & 0xFF, u16 & 0xFF])
    print "U16ToByteArray: u16=" + str(u16) + " -> " + binascii.hexlify(res)
    return res

def U8ToByteArray(u8):
    res=bytearray([u8 & 0xFF])
    print "U8ToByteArray: u8=" + str(u8) + " -> " + binascii.hexlify(res)
    return res 


def Trace(info, source=""):
    print "["+str(time.time())+"][" + source + "]" + info

class TestFailException(Exception):
    pass
    

class TestNode(doip.Node):
    def __init__ (self, targetIP, targetAddress, tester):
        print "TestNode:__init__"
        print "   targetIP=" + str(targetIP)
        print "   targetAddress=" + str(targetAddress)
        doip.Node.__init__(self, targetIP, U16ToByteArray(targetAddress), tester)
        self.targetIP=targetIP
        self.targetAddress=targetAddress
        

class DoipMsg():
    def __init__ (self, prot=0x02, protInv=0xFD, payloadType=0x8001, payloadLen=None, payload=bytearray(), doPrint=False):
        if payloadLen==None:
            payloadLen=len(payload)
        self.hdr=bytearray(8)
        self.hdr[0]=prot;
        self.hdr[1]=protInv;
        self.hdr[2]=((payloadType >> 8) & 0xFF);
        self.hdr[3]=((payloadType >> 0) & 0xFF);
        self.hdr[4]=((payloadLen >> 24) & 0xFF);
        self.hdr[5]=((payloadLen >> 16) & 0xFF);
        self.hdr[6]=((payloadLen >>  8) & 0xFF);
        self.hdr[7]=((payloadLen >>  0) & 0xFF);
        self.payload=payload
        if (doPrint):
            print "DoipMsg len=" + str(len(self.payload))
            print "   hdr:" + binascii.hexlify(self.hdr)
            print "   payload:" + binascii.hexlify(self.payload)
        self.data=self.hdr+self.payload
        self.message=None

    def set(self, data, message):
        self.hdr=data[0:8]
        self.payload=data[8:]
        self.data=data
        self.message=message

    def getName(self):
        if (self.message==None):
            return "Unknown"
        return self.message.payload.Name


class Tester(doip.Tester):
    def __init__ (self, testerIP, port, testerAddr, targetIP, targetAddress):
        print "Tester:__init__"
        doip.Tester.__init__(self, testerIP, port, testerAddr)
        self.testerIP=testerIP
        self.targetIP=targetIP
        self.targetAddress=targetAddress
        self.testerAddress=testerAddr

    def connectSync(self):
      self.socketTCP = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
      self.socketTCP.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
      self.socketTCP.settimeout(5)

      print "Tester:connectSync: try to connect to " + self.targetIP + ":" + str(self.port)
      self.socketTCP.connect((self.targetIP, self.port))
      self.testNode.socketTCP=self.socketTCP

    def receiveBytes(self, numBytes, timeout):
        self.socketTCP.settimeout(timeout)
        numReceived=0;
        data=bytearray();

        try:
            chunk = self.socketTCP.recv(numBytes)
            data+=chunk
        except socket.timeout as e:
            print "Tester:receiveMsg: Timeout"
            self.socketTCP.close()
            return ("Timeout", data)
        if (len(chunk)==0):
            self.socketTCP.close()
            return ("Disconnect", data)
        else:
            return ("Ok", data)
        

    def receiveMsg(self, timeout=2):
        # receive header
        allOk=False
        doipMsgBin=bytearray()
        print "Test::receiveMsg START timeout=" + str(timeout)
        (res, doipMsgBin)=self.receiveBytes(8, timeout)
        if res=="Timeout":
            print "Test::receiveMsg Timout waiting for doipHeader"
            message = doiptypes.Message(doiptypes.Timeout())
            doipMsgBin=message.payload.getDefaultData()
        elif res=="Disconnect":
            print "Test::receiveMsg Disconnect waiting for doipHeader"
            message = doiptypes.Message(doiptypes.Disconnect())
            doipMsgBin=message.payload.getDefaultData()
        else:
            payloadLen=(doipMsgBin[4]<<24) + (doipMsgBin[5]<<16) + (doipMsgBin[6]<<8) + (doipMsgBin[7])
            print "Test::receiveMsg doipHdr=" + binascii.hexlify(doipMsgBin) + " payloadLen=" + str(payloadLen)
            allOk=True
        
        if allOk:
            (res, payloadBin)=self.receiveBytes(payloadLen, timeout)
            if res=="Timeout":
                print "Test::receiveMsg Timout waiting for payload"
                message = doiptypes.Message(doiptypes.Timeout())
                doipMsgBin=message.payload.getDefaultData()
            elif res=="Disconnect":
                print "Test::receiveMsg Disconnect waiting for payload"
                message = doiptypes.Message(doiptypes.Disconnect())
                doipMsgBin=message.payload.getDefaultData()
            else:
                doipMsgBin=doipMsgBin+payloadBin
                (message, bla)=doiptypes.parseMessage(doipMsgBin)
                allOk=True
            
        print "Tester:receiveMsg:got:" + binascii.hexlify(doipMsgBin)
        doipMsg=DoipMsg(doPrint=False)
        doipMsg.set(doipMsgBin, message)
        return doipMsg


    def expectMsg(self, msgName, timeout=2, expect=None):
        print "Tester:expectMsg:" + msgName + " START"

        doipMsg=self.receiveMsg(timeout)
        res=(doipMsg.getName()==msgName)
        if expect:
            if expect.data != doipMsg.data:
                print "Tester:expectMsg: wrong data:"
                print "expected: " + binascii.hexlify(expect.data)
                print "got:      " + binascii.hexlify(doipMsg.data)
                self.tcFail("Expect "  + msgName + " : wrong content")
        print "Tester:expectMsg: END res=" + str(res)
        if not res:
            self.tcFail("Expect "  + msgName + " : wrong type")
        return (res, doipMsg)


    def send(self, doipMsg):
        # for some reason, large chunks don't make it to the target, so we split.
        print "send: " + binascii.hexlify(doipMsg.data)
        numBytes=len(doipMsg.data)
        offset=0
        print "send() START numBytes=" + str(numBytes)
        while  numBytes:
            numSend=numBytes
            if numSend > 0x4000:
                numSend=0x4000
            numBytes=numBytes-numSend
            print "send() chunk numSend=" + str(numSend)
            self.socketTCP.send(doipMsg.data[offset:offset+numSend])
            offset=offset+numSend
            time.sleep(0.1)
        print "send() DONE numBytes=" + str(numBytes)


    def connectWithRoute(self):
        print "connectWithRoute"
        self.connectSync()
        self.testNode.routingActivationReq(0x02, bytearray(4))
        data=self.expectMsg("RoutingActivationResponse")

    def getDiagMsgHeader(self, testerAddress=None, targetAddress=None):
        if testerAddress==None:
            testerAddress=self.testerAddress
        if targetAddress==None:
            targetAddress=self.targetAddress
        diagMsgHdr=bytearray();
        
        diagMsgHdr=diagMsgHdr+U16ToByteArray(testerAddress)+U16ToByteArray(targetAddress)
        return diagMsgHdr


    def tcFail(self, comment=0):
        print "#### tcFail(" + self.tcName + ")"
        traceback.print_stack(file=sys.stdout)

        raise TestFailException(str(comment))
        
    def TcPositive_DoIP_00128(self):
        self.connectWithRoute()

        # diagnostic request: product-session
        uds = bytearray([0x10, 0x60])
        self.testNode.diagnosticRequest(self.targetAddress, uds)

        doipMsg=self.expectMsg("DiagnosticMessageAck")
        doipMsg=self.expectMsg("DiagnosticMessage")
            
        time.sleep(2)
        doipMsg=self.expectMsg("Disconnect", 10)

    def TcInvalidProtocol_DoIp_00014(self):
        self.connectWithRoute()

        # diagnostic request: product-session
        self.send(DoipMsg(prot=0x05))
        
        expect=DoipMsg(payloadType=0x0000, payload=bytearray([0x00]))
        doipMsg=self.expectMsg("GenericNack", timeout=1, expect=expect)

        doipMsg=self.expectMsg("Disconnect", timeout=1)


    def TcInvalidProtocolInv_DoIp_00014(self):
        self.connectWithRoute()
        
        doipMsg=self.expectMsg("RoutingActivationResponse")

        # diagnostic request: product-session
        self.send(DoipMsg(protInv=0x02))
        
        expect=DoipMsg(payloadType=0x0000, payload=bytearray([0x00]))
        doipMsg=self.expectMsg("GenericNack", timeout=1, expect=expect)
        doipMsg=self.expectMsg("Disconnect", timeout=1)
        

    def TcInvalidPayloadType_DoIp_00016(self):
        # make sure, that rest of message is discarde to get next header
        self.connectWithRoute()

        # diagnostic request: product-session
        self.send(DoipMsg(payloadType=0xFFFF, payload=bytearray([0x00, 0x01, 0x02])))
        
        expect=DoipMsg(payloadType=0x0000, payload=bytearray([0x01]))
        doipMsg=self.expectMsg("GenericNack", timeout=1, expect=expect)

        self.testNode.routingActivationReq(0x02, bytearray(4))
        doipMsg=self.expectMsg("RoutingActivationResponse")

        doipMsg=self.expectMsg("Disconnect", timeout=10)


    def TcMessageTooLong_DoIp_00017(self):
        # make sure, that rest of message is discarde to get next header
        self.connectWithRoute()

        # too long message ffff=max uds-message 1:one byte too much
        # todo: check if we have to use cu32TCPMaxRequestSize
        self.send(DoipMsg(payloadType=0x8001, payload=bytearray(doipMaxRequestBytes  + 1)))

        expect=DoipMsg(payloadType=0x0000, payload=bytearray([0x02]))
        doipMsg=self.expectMsg("GenericNack", timeout=1, expect=expect)


    def TcMessageInvalidKenForPayloadType_DoIp_00019(self):
        # make sure, that rest of message is discarde to get next header
        self.connectSync()

        # routing activation request with 10 bytes payload (only 7 and 11 are valid
        self.send(DoipMsg(payloadType=0x0005, payload=bytearray(10)))

        expect=DoipMsg(payloadType=0x0000, payload=bytearray([0x04]))
        doipMsg=self.expectMsg("GenericNack", timeout=1, expect=expect)

        doipMsg=self.expectMsg("Disconnect", timeout=1)

    def RoutingActivationWrongSourceAddress_DoIP_00104(self):
        # make sure, that rest of message is discarde to get next header
        # error: response does not container tester-address 0x1234 (DoIP_00106)
        self.connectSync()

        wrongTesterAddress=0x1234
        errorCode=0x04
        route=0x02

        # routing activation request with wrong tester-address, error-code 0x04

        self.send(DoipMsg(payloadType=0x0005, payload=U16ToByteArray(wrongTesterAddress) + U8ToByteArray(route) + bytearray(8)))


        expect=DoipMsg(payloadType=0x0006, payload=U16ToByteArray(wrongTesterAddress) + U16ToByteArray(self.targetAddress)
                       + U8ToByteArray(errorCode) + bytearray(8))
        doipMsg=self.expectMsg("RoutingActivationResponse", expect=expect)

        doipMsg=self.expectMsg("Disconnect", timeout=1)


    def RoutingActivationWrongRoute_DoIP_00160(self):
        # make sure, that rest of message is discarde to get next header
        # error: response does not container tester-address 0x1234 (DoIP_00106)
        self.connectSync()

        errorCode=0x06
        wrongRoute=0x03

        # routing activation request with wrong tester-address, error-code 0x04

        self.send(DoipMsg(payloadType=0x0005, payload=U16ToByteArray(self.testerAddress) + U8ToByteArray(wrongRoute) + bytearray(8)))

        expect=DoipMsg(payloadType=0x0006, payload=U16ToByteArray(self.testerAddress) + U16ToByteArray(self.targetAddress)
                       + U8ToByteArray(errorCode) + bytearray(8))
        doipMsg=self.expectMsg("RoutingActivationResponse", expect=expect)

        doipMsg=self.expectMsg("Disconnect", timeout=1)



    def DiagMsgWrongSourceAddress_DoIP_00123(self):
        # NACK(0x02), close connectoin
        # check code change: now complete payload including diagMsgHeader are copied in ack.
        self.connectWithRoute()

        wrongTesterAddress=0x1234
        errorCode=0x02

        # routing activation request with wrong tester-address, error-code 0x04
        
        # diagnostic request: product-session
        uds = bytearray([0x10, 0x60])
        diagMsg=self.getDiagMsgHeader(testerAddress=wrongTesterAddress) + uds


        self.send(DoipMsg(payloadType=0x8001, payload=diagMsg))

        expect=DoipMsg(payloadType=0x8003, payload=U16ToByteArray(self.targetAddress) + U16ToByteArray(wrongTesterAddress) + U8ToByteArray(errorCode) + diagMsg)
        doipMsg=self.expectMsg("DiagnosticMessageNack", expect=expect)

        doipMsg=self.expectMsg("Disconnect", timeout=1)


    def DiagMsgWrongTargetAddress_DoIP_00124(self):
        # NACK(0x03), discard message
        self.connectWithRoute()

        wrongTargetAddress=0x1234
        errorCode=0x03

        # routing activation request with wrong tester-address, error-code 0x04
        
        # diagnostic request: long dia-message to show that whole message gets discarded
        uds = bytearray(2000)
        diagMsg=self.getDiagMsgHeader(targetAddress=wrongTargetAddress) + uds


        self.send(DoipMsg(payloadType=0x8001, payload=diagMsg))

        expect=DoipMsg(payloadType=0x8003, payload=U16ToByteArray(wrongTargetAddress) + U16ToByteArray(self.testerAddress) + U8ToByteArray(errorCode) + diagMsg[0:numBytesDiagAckNack])
        doipMsg=self.expectMsg("DiagnosticMessageNack", expect=expect)

        # diagnostic request: product-session with correct target address to show that connection is still valid
        uds = bytearray([0x10, 0x60])
        self.testNode.diagnosticRequest(self.targetAddress, uds)

        doipMsg=self.expectMsg("DiagnosticMessageAck")
        doipMsg=self.expectMsg("DiagnosticMessage")


        doipMsg=self.expectMsg("Disconnect", timeout=10)

    def DiagMsgDiagMsgTooLong_DoIP_00125(self):
        # NACK(0x04), discard message
        # todo: check if -4 is handled correctly
        self.connectWithRoute()

        errorCode=0x04

        # routing activation request with wrong tester-address, error-code 0x04
        
        # diagnostic request: long dia-message to show that whole message gets discarded
        uds = bytearray(doipMaxRequestBytes +10) # max would be doipMaxRequestBytes -4
        diagMsg=self.getDiagMsgHeader() + uds


        self.send(DoipMsg(payloadType=0x8001, payload=diagMsg[0:doipMaxRequestBytes-3]))

        expect=DoipMsg(payloadType=0x8003, payload=U16ToByteArray(self.targetAddress) + U16ToByteArray(self.testerAddress) + U8ToByteArray(errorCode) + diagMsg[0:numBytesDiagAckNack])
        doipMsg=self.expectMsg("DiagnosticMessageNack", expect=expect)


        # now try max allowed payload-len
        self.send(DoipMsg(payloadType=0x8001, payload=diagMsg[0:doipMaxRequestBytes-4]))

        expect=DoipMsg(payloadType=0x8002, payload=U16ToByteArray(self.targetAddress) + U16ToByteArray(self.testerAddress) + U8ToByteArray(0x00) + diagMsg[0:numBytesDiagAckNack])
        doipMsg=self.expectMsg("DiagnosticMessageAck", expect=expect)
        doipMsg=self.expectMsg("DiagnosticMessage")


        # diagnostic request: product-session with correct target address to show that connection is still valid
        uds = bytearray([0x10, 0x60])
        self.testNode.diagnosticRequest(self.targetAddress, uds)

        doipMsg=self.expectMsg("DiagnosticMessageAck")
        doipMsg=self.expectMsg("DiagnosticMessage")


        doipMsg=self.expectMsg("Disconnect", timeout=10)



    def DiagMsgNotActivatedRouteTargetAddress_DoIP_00127(self):
        # NACK(0x06), discard message
        self.connectSync()

# todo: when do we send 0x06, we only receive 0x02
        errorCode=0x06


        # routing activation request with wrong tester-address, error-code 0x04
        
        # diagnostic request: long dia-message to show that whole message gets discarded
        uds = bytearray(2000)
        diagMsg=self.getDiagMsgHeader() + uds


        self.send(DoipMsg(payloadType=0x8001, payload=diagMsg))

        expect=DoipMsg(payloadType=0x8003, payload=U16ToByteArray(self.targetAddress) + U16ToByteArray(self.testerAddress) + U8ToByteArray(errorCode) + diagMsg[0:numBytesDiagAckNack + 4])
        doipMsg=self.expectMsg("DiagnosticMessageNack", expect=expect)

        
        # do routing activation to check if connection is still valid
        self.testNode.routingActivationReq(0x02, bytearray(4))
        data=self.expectMsg("RoutingActivationResponse")

        doipMsg=self.expectMsg("Disconnect", timeout=10)



    def doTest(self, testFn):
        self.tcName=testFn.__name__
        try:
            testFn()
        except TestFailException as error:
            print "Cought TestFailException: " + str(error)
        
    def StartTestSequence(self):
        Trace("Tester:StartTestSequence", self.host)
        self.testNode = TestNode(targetIP, self.targetAddress, self)
        Trace("StartTestSequence: self.testNode.address=" + str(self.testNode.address))
        
        self.doTest(self.TcPositive_DoIP_00128)
        #        self.doTest(self.TcMessageTooLong_DoIp_00017)
        #        self.doTest(self.TcMessageInvalidKenForPayloadType_DoIp_00019)
        #        self.doTest(self.TcMessageInvalidKenForPayloadType_DoIp_00019)

        #        PayloadTooLargeForHandler_DoIp_00018: cannot test
        #        RoutingActivationChangedSourceAddress DoIP_00106: cannot test

        #  self.doTest(self.RoutingActivationWrongSourceAddress_DoIP_00104)

        #        self.doTest(self.RoutingActivationWrongRoute_DoIP_00160)
        #        self.doTest(self.DiagMsgWrongSourceAddress_DoIP_00123)
                self.doTest(self.DiagMsgWrongTargetAddress_DoIP_00124)
#        self.doTest(self.DiagMsgDiagMsgTooLong_DoIP_00125)
#        self.doTest(self.DiagMsgNotActivatedRouteTargetAddress_DoIP_00127)




############################################ MAIN #######################################

scriptFinished = False

# HostID string is used for fingerprint
HostID = (sys.platform + "#" + (os.name + "#" + sys.version + "#" + str(os.uname())).replace(' ', '') + "#" + time.ctime()).replace('\n', '')


port=13400
testerIP="172.17.0.6"
targetIP="172.17.0.11"

testerAddr=0x767
targetAddr=0x747

try:
    tester = Tester(testerIP, port, testerAddr, targetIP, targetAddr)
except socket.error as e:
    Trace(str(e), testerIP)
    sys.exit() # abort since communication channel cannot be established

tester.StartTestSequence()

Trace("Script completed")
