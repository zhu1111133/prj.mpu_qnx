########################################################################################################################
# \file
#
# \brief  taken over from Shrikants 'Garagtest'
#
# \copyright  (c) 2020 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
##import argparse
import socketserver
import binascii
import socket
import threading
import re
from . import doip
from . import debug
from . debug import dprint
import sys
import time
import datetime
import os
import traceback
import struct
try:
    from testcases_m import assrt #,TR
except:
    pass

#from lib.dia_debug import ScopeTrace

TB_ERROR = 0
TB_FAILURE = 1
TB_SUCCESS = 2
TB_TRACE = 3
TB_CUSTOMER = 16
TR_NONE = 0
TR_ERROR = 1 << TB_ERROR
TR_FAILURE = 1 << TB_FAILURE
TR_SUCCESS = 1 << TB_SUCCESS
TR_TRACE = 1 << TB_TRACE
trace_levels = (0, TR_ERROR, TR_ERROR + TR_FAILURE, TR_ERROR + TR_FAILURE + TR_SUCCESS, TR_ERROR + TR_FAILURE + TR_SUCCESS + TR_TRACE)
TL_NONE = trace_levels[0]
TL_ERROR = trace_levels[1]
TL_FAILURE = trace_levels[2]
TL_SUCCESS = trace_levels[3]
TL_TRACE = trace_levels[4]
TL_ALL = -1

#flashcedereEnv=False
TEST_EQUIPMENT_LOGICAL_ADDRESS = 0x0767
MAX_RECV_BUF_SIZE = 0x1000

Connections = []  # TODO: should be passed between classes and TCP\UDP handles via args
Events = {}  # TODO: should be passed between classes and TCP\UDP handles via args
##class ThreadedUDPServer(SocketServer.ThreadingMixIn, SocketServer.UDPServer):
##    pass
##    #def __init__(self, server_address, RequestHandlerClass, events, bind_and_activate=True):
##    #    SocketServer.UDPServer.__init__(self, server_address, RequestHandlerClass, bind_and_activate)
##    #    self.__events = events


class DoipClientUDPRequestsHandler(socketserver.BaseRequestHandler):
    """
    This class works similar to the TCP handler class, except that
    self.request consists of a pair of data and client socket, and since
    there is no connection the client address must be given explicitly
    when sending data back via sendto().
    """
    def handle(self):
        """
        Handles udp doip message receiving from doip entity
        """
        data = self.request[0].strip()
        socket_info = self.request[1]
        #print "client {} wrote:".format(self.client_address[0])
        doip_msg = doip.DoIPMessage(data)
        #TODO: create the great switch handler
        mg = doip.DoIPMessageGenerator()
        if doip_msg.payload_type == doip.DOIP_PAYLOAD_TYPES.VEHICLE_ANNOUNCEMENT_IDENTIFICATION_RESPONSE:
            info = mg.handleVehicleAnnouncement(doip_msg, self.client_address)
            for i in Connections:
                if i.vin is info.vin:
                    Connections.remove(i)
                    break

            Connections.append(info)
            Events[doip.DOIP_PAYLOAD_TYPES.VEHICLE_ANNOUNCEMENT_IDENTIFICATION_RESPONSE].set()

def get_time():
    return datetime.datetime.now().isoformat().split('T')[1]

def splitMsg(msg,splitLength=8):

    s = ''
    result=[]
    msg=msg.replace(' ','')
    count=0
    for i in range(0,len(msg),2):
        s+= msg[i:i+2]+' '
        count+=1
        if count==splitLength:
            result.append(s[:-1])
            s=''
            count=0
    if s!='':
        result.append(s[:-1])
    return result

def stringMsg(msg):
    s = ''
    try:
        msg=msg.replace(' ','')
        for i in range(0,len(msg),2):
            s+= msg[i:i+2].upper()+' '
    except:
        s=msg
    return s

def htmlMsg(msg, flashcedereEnv=True):
    """param: msg = string"""
    s=''
    msg=msg.replace(' ','')
    splitLength=32
    if(flashcedereEnv):
        splitLength=8
    for i in splitMsg(msg,splitLength):
        #print i
        s=s+i+'<BR>'
    return s[:-4]

def getHtmlText(id='',msg='',timeStamp='',note='',flashcedereEnv=True):
    if(timeStamp==''):
        timeStamp='%s'%get_time()
    return '\n\t<table border="1" width="100'+'%'+'"><tr class="elm"><td class="id">%s</td><td class="data">%s</td><td class="time">%s</td><td class="note">%s</td></tr></table>' % (id, htmlMsg(msg,flashcedereEnv), timeStamp, note)

def getReportTableHeader():
    return '<table  border="1" width="100'+'%'+'"><colgroup><col width="17'+'%'+'"><col><col width="17'+'%'+'"></colgroup><tr><td class="headline bold14center">Number</td><td class="headline bold14center">Report File name</td><td class="headline bold14center">Test Result</td></tr></table>'

def getReportFinalText(num,fileName,result,count):
    vclass='vdtS'
    vString="SUCCESS"
    if result==1:
        vclass='vdtF'
        vString="FAILURE"
        fileName+='<BR> (FAILURE count : %d)'%count
    elif result==2:
        vclass='vdtE'
        vString="ERROR"
        if count>0:
            fileName+='<BR> (FAILURE count : %d)'%count

    return '<table  border="1" width="100'+'%'+'"><colgroup><col width="17'+'%'+'"><col><col width="17'+'%'+'"></colgroup><tr><td>%d</td><td>%s</td><td class="vdt %s">%s</td></tr></table>'%(num,fileName,vclass,vString)

def getReceiveHtmlText(id='',msg='',timeStamp='',note='',expectedMsg='',flashcedereEnv=True):
    if(timeStamp==''):
        timeStamp='%s'%get_time()
    return '\n\t<table border="1" width="100'+'%'+'"><tr class="elm"><td class="id"></td><td class="data">%s</td><td class="time"></td><td class="note">Expected Result</td></tr><tr class="elm"><td class="id">%s</td><td class="data">%s</td><td class="time">%s</td><td class="note">%s</td></tr></table>'%(expectedMsg,id,htmlMsg(msg,flashcedereEnv),timeStamp,note)


TCP_CLIENT_ST_OFFLINE = 0x00
TCP_CLIENT_ST_ROUTING_RESP = 0x01
TCP_CLIENT_ST_ONLINE = 0x02
TCP_CLIENT_ST_DM_REQ = 0x03
TCP_CLIENT_ST_DM_RESP = 0x04
TCP_CLIENT_ST_DM_RESPPENDING = 0x05
TCP_CLIENT_ST_ALIVECHECK = 0x06
class tempId(object):
    def __init__(self):
        self.trace_ids=None
        self.trace_format=None
        self._tcstats=None
        self.start_time=None
        self.trace_filename=''
    def get_trace(self,timer_expiration=None):
        return None
    def start_trace(self, trace_filename, tx_id, start_time, _tcstats, trace_format):
        return None

class tempServices(object):
    def __init__(self,dp):
        self.dp=dp
        self.st_min=0.02
        self.tx_id=0.02
        self.bs_max=0.02
        self.__p2=0.02
        self.__p2_delta=0.02
        self.__p2_star=0.02
        self.__p2_star_delta=0.02
        self.frame_padding=0.02
        self.rx_ids=0.02
        self.active =False
        self._trace=None
        self.handle_response_pending=True

    def get_p2(self):
        return self.__p2

    def set_p2(self, p2):
        self.__p2=p2/1000000000.0
        self.dp.setP2(self.__p2)

    def get_p2_delta(self):
        return self.__p2_P3_Delta

    def set_p2_delta(self, p2_delta):
        self.__p2_delta=p2_delta/1000000000.0
        self.dp.__p2_P3_Delta=self.__p2_delta

    def get_p2_star(self):
        return self.__p2Star

    def set_p2_star(self, p2_star):
        self.__p2Star=p2_star/1000000000.0
        self.dp.__p2Star=self.__p2Star

    def get_p2_star_delta(self):
        return self.__p2_star_delta

    def set_p2_star_delta(self, p2_star_delta):
        self.__p2_star_delta=p2_star_delta/1000000000.0
        self.dp.__p2_P3_Delta=self.__p2_star_delta
    def deactivate_channels(self):
        pass
    def get_timer_expiration(self):
        return 1.0
    def get_trace(self, timer_expiration=None):
        return None
    #def handle_response_pending(self):

    p2 = property(get_p2, set_p2)
    p2_delta = property(get_p2_delta, set_p2_delta)
    p2_star_delta = property(get_p2_star_delta, set_p2_star_delta)
    p2_star = property(get_p2_star, set_p2_star)

class DoipClient(object):
    """
    Doip client class is an example class for doip communication.
    It'll create requests and expect logical responses.
    Mimics the "Test equipment" described on ISO-13400
    """
    def __enter__(self):
        print('enter called')
        pass

    def __exit__(self, exception_type, exception_value, traceback):
        print('exit called')
        self.generateReport()
        pass

    def __init__(self, ip=None, port=None,tester_logical_address=None,max_rx_buf_size=4096,logFilePath=None,autoRestartErrorCount=3,ecu_functional_logical_address=None,flashcedereEnv=True,routeActivationType=doip.ROUTING_ACTIVATION_TYPES.DEFAULT,routeActRsvMfData=None,logWriteImmediate=True):
        self.__port = port
        self.__ip_address = ip
        self.__announcement_event = threading.Event()
        self.__tcp_sock=None
        self.__dmg = doip.DoIPMessageGenerator()
        self.__state=TCP_CLIENT_ST_OFFLINE
        self.__ecu_logical_address=0x0001
        self.__ecu_functional_logical_address=self.__ecu_logical_address
        if ecu_functional_logical_address!=None:
            self.__ecu_functional_logical_address=ecu_functional_logical_address
        self.__tester_logical_address=tester_logical_address
        self.__max_rx_buf_size=max_rx_buf_size
        self.__p2=0.05
        self.__p2_P3_Delta=3.00
        self.__p2Star=None
        self.__p3Max=5.0
        self.__p3Min=0.0
        self.setP2Star(self.__p3Max)
        self.__logFirstTime=True
        self.__logFilePath=None
        self.__logFileHandle=None
        self.services={'receive':tempServices(self),'send':tempServices(self),'busload_detection':tempServices(self)}
        self._M_tx_protocol=tempId()
        self._M_rx_protocol=tempId()
        self.prr=True
        self.prrResponse=None
        self.errCount=0
        self.autoRestartErrorCount=autoRestartErrorCount
        self.flashcedereEnv=flashcedereEnv
        self.routeActivationType=routeActivationType
        self.routeActRsvMfData=routeActRsvMfData
        self.reportDeatils=[]
        self.reportFileCount=0
        self.testData=''
        self.logWriteImmediate=logWriteImmediate
        if not flashcedereEnv:
            self.setReportFileName(logFilePath)


        #pass

    def get_tester_logical_address(self):
       return self.__tester_logical_address

    def get_ecu_logical_address(self):
       return self.__ecu_logical_address

    def generateReport(self):

        if not self.logWriteImmediate:

            totalFiles=len(self.reportDeatils)
            index=0
            reportTable=[]
            allFinalReport='\n'

            while index <totalFiles:

                logFile,s1 =self.reportDeatils[0]
                s=""
                for sr in s1:
                    s+=sr
                try:
                    failuerCount=s.count('rvdtF')
                    errCount=s.count('rvdtE')
                    result=0
                    finalS='\n'
                    if(errCount>1):
                        result=2
                    elif(failuerCount>1):
                        result=1
                    finalS=getReportFinalText(index+1,logFile,result,failuerCount-1)
                    allFinalReport+=finalS
                    reportTable.append([finalS])
                    s+='</TABLE></BODY></HTML>'
                    index1=s.find('<BODY><table')
                    if(index==totalFiles-1):
                        if(index1!=-1):
                            title='<p class="bold14">Test Report : </p>'
                            title1='<p class="bold14">Part Test Report Result: </p>'
                            if self.reportFileCount>1:
                                s=s[:(index1+len('<BODY>'))]+'\n%s\n%s\n%s\n<BR>%s<BR>\n%s\n%s<BR><BR>\n'%(title,getReportTableHeader(),allFinalReport,title1,getReportTableHeader(),finalS)+s[(index1+len('<BODY>')):]
                            else:
                                s=s[:(index1+len('<BODY>'))]+'\n%s\n%s\n%s\n<BR><BR>\n'%(title,getReportTableHeader(),allFinalReport)+s[(index1+len('<BODY>')):]
                        #s+='</TABLE>\n<BR><BR>%s\n%s\n<BR><BR>\n%s\n%s\n</BODY></HTML>'%(getReportTableHeader(),finalS,getReportTableHeader(),allFinalReport)
                    else:
                        title='<p class="bold14">Part Test Report Result: </p><BR>'
                        s=s[:(index1+len('<BODY>'))]+'\n%s\n%s\n%s<BR><BR>\n'%(title,getReportTableHeader(),finalS)+s[(index1+len('<BODY>')):]
                        #s+='</TABLE>\n<BR><BR>%s\n%s<BR><BR>\n</BODY></HTML>'%(getReportTableHeader(),finalS)
                    if not os.path.isdir(os.path.split(logFile)[0]):
                        os.makedirs(os.path.split(logFile)[0])
                    with open(logFile,'w') as logFileHandle:
                        logFileHandle.write(s)
                        logFileHandle.flush()
                        os.fsync(logFileHandle.fileno())
                        logFileHandle.close()
                except:
                    print(traceback.format_exc())
                    print('Error while genrating the Log file '+ logFile)
                self.reportDeatils=self.reportDeatils[1:]
                index+=1
    def set_channel_params(self,params):
        pass
    def enable_receipt(self):
        pass
    def stop_com(self):
        pass
    def collect_messages_in_rx_buffer(self,test):
        pass
    def deactivate_channels(self):
        pass
    def flush(self):
        pass
    def setP2(self,p2):
        self.__p2=p2

    def setRouteActivationType(self,routeActivationType):
        self.routeActivationType=routeActivationType

    def setP2Star(self,p2Star):
        self.__p2Star=p2Star

    def setP3Max(self,p3Max):
        self.__p3Max=p3Max
        self.setP2Star(p3Max)

    def setP3Min(self,p3Min):
        self.__p3Min=p3Min

    def setReportFileName(self,path=None):
        self.reportFileCount+=1
        if self.logWriteImmediate:
            if self.__logFileHandle!=None:
                try:
                    self.__logFileHandle.write('</TABLE></BODY></HTML>')
                    self.__logFileHandle.close()
                    gg=open(self.__logFilePath,'r')
                    s=gg.read()
                    gg.close()
                    index1=s.find('<BODY><table')
                    if(index1!=-1):
                        failuerCount=s.count('rvdtF')
                        result=True
                        finalS='\n'
                        if(failuerCount>1):
                            result=False
                        finalS=getReportFinalText(self.reportFileCount-1,self.__logFilePath,result,failuerCount-1)
                        title='<p class="bold14">Part Test Report Result: </p>'

                        s=s[:(index1+len('<BODY>'))]+'\n%s\n%s\n%s\n<BR>\n'%(title,getReportTableHeader(),finalS)+s[(index1+len('<BODY>')):]
                        gg=open(self.__logFilePath,'w')
                        s=gg.write(s)
                        gg.close()
                except:
                    traceback.print_exc()
                    #raise
                    pass

        if path==None:
            self.__logFilePath='c:\\temp\\doip_report.html'
        else:
            self.__logFilePath=path
        s='<html><head><meta http-equiv="content-type" content="text/html; charset=ISO-8859-1"><title>Testreport</title> <style type="text/css"> table { border-collapse: collapse; }  			.bold22center { 				font-weight: bold; 			    font-size: 22pt; 			    text-align: center; 			}  			.bold14center { 			 	text-align: center; 			    font-size: 14pt; 			    font-weight: bold; 			}  			.bold11 { 				font-weight: bold; 			    font-size: 11pt; 			}  			.unvisibletab {	border-style: hidden; } 			.tablelevel0 { width: 100%; } 			.vdt { text-align: center; }  			.dvdt { 				text-align: center; 			    width: 15pt; 			}  			.vdtE { 				background-color: rgb(102, 0, 0); 			    color: White; 			}  			.vdtF {	background-color: rgb(255, 0, 0); } 			.vdtW {	background-color: rgb(255, 255, 0); } 			.vdtS { background-color: rgb(0, 128, 0); }  			.theader { 				background-color: rgb(217, 217, 217); 			    text-align: left; 			}  			.elm { 			    font-family:    courier; 			    font-size:      8pt; 			}  			.rvdtE {  } 			.rvdtS { } 			.rvdtF {  }  			.bold14 { 				font-size: 14pt; 			    font-weight: bold; 			}  			.bold12 { font-size: 12pt; 			    font-weight: bold; 			}  			.line { display: none; } 			.id { width: 35pt; } 			.data { width: 500pt; } 			.time { width: 65pt; }  			.overviewref { 			  	font-weight: lighter; 			    font-size: smaller; 			}  			.trclnk { 			    text-decoration: none; 			    color: Black; 			}  			.stathead { text-align: right } 			.statcell { text-align: right }  			.klinecell { 			    text-align: center; 			    font-weight: bolder; 			    height: 20pt; 			    width: 30pt; 			    vertical-align: bottom; 			}  			.klinetime { 			    font-size: smaller; 			    text-align: center 			}  			.klinetime0 { color: Red; }  			.klineheader { text-align: left; } 			.note  { } 		</style> 		</head> 	<BODY><table border="1" width="100%"'+'"> <tr class="theader elm"> <th class="dvdt">V</th><th><table border="1" width="100%"><tr class="theader elm"> <th class="id">ID</th> <th class="data">Data</th> <th class="time">Timestamp</th> <th class="note">Note</th> </tr></table></th></tr>'
        self.reportDeatils.append([self.__logFilePath,[s]])
        if self.logWriteImmediate:
            if not os.path.isdir(os.path.split(self.__logFilePath)[0]):
                os.makedirs(os.path.split(self.__logFilePath)[0])
            self.__logFileHandle=open(self.__logFilePath,'w')
            self.__logFileHandle.write(s)
            self.__logFileHandle.flush()
            os.fsync(self.__logFileHandle.fileno())
    def addErrorToLog(self,errorString):
        self.localErrorAssrt(False,'<font color="red" size="+1"><b>Error While Executing the Script :</b></font><BR> {%s}'%(errorString.replace('\n','<BR>').replace('\r','<BR>')),self.flashcedereEnv)
    def connect(self):
        self.__tcp_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.__tcp_sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        try:
            self.__tcp_sock.connect((self.__ip_address, self.__port))
            self.localAssrt(True,'TCP Socket Connection Established.( IP: %s ,Port : %d ) '%(self.__ip_address, self.__port),self.flashcedereEnv)
            if self.routeActivation():
                self.__state = TCP_CLIENT_ST_ONLINE
                return True

        except:
            #dprint('Failed connecting to TCP server: {%s}'%(sys.exc_info()[0]), 'WARNING')
            self.localAssrt(False,'Failed to establish TCP Socket Connection: Check the ECU Power and connections or restart the ECU.<BR> {%s}'%(sys.exc_info()[0]),self.flashcedereEnv)
            raise
            #dprint('Failed connecting to TCP server: {0}'.format(e.message), 'WARNING')
        return False

    def waitForClose(self, timeout=None):
        '''
        Wait for the graceful closure of the DoIP connection.

        Returns True if the connection was gracefully closed within the timeout.
        False if the connection received some data.
        Exception if timeout happens or connection is reset.
        '''
        connectionClosed = False
        self.__tcp_sock.settimeout(timeout)
        try:
            # We try to read one byte from the connection.
            # If the connection is closed, we will get back an empty buffer
            # If the server sends some data we will get a non-empty buffer
            # If the connection is reset or timeout happens, an exception is thrown
            response = self.__tcp_sock.recv(1, socket.MSG_PEEK)
            if not response:
                connectionClosed = True
                self.close()
        except:
            print('exception occurred when receiving from socket')
        return connectionClosed

    def close(self):
        if self.__tcp_sock!=None:
            self.__tcp_sock.close()
            self.__tcp_sock=None

    def __del__(self):
        #print('del called')
        self.close()

    def routeActivation(self, ignoreTimeout = False):
        self.__dmg = doip.DoIPMessageGenerator()
        msg_buffer = self.__dmg.requestRouteActivation(source_address=self.__tester_logical_address,activation_type=self.routeActivationType,rsvMfData=self.routeActRsvMfData)
        self.localAssrt(True,getHtmlText('0x%04X'%0,msg_buffer.hex(),'','Route activation request',flashcedereEnv=self.flashcedereEnv),flashcedereEnv=self.flashcedereEnv)
        self.__tcp_sock.sendall(msg_buffer)
        response, timeOut = self._receive(1.0, error_msg="Route Activation response Timeout", ignoreTimeout = ignoreTimeout)
        if response!=None:
            doip_msg=None
            try:
                doip_msg = doip.DoIPMessage(response)
            except doip.DoIPException:
                self.localAssrt(False,'Failed to process the DoIPMessage:',self.flashcedereEnv)
                pass
            if doip_msg!=None:
                external_equipment_logical_address, entity_logical_address, oem_data = self.__dmg.parseRouteActivationResponse(doip_msg)
                try:
                    print('Tester Address: 0x%04x, ECU Address: 0x%04x, OEM Data: 0x%08x'%(external_equipment_logical_address, entity_logical_address, oem_data))
                except:
                    pass
            
                if oem_data == self.routeActRsvMfData:
                    if external_equipment_logical_address == self.__tester_logical_address:
                        self.localAssrt(True,getHtmlText('0x%04X'%self.__tester_logical_address, response.hex(),'','Successfully activated route',flashcedereEnv=self.flashcedereEnv),flashcedereEnv=self.flashcedereEnv)
                        #dprint('Successfully Activated route', 'INFO')
                        self.__ecu_logical_address = entity_logical_address # Todo: we coulde validate that the ip we are talking to is related to the id received
                        return True
                else:
                    print('OEM Data, expected: 0x%08x, recieved: 0x%08x'%(self.routeActRsvMfData, oem_data))
                    self.localAssrt(True,getHtmlText('0x%04X'%self.__tester_logical_address, response.hex(),'','Oem Data Incorrect',flashcedereEnv=self.flashcedereEnv),flashcedereEnv=self.flashcedereEnv)
        self.localAssrt(False, "Route Activation Failed", self.flashcedereEnv)
        return False
        #dprint("Route Activation Failed", 'WARNING')
        #Todo: send tcp packet

    def addToTrace(self,result,msg,trc=TL_ALL,flashcedereEnv=True):

        if trc==TL_ALL:
            self.localAssrt(result,msg,flashcedereEnv)
        elif (trc==TL_SUCCESS) and (result==True):
            self.localAssrt(result,msg,flashcedereEnv)
        elif (trc==TL_FAILURE) and (result==False):
            self.localAssrt(result,msg,flashcedereEnv)
        elif (trc==TL_ERROR):
            self.localAssrt(result,msg,flashcedereEnv)
        else: #TL_NONE
            pass
    def localErrorAssrt(self,result,msg,flashcedereEnv=True):

        if flashcedereEnv:
            assrt(result,msg)
        else:
            s=''
            if result==True:
                s='<table><tr class="elm rlvl2 rvdtS" ><td class="dvdt vdtS">S</td><td>'+msg+'</td></tr></table>'
            else:
                s='<table><tr class="elm rlvl2 rvdtE" ><td class="dvdt vdtE">E</td><td>'+msg+'</td></tr></table>'
            if self.logWriteImmediate:
                if (self.__logFileHandle!=None):
                    try:
                        self.__logFileHandle.close()
                        f=open(self.__logFilePath,'r')
                        k=f.read()
                        f.close()
                        f=open(self.__logFilePath,'w')
                        f.write(s+k)
                        f.flush()
                        os.fsync(f.fileno())
                        f.close()
                    except:
                        try:
                            f=open(self.__logFilePath,'r')
                            k=f.read()
                            f.close()
                            f=open(self.__logFilePath,'w')
                            f.write(s+k)
                            f.flush()
                            os.fsync(f.fileno())
                            f.close()
                        except:
                            pass

            else:
                try:
                    if len(self.reportDeatils)>0:
                        self.reportDeatils[-1][1].append(s)
                except:
                    print('Error adding data to log buffer : ' +s)

            #pass
            #print str(result)+' :  '+msg

    def localAssrt(self,result,msg,flashcedereEnv=True):

        if flashcedereEnv:
            assrt(result,msg)
        else:
            s=''
            if result==True:
                s='<tr class="elm rlvl2 rvdtS" ><td class="dvdt vdtS">S</td><td>'+msg+'</td></tr>'
            else:
                s='<tr class="elm rlvl2 rvdtF" ><td class="dvdt vdtF">F</td><td>'+msg+'</td></tr>'
            if self.logWriteImmediate:
                if (self.__logFileHandle!=None):
                    try:
                        self.__logFileHandle.write(s)
                        self.__logFileHandle.flush()
                        os.fsync(self.__logFileHandle.fileno())
                    except:
                        try:
                            f=open(self.__logFilePath,'r')
                            k=f.read()
                            f.close()
                            f=open(self.__logFilePath,'w')
                            f.write(s+k)
                            f.flush()
                            os.fsync(f.fileno())
                            f.close()
                        except:
                            pass

            else:
                try:
                    if len(self.reportDeatils)>0:
                        self.reportDeatils[-1][1].append(s)
                except:
                    print('Error adding data to log buffer : ' +s)

            #pass
            #print str(result)+' :  '+msg

    ##
    # returns 'False' if expectNACK == True and instead ACK was received 
    # returns 'True' in all other cases
    def send(
            self,hex = None,
            message  = None,
            note     = '',
            trc      = TL_ALL,
            prr      = True,
            tx_id    = None,
            ecu_logical_address = None,
            expectNACK = False,
            ignoreTimeout = False
        ):
        returnValue = True
        #assrt(True,'start of send   :  %s'%get_time())
        self.prr=prr
        self.testData=""
        retval = False
        if self.errCount>=self.autoRestartErrorCount:
            self.__state=TCP_CLIENT_ST_OFFLINE
            self.localAssrt(False,"Restart the Communication after the Max Send Error attempts (%f)"%self.autoRestartErrorCount,self.flashcedereEnv)
            self.errCount=0
        if self.__state == TCP_CLIENT_ST_OFFLINE:
            retval = self.connect()
            if retval:
                self.__state = TCP_CLIENT_ST_ONLINE
        if self.__state == TCP_CLIENT_ST_ONLINE:
#        if True:
            #self.__tcp_sock.flush()
            #dummy read to flush the receive buffer
            try:
                self.__tcp_sock.settimeout(0.001)
                self.__tcp_sock.recv(self.__max_rx_buf_size)
            except:
                pass
            finally:
                self.__tcp_sock.settimeout(None)

            msgCleaned=message
            if hex != None:
                # msgCleaned = hex.replace(" ", "").decode('hex')
                msgCleaned = bytes.fromhex(hex)
            if msgCleaned==None:
                dprint('Send function arguments hex or message is missing ', 'INFO')
            if ecu_logical_address==None:
                ecu_logical_address=self.__ecu_logical_address
            message = self.__dmg.performDiagnostics(
                                             diag_data      = msgCleaned,
                                             source_address = self.__tester_logical_address,
                                             target_address = ecu_logical_address)
            self.__tcp_sock.sendall(message)
            #self.addToTrace(True, "Wait forDiagnostics Acknowledgement for the Send Request: " + hex + '   ' + get_time(), trc, self.flashcedereEnv)
            #assrt(True,'before  send ACK  all :  %s'%get_time())
            
# Activate for debugging message flow
#            print("Request\t\t: %s"%(binascii.hexlify(msgCleaned,' ')))
            
            ack_response, timeout1 = self._receive(
               0.5, 
               error_msg="No Diagnostics Acknowledgement from the ECU  for the Request : " + hex.replace(" ", ""), 
               isAck=True,
               ignoreTimeout = ignoreTimeout
            )
            #print("Response : %s"%(binascii.hexlify(ack_response,' ')))
            if(ack_response != None) and (ack_response != ''):
                #self.addToTrace(True, "wait done  Diagnostics Acknowledgement for the Send Request: " + binascii.hexlify(ack_response) + '   ' + get_time(), trc, self.flashcedereEnv)
                res=doip.DOIP_MSG_ACK_ERROR
                try:
                    self.testData=binascii.hexlify(ack_response,' ')
                except:
                    pass
                res,code,msg=self.__dmg.analyzeDiagnosticsAck(ack_response)
                if res==doip.DOIP_MSG_ACK_OK:
                    #dprint("Ack, code: %d"%(code), 'DEBUG')
                    #dprint('Send : '+ binascii.hexlify(msgCleaned), 'INFO',True)
                    if len(msgCleaned.hex()) < 200:
                        self.addToTrace(True,getHtmlText('0x%04X'%ecu_logical_address, msgCleaned.hex(),'',note,flashcedereEnv=self.flashcedereEnv),trc,flashcedereEnv=self.flashcedereEnv)
                    else:
                        self.addToTrace(True,getHtmlText('0x%04X'%ecu_logical_address, msgCleaned.hex()[:200] + '... [truncated]' ,'',note,flashcedereEnv=self.flashcedereEnv),trc,flashcedereEnv=self.flashcedereEnv)
                    self.errCount=0
                    if(expectNACK == True):
                       returnValue = False
                elif res==doip.DOIP_MSG_ACK_NOK:
                    #dprint('Send : '+ binascii.hexlify(msgCleaned)+"<BR>NAck, code: %d"%(code), 'INFO',False)
                    self.addToTrace(False,getHtmlText('0x%04X'%ecu_logical_address, msgCleaned.hex(),'',note +' (-ve Diagnostics Acknowledgement from the ECU)',flashcedereEnv=self.flashcedereEnv),trc,flashcedereEnv=self.flashcedereEnv)
                    self.errCount+=1
                    #dprint("NAck, code: %d"%(code), 'DEBUG')
                    if(expectNACK == False):
                       returnValue = False
                else:
                    #self.addToTrace(False,getHtmlText('0x%04X'%self.__tester_logical_address,'No Diagnostics Acknowledgement from the ECU  for the Request','',note),trc,self.flashcedereEnv)
                    self.addToTrace(False,getHtmlText('0x%04X'%ecu_logical_address, msgCleaned.hex(),'',note +' (No Diagnostics Acknowledgement from the ECU  for the Request)',flashcedereEnv=self.flashcedereEnv),trc,self.flashcedereEnv)
                    self.errCount+=1
                    #self.localAssrt(False,'No Diagnostics Acknowledgement from the ECU  for the Request : '+ hex.replace(" ", ""),self.flashcedereEnv)
            else:
                self.addToTrace(False,getHtmlText('0x%04X'%ecu_logical_address, msgCleaned.hex(),'',note +' (No Diagnostics Acknowledgement from the ECU  for the Request)',flashcedereEnv=self.flashcedereEnv),trc,self.flashcedereEnv)
                #self.localAssrt(False,'No Diagnostics Acknowledgement from the ECU  for the Request: '+hex.replace(" ", ""),self.flashcedereEnv)
                self.errCount+=1
            if prr==False:
                startTime=get_time()
                self.prr=False
                self.prrResponse,timeout1=self._receive(
                   self.__p2,error_msg="Positive Response Required Set to FALSE -> No Response Expected from Server " + hex.replace(" ", ""),
                   prr=False,
                   ignoreTimeout = ignoreTimeout
                )
                if not (self.prrResponse=="" or self.prrResponse==None):
                    self.addToTrace(False,"No Response expected in p2(%f sec) Time {Timeout check Start Time - %s}and Response received from ECU at %s and Response Data %s"%(self.__p2,startTime,get_time(),stringMsg(binascii.hexlify(self.prrResponse))),trc,self.flashcedereEnv)
        return returnValue

##    def _receive(self,timeout=0.5):
##
##        self.__tcp_sock.setblocking(0)
##        response=None
##        readable, writable, exceptional = select.select([self.__tcp_sock], [], [], timeout)
##        print 'Srikanth _receive'
##        print readable, writable, exceptional
##        if readable:
##            response = self.__tcp_sock.recv(self.__max_rx_buf_size)
##        else:
##            readable, writable, exceptional = select.select([self.__tcp_sock], [], [], self.__p2_P3_Delta)
##            if readable:
##                response = self.__tcp_sock.recv(self.__max_rx_buf_size)
##                assrt(False,"Data received after timeout %s"%(sys.exc_info[0]))
##            else:
##                assrt(False,"Receive function timeout")
##        self.__tcp_sock.setblocking(1)
##        return response

    def _receive(self,timeout=1.5,trc=TL_ALL,error_msg="",prr=True,isAck=False, suppressPosResp=False, ignoreTimeout=False):

        self.__tcp_sock.settimeout(timeout)
        response=None
        rspTimeOut=True
        startTime = get_time()
        try:
            t = time.time()
            while ((time.time()-t) < timeout):
                if isAck:
                    response = self.__tcp_sock.recv(8)
                else:
                    response = self.__tcp_sock.recv(self.__max_rx_buf_size)
                    if response:
                        extractpayload = struct.unpack('>BBHI', response[:8])
                        responseTotal=bytearray()
                        responseTotal.extend(response)
                        while (len(responseTotal) < extractpayload[3]+8) and (len(responseTotal) > 1000):
                            response = self.__tcp_sock.recv(extractpayload[3]+8 - len(responseTotal))
                            responseTotal.extend(response)
                        response = responseTotal
                rspTimeOut = False
                if response:
                    # print("_receive - Response: {0}, Max Buf Size = {1}".format(response.hex(), self.__max_rx_buf_size))
                    break
            if isAck:
                if (response!=""):
                    data2=None
                    while ((time.time()-t)<timeout):
                        length =int(binascii.hexlify(response)[-8:],16)
                        data2=self.__tcp_sock.recv(length)
                        if (data2!=""):
# Activate for debugging message flow
#                            print('Ack\t\t: %s %s'%(binascii.hexlify(response,' '),binascii.hexlify(data2,' ')))
                            break
                        #print(binascii.hexlify(response,' ') + binascii.hexlify(data2,' '))
                    response=binascii.unhexlify(binascii.hexlify(response)+binascii.hexlify(data2))
# Activate for debugging message flow
#            else :
#                print('Response\t: %s'%binascii.hexlify(response,' '))

        except socket.timeout:
            if prr:
                try:
                    self.__tcp_sock.settimeout(self.__p2_P3_Delta)
                    t=time.time()
                    while((time.time()-t)<self.__p2_P3_Delta):
                        response = self.__tcp_sock.recv(self.__max_rx_buf_size)
                        if (response!=""):
                            break
                    #print "_receive in timeout : %s"%(binascii.hexlify(response))
                    #if prr:
                    if response=="":
                        if(False == suppressPosResp):
                            self.addToTrace(False,error_msg+" -- No Data Received and Timeout check window is(Start Time - End Time) %s  -  %s :%s"%(startTime,get_time(),str(self.testData)),trc,self.flashcedereEnv)
                        #raise
                    else:
                        self.addToTrace(False,error_msg+" -- data (%s) received after timeout (%f sec) and Timeout check window is(Start Time - End Time) %s  -  %s"%(binascii.hexlify(response),timeout,startTime,get_time()),trc,self.flashcedereEnv)
                    #else:
                        #self.addToTrace(True,error_msg+" -- No Response recived as expected and Timeout check window is (Start Time - End Time) %s  -  %s"%(startTime,get_time()),trc,self.flashcedereEnv)
                except socket.timeout:
                    #print '2T + '+get_time()
                    if not ignoreTimeout :
                        if prr:
                            if(False == suppressPosResp):
                                self.addToTrace(False,"No Data Received - Timeout (Start Time - End Time) %s  -  %s  :%s"%(startTime,get_time(),str(self.testData)),trc,self.flashcedereEnv)
                            else:
                                self.addToTrace(True," -- No Response recived as expected and Timeout check window is (Start Time - End Time) %s  -  %s"%(startTime,get_time()),trc,self.flashcedereEnv)
                        else:
                            response=None
                            self.addToTrace(True,error_msg+" -- No Response recived as expected and Timeout check window is (Start Time - End Time) %s  -  %s"%(startTime,get_time()),trc,self.flashcedereEnv)
                except:
                    #raise
                    pass
                    #raise
                #dprint("Socket recv timeout exp %s"%(sys.exc_info[0]),'DEBUG')
                #assrt(False,"Socket recv timeout exp %s"%(sys.exc_info[0]))
            else :
                response=None
                self.addToTrace(True,error_msg+" -- No Response recived as expected and Timeout check window is (Start Time - End Time) %s  -  %s"%(startTime,get_time()),trc,self.flashcedereEnv)
        except:
            pass
            raise
        self.__tcp_sock.settimeout(None)
        #self.__tcp_sock.setblocking(1)
        return response, rspTimeOut


    def handleResponsePending(self,msg,rspTimeOut,trc=TL_ALL, ignoreTimeout = False, countNRC78=False):
        nrc=0x78
        while(nrc==0x78):
            if(countNRC78):
                msg.outcome.NRC78Cnt+=1
            dprint("NRC : %s"%('78'),'DEBUG')
            self.addToTrace(True,getHtmlText('0x%04X'%self.__tester_logical_address,msg.hex,'','NRC : 0x78 - Response Pending  %s '%str(msg.more_data_in_payload),flashcedereEnv=self.flashcedereEnv),trc,self.flashcedereEnv)
            msg_buffer=None
            if(msg.more_data_in_payload):
                msg_buffer=msg.more_payload
            else:
                msg_buffer,timeOut1=self._receive(self.__p2Star,error_msg="P2* (%f sec) Time check validation Error after NRC 0x78" %self.__p2Star, ignoreTimeout = ignoreTimeout)
                rspTimeOut = rspTimeOut or timeOut1
            if msg_buffer:
                #dprint("Response : %s"%(binascii.hexlify(msg_buffer)),'DEBUG')
                msg.unpack(msg_buffer)
                if msg.payload_type == doip.DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE:
                    msg.target_address, msg.source_address, rsp_code = struct.unpack('>HHB', msg.payload[:5])
                    #dprint(" handleResponsePending Address : %04x %04x %02x"%(msg.target_address, msg.source_address, rsp_code),'DEBUG')
                    if(rsp_code==0x7f):
                        sid,nrc=struct.unpack('>BB', msg.payload[5:])
                        #dprint("Sid %02x NRC :%02x"%(sid,nrc),'DEBUG')
                    else:
                        nrc=0
                else:
                    nrc=0
            else:
                nrc=0
        return msg,rspTimeOut

    def checkDonotcare(self,expData,rcvData):
        if len(expData)!=len(rcvData):
            return False
        else:
            for i in range(0,len(expData)):
                if expData[i]!="x" and expData[i]!= rcvData[i]:
                    return False
            return True

    def checkData(self,expData,rcvData):
        """
        Compare 'expData' with 'rcvData'.
        
        Possible Wildcards:
            '>' at end means: 
                Don't care about all following stuff'
            'regex(<regular expression>)' means:
                Interpret <regular expression> as regular expression
            expData is from type list and each element is a string in the format 'regex(<regular expression>)' means:
                Check each regEx of the list against 'rcvData' and return only True for the case that _ALL_ regEx match.
                e.g. ['regex(.*01 02 03.*)','regex(.*03 04 05.*)']
                
        Returns True if 'expData' matches 'rcvData', otherwise returns False
        """
        expDataList = []
        if type(expData) is str:
            if( expData.lower().startswith("regex(") and expData.lower().endswith(")")):
                expDataList.append(expData)
        elif type(expData) is list:
            expDataList = expData
        
        # handling of list of regular expression: Format: ['regex(<regular expression>)','regex(<regular expression>)',...]
        ret_val = True
        reg_ex_list_mode = False
        for element in expDataList:
            if (element.lower().startswith("regex(") and element.lower().endswith(")")):
                reg_ex_list_mode = True
                reg_ex = element.lower().replace("regex(","") #remove 'regex(' at begin
                reg_ex = reg_ex[:-1] #remove ")" at end
                pattern_object = re.compile(reg_ex)
                l_match = pattern_object.match(rcvData.lower())
                ret_val = ret_val and (l_match != None)
                if (l_match == None):
                    print('=>' * 10,'RegEx does not match with received data!')
                    print("Expected:",reg_ex)
            else:
                # found a non regex mixed with regex in a list => error
                print("ERROR: lists mixed with regex and non regex are not allowed. Please use explicit regex for all elements of a list.")
                ret_val = False
                break # leave for loop
        if reg_ex_list_mode:
            return ret_val                    

        #return True
        checkDataList=[]
        if type(expData)==type(" "):
            checkDataList.append(expData)
        else:
            s=str(expData)
            checkDataList=s.replace('X.matches_bh','').replace('(','').replace(')','').replace("'",'').split('|')
        #result=False
        for chkData in checkDataList:
            temp=chkData.lower().replace(" ","")
            ind=temp.find(">")
            if ind!=-1:
                if ind!=0:
    ##                temp1=temp[:ind]
                    if len(rcvData)>= ind:
                        if temp.find("x")==-1:
                            if rcvData.lower().replace(" ","")[:ind]==temp[:ind]:
                                return True
                        else:
                            if self.checkDonotcare(temp[:ind],rcvData.lower().replace(" ","")[:ind]):
                                return True
                            else: #return False
                                pass
                    else:
                        #return False
                        pass
                else:
                    return True
            else:
                if self.checkDonotcare(temp,rcvData.lower().replace(" ","")):
                    return True
                else: #return False
                    pass
        return False


    def receive(self,template='',note="",timeout=None,trc=TL_ALL,skip=True,rx_id=None, suppressPosResp=False, ignoreTimeout=False, countNRC78=False):
        msg = doip.DoIPMessage()
        msg.outcome.validResponseAfterTimeout = False
        msg.outcome.ReceiveTimeout=False
        if self.prr==False:
            if self.prrResponse!=None:
                msg.outcome.ok=False
                try:
                    msg.unpack(self.prrResponse)
                except:
                    pass
                self.addToTrace(False,"Response recived for the request - %s"%(stringMsg(binascii.hexlify((self.prrResponse)))),trc,self.flashcedereEnv)
            else:
                self.addToTrace(True,"No Response recived as expected for previous request",trc,self.flashcedereEnv)
            self.prr=True
            return msg
        #msg = DoIPMessage()
        rspTimeOut=False

        #TR(getHtmlText('EXP  %s'%template,'','',''))
        if self.__state == TCP_CLIENT_ST_ONLINE:
            if timeout==None:
                timeout=self.__p2
            msg_buffer, rspTimeOut = self._receive(timeout, error_msg="P2(%f sec) Time check validation Error "%timeout, suppressPosResp=suppressPosResp, ignoreTimeout = ignoreTimeout)
            if msg_buffer!=None and msg_buffer!="":
                msg.unpack(msg_buffer)
                #self.addToTrace(True,"Response : %s"%(binascii.hexlify(msg_buffer)),trc,self.flashcedereEnv)
                if msg.payload_type == doip.DOIP_PAYLOAD_TYPES.DIAGNOSTIC_MESSAGE:
                    msg.target_address, msg.source_address, rsp_code = struct.unpack('>HHB', msg.payload[:5])
                    #dprint("Address : %04x %04x %02x"%(msg.target_address, msg.source_address, rsp_code),'DEBUG')
                    if(rsp_code==0x7f):
                        sid,nrc=struct.unpack('>BB', msg.payload[5:])
                        #dprint("Sid %02x NRC :%02x"%(sid,nrc),'DEBUG')
                        if nrc==0x78:
                            msg.outcome.NRC78_Received=True
                            msg.outcome.NRC78Cnt=0
                            msg,rspTimeOut=self.handleResponsePending(msg,rspTimeOut,trc, ignoreTimeout = ignoreTimeout, countNRC78=countNRC78)
                            dprint("Response pending obtained")
                else:
                    msg.outcome.ok=False
                    self.addToTrace(False,"DOIP - No DIAGNOSTIC MESSAGE Response from Server",trc,self.flashcedereEnv)
                    #dprint("NAck, code: %d"%(code), 'DEBUG')
            if msg.payload !='':
                #dprint("Response : %s"%(binascii.hexlify(msg.payload[4:])),'DEBUG',self.checkData(template,binascii.hexlify(msg.payload[4:])))
                #assrt(self.checkData(template,binascii.hexlify(msg.payload[4:])),getHtmlText('0x%04X'%msg.target_address,binascii.hexlify(msg.payload[4:]),'',note))
                if(self.checkData(template,msg.hex)):
                    if rspTimeOut and not ignoreTimeout:
                        msg.outcome.ok=False
                        #Expected response is obtained but after timeout
                        msg.outcome.validResponseAfterTimeout=True
                        dprint("Expected response is obtained but after timeout")
                        self.addToTrace(False,getReceiveHtmlText('0x%04X'%self.__tester_logical_address,msg.hex,'',note +'(Data received after timeout)',str(template)),trc,self.flashcedereEnv)
                    else:
                        msg.outcome.ok=True
                        msg.outcome.validResponseAfterTimeout=False
                        self.addToTrace(True,getReceiveHtmlText('0x%04X'%self.__tester_logical_address,msg.hex,'',note ,str(template)),trc,self.flashcedereEnv)
                else:
                    msg.outcome.ok=False
                    msg.outcome.validResponseAfterTimeout=False
                    self.addToTrace(False,getReceiveHtmlText('0x%04X'%self.__tester_logical_address,msg.hex,'',note ,str(template)),trc,self.flashcedereEnv)
            else:
                msg.outcome.ok=False
                msg.outcome.validResponseAfterTimeout=False
                msg.outcome.ReceiveTimeout=True
                if(False == suppressPosResp):
                    self.addToTrace(False,getReceiveHtmlText('0x%04X'%self.__tester_logical_address,"",'',note+"(No Response from Server)"+str(self.testData) ,str(template)),trc,self.flashcedereEnv)
                #self.addToTrace(False,"No Response from Server",trc,self.flashcedereEnv)
                #dprint("No Response from Server",'DEBUG',False)
        return msg

    def wait_for_announcements(self):
        self.__announcement_event.wait(10)
        if self.__announcement_event.is_set():
            self.__announcement_event.clear()
            dprint('Got new vehicle announcement', 'INFO')
            for info in Connections:
                dprint('VIN received: %s'%(' '.join([hex(b) for b in info.vin])), 'INFO')




if __name__ == '__main__':
    #import time
    #import sys

    debug.set_verbosity('DEBUG')
    #dc = DoipClient("localhost", doip.DOIP_TCP_PORT,TEST_EQUIPMENT_LOGICAL_ADDRESS)
    #dc = DoipClient("192.168.1.200", doip.DOIP_TCP_PORT,0x0E00)
    dc = DoipClient("192.168.111.20", doip.DOIP_TCP_PORT,TEST_EQUIPMENT_LOGICAL_ADDRESS,logFilePath=r'c:\temp\test_report.html',flashcedereEnv=False,routeActivationType=0x02,routeActRsvMfData=0x00)
    dc.setP2(0.1)
    dc.setP3Max(5.0)
    dc.setP2Star(5.0)
    dc.connect()
    #dc.connect(0x02,rsvMfData=0x00)
    s='3E 00'+'01 '*4090
    for i in range(0,1):
        t=time.time()
        for i in range(0,30):
            dc.send('3E 00'+('%02X '%(i%255))*4)
            rsp=None
            if i%2:
                rsp=dc.receive('>')
            else:
                rsp=dc.receive('7f3E>')
            if(rsp.outcome.ok):
                pass
            if i%1000==1:  # for every 1000 request new report file
                dc.setReportFileName(r'c:\temp\test_report_%i.html'%i)
        print(time.time()-t)
##    return
##    dc.send('3E 01')
##    dc.receive(0.05)
##    dc.send('3E 01'*1000)
##    dc.receive(0.05)
##    dc.send('3E 01'*1000)
##    dc.receive(0.05)
##    dc.send('1002')
##    dc.receive(0.05)
##    dc.send('31 01 FF 00 01 00')
##    dc.receive(0.05)
##    time.sleep(2)
    dc.close()
    print('done')
    #dprint('DONE', 'DEBUG')
    sys.exit(0)
