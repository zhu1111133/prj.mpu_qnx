#!/usr/bin/python

import sys
import time
import doip

host   = '172.17.0.6'
target = '172.17.0.11'
port   = 13400


doiptester = doip.Tester(host, port, 0xF1)

doiptester.discoverEntities(target)

time.sleep(5)


print "\nNodes:"
for (index, node) in enumerate(doiptester.nodes):
   node.entityStatusReq()
   time.sleep(1)
   print "#" + str(index) + ": " + str(node)
