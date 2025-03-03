#!/usr/bin/python

import binascii
import time
import doip
import doiptypes
from threading import Timer

verbose = False

def Trace(info, source=""):
   if source == "":
      print "["+str(time.time())+"]" + info
   else:
      print "["+str(time.time())+"][" + source + "]" + info


class UdsNode(doip.Node):
   def __init__ (self, address, identification, tester, P2, P2ext):
      doip.Node.__init__(self, address, identification, tester)
      self.state = "Init"
      self.responsetimer = None
      self.P2 = P2
      self.P2ext = P2ext
      self.testerpresenttimer = None
      self.testerPresentTime = 4.5

   ##########   TesterPresent and Supervision ##############

   def StartTesterPresent(self):
      self.TesterPresent(True)# use the unacknowledged variant which does not change 'self.state'
      self.testerpresenttimer = Timer(self.testerPresentTime, self.StartTesterPresent)
      self.testerpresenttimer.start()

   def StopTesterPresent(self):
      if self.testerpresenttimer != None:
         self.testerpresenttimer.cancel()
         self.testerpresenttimer = None

   def StartResponseTimer(self):
      if self.testerpresenttimer != None:
         # suspend TesterPresent during message execution
         self.testerpresenttimer.cancel()
      self.responsetimer = Timer(self.P2, self.responseTimeout)
      self.responsetimer.start()

   ##########   common UDS requests ################

   def ProgrammingSession(self):
      self.state = "ProgrammingSession"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x10)
      array.append(0x02)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ExtendedSession(self):
      self.state = "ExtendedSession"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x10)
      array.append(0x03)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def BoschSession(self):
      self.state = "BoschSession"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x10)
      array.append(0x60)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSWVersion(self):
      self.state = "ReadSWVersion"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC0)
      array.append(0x04)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadHWVersion(self):
      self.state = "ReadHWVersion"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC0)
      array.append(0x05)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSerialNumber(self):
      self.state = "ReadSerialNumber"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC0)
      array.append(0x01)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSwFingerprint(self):
      self.state = "ReadSwFingerprint"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x10)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadCfgFingerprint(self):
      self.state = "ReadCfgFingerprint"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x11)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadDoipUdsVersion(self):
      self.state = "ReadDoipUdsVersion"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x14)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadGID(self):
      self.state = "ReadGID"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x00)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadAVBEntityID(self):
      self.state = "ReadAVBEntityID"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x12)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def WriteAVBEntityID(self, ID):
      self.state = "WriteAVBEntityID"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x2E)
      array.append(0xC2)
      array.append(0x12)
      array.extend(ID)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadAVBGrandmasterID(self):
      self.state = "ReadAVBGrandmasterID"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC2)
      array.append(0x15)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def WriteAVBGrandmasterID(self, ID):
      self.state = "WriteAVBGrandmasterID"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x2E)
      array.append(0xC2)
      array.append(0x15)
      array.extend(ID)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadECUName(self):
      self.state = "ReadECUName"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xC0)
      array.append(0x13)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSystemTemperature(self):
      self.state = "ReadSystemTemperature"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0x63)
      array.append(0x90)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSystemVoltage(self):
      self.state = "ReadSystemVoltage"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xB1)
      array.append(0x11)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSystemOperationTime(self):
      self.state = "ReadSystemOperationTime"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xB1)
      array.append(0x01)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def ReadSystemUptime(self):
      self.state = "ReadSystemUptime"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x22)
      array.append(0xB1)
      array.append(0x02)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def RequestSeed(self, level):
      self.state = "RequestSeed"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x27)
      array.append(level) #e.g. 0x03
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def SendKey(self, level, key, testerID):
      self.state = "SendKey"
      if verbose:
         Trace(self.state + ": " + binascii.hexlify(key), str(self.address[0]))
      array = bytearray()
      array.append(0x27)
      array.append(level)
      array.extend(key)
      array.extend(testerID)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def HardReset(self):
      self.state = "HardReset"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x11)
      array.append(0x01)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def DisableDTCSetting(self):
      self.state = "DisableDTCSetting"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x85)
      array.append(0x02)
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def CommunicationControl(self):
      self.state = "CommunicationControl"
      if verbose:
         Trace(self.state, str(self.address[0]))
      array = bytearray()
      array.append(0x28)
      array.append(0x01)
      array.append(0x00) #disable AVB and IP streams
      self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)

   def TesterPresent(self, suppressResp=False):
      if verbose:
         Trace("TesterPresent", str(self.address[0]))
      array = bytearray()
      array.append(0x3E)
      if suppressResp:
         array.append(0x80)
      else:
         array.append(0x00)
         self.state = "TesterPresent"
         self.StartResponseTimer()
      self.diagnosticRequest(self.identification.LogicalAddress, array)


   ##########   common DoIP callbacks ################

   def diagnosticResponse(self, payload, address):
      self.responsetimer.cancel()
      if payload.data[0] == 0x7f:
         if payload.data[2] == 0x78:
            #response pending, simply wait
            #Trace(self.state + "[RespPending]", str(self.address[0]))
            self.responsetimer = Timer(self.P2ext, self.responseTimeout)
            self.responsetimer.start()
         else:
            if self.testerpresenttimer != None:
               # restart TesterPresent again (was interrupted in 'self.StartResponseTimer')
               self.testerpresenttimer = Timer(self.testerPresentTime, self.StartTesterPresent)
               self.testerpresenttimer.start()
            self.diagnosticUdsReject(payload, address)
      else:
         if self.testerpresenttimer != None:
            # restart TesterPresent again (was interrupted in 'self.StartResponseTimer')
            self.testerpresenttimer = Timer(self.testerPresentTime, self.StartTesterPresent)
            self.testerpresenttimer.start()
         self.diagnosticUdsResponse(payload, address)

   def diagnosticNack(self, payload, address):
      self.responsetimer.cancel()
      Trace(self.state + ":NACK[" + doiptypes.nackRespType2Str[payload.NACK] + "]", str(self.address[0]))
      self.responseTimeout()

   def diagnosticUdsResponse(self, payload, address):
      print "diagnosticUdsResponse MUST be overridden by application!"

   def diagnosticUdsReject(self, payload, address):
      print "diagnosticUdsReject MUST be overridden by application!"

   def responseTimeout(self):
      print "responseTimeout MUST be overridden by application!"
