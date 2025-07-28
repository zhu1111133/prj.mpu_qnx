#!/usr/bin/python

import sys
import time
import binascii
import doip
import doiptypes

host   = '192.168.1.8'
target = '192.168.1.40'
port   = 13400

respPend = bytearray(3)

class MyTester(doip.Tester):
   def __init__ (self):
      doip.Tester.__init__(self, host,port,0xF1)
      self.repetitions = 3
      self.targetAddr = 0x4a

   def discoveredEntityInd(self, node):
      print "Node: " + str(node)
      node.entityStatusReq()

   def entityStatusInd(self, node):
      print "EntityStatus: " + str(node)
      node.powerModeReq()

   def powerModeInd(self, node):
      print "Powermode: " + str(node)

   def entityConnectInd(self, node):
      print "Connected: " + str(node)
      node.routingActivationReq(0x02, bytearray(4))

   def routingActivationInd(self, node, actType, respType):
      print "RouteAct[" + hex(actType) + "]: " + doiptypes.actRespType2Str[respType]
      array = bytearray(3)
      array[0] = 0x22
      array[1] = 0xF1
      array[2] = 0x00
      print "DiagRequest[" + hex(self.testerAddr) + "/" + hex(self.targetAddr) + "]: " + binascii.hexlify(array)
      node.diagnosticRequest(self.targetAddr, array)

   def diagnosticResponse(self, node, data):
      print "DiagResp: " + binascii.hexlify(data)
      if self.repetitions > 0 and (data[0] != 0x7f and data[1] != 0x78):
         self.repetitions -= 1
         array = bytearray(3)
         array[0] = 0x22
         array[1] = 0xF1
         array[2] = 0x00
         print "DiagRequest[" + hex(self.testerAddr) + "/" + hex(self.targetAddr) + "]: " + binascii.hexlify(array)
         node.diagnosticRequest(self.targetAddr, array)

   def diagnosticAck(self, node, ACK):
      print "DiagConf"

   def diagnosticNack(self, node, NACK):
      print "DiagReject: " + hex(NACK)




doiptester = MyTester()

doiptester.discoverEntities(target)

time.sleep(1)


print "\nNodes:"
for node in doiptester.nodes:
   print "Connect: " + str(node)
   node.connect()

time.sleep(5)
