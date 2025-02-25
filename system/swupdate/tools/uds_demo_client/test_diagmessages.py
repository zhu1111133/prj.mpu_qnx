#!/usr/bin/python

import sys
import time
import binascii
import doip
import doiptypes
import argparse
import os


class MyTester(doip.Tester):
   def __init__ (self,host,port,udsarray):
      doip.Tester.__init__(self, host,port,0x767)
      self.repetitions = 1
      self.targetAddr = 0x747
      self.array = udsarray

   def discoveredEntityInd(self, node):
      print ("Node: " + str(node))
      node.entityStatusReq()

   def entityStatusInd(self, node):
      print ("EntityStatus: " + str(node))
      node.powerModeReq()

   def powerModeInd(self, node):
      print ("Powermode: " + str(node))

   def entityConnectInd(self, node):
      print ("Connected: " + str(node))
      node.routingActivationReq(0x02, bytearray(4))


   def routingActivationInd(self, node, actType, respType):
      print ("RouteAct[" + hex(actType) + "]: " + doiptypes.actRespType2Str[respType])
      print ("DiagRequest[" + hex(self.testerAddr) + "/" + hex(self.targetAddr) + "]: " + str(binascii.hexlify(self.array)))
      node.diagnosticRequest(self.targetAddr, self.array)

   def diagnosticResponse(self, node, data):
      print ("DiagResp: " + str(binascii.hexlify(data)))
      if self.repetitions > 0 and (data[0] != 0x7f and data[1] != 0x78):
         self.repetitions -= 1
         print ("DiagRequest[" + hex(self.testerAddr) + "/" + hex(self.targetAddr) + "]: " + str(binascii.hexlify(self.array)))
         node.diagnosticRequest(self.targetAddr, self.array)

   def diagnosticAck(self, node, ACK):
      print ("DiagConf")

   def diagnosticNack(self, node, NACK):
      print ("DiagReject: " + hex(NACK))



def string2bytearry(mystr):
    """
    in  : string like this "31 01 11 00 B5 62 0A 04"
    out : bytarray array[0] = 0x31
          bytarray array[1] = 0x01
          ...
    """
    l_int = []
    for el in mystr.split(" "):
        l_int.append(int(el,16))
    
    array = bytearray(l_int)
    return array
    
if __name__ == "__main__":
    # only run directly from command-line, allow this script to be imported in other modules
    # host   = '172.17.0.5'
    # target = '172.17.0.111'
    # port   = 13400
    # respPend = bytearray(3)

    cmdline = argparse.ArgumentParser()
    cmdline.add_argument("--hostIP", default='172.17.0.5',help="Host IP, default value: 172.17.0.5")
    cmdline.add_argument("--targetIP", default='172.17.0.111',help="Target IP, default value: 172.17.0.111")
    cmdline.add_argument("--port", type=int, default=13400,help="Port, default value: 13400")
    cmdline.add_argument("--uds",required=False, default="31 01 11 00 0A 04",help = " this parameter ist required, it should look like this \"31 01 11 00 B5\" no trailing \"0x\"")
    args = cmdline.parse_args()
    
    myByteArray = string2bytearry(args.uds)
   
    doiptester = MyTester(args.hostIP, args.port,myByteArray)
    doiptester.discoverEntities(args.targetIP)
    time.sleep(1)

    print ("\nNodes:")
    for node in doiptester.nodes:
        print ("Connect: " + str(node))
        node.connect()
    
    time.sleep(5)
