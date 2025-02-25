import Config
import socket
import threading
import time
import DoipPara
import logging
import os

class DoipClient(object):
    def __init__(self, file_path):
        self.__target_ip = Config.target_ip
        self.__target_phy_addr = Config.target_phy_addr
        self.__target_func_addr = Config.target_func_addr
        self.__target_port = Config.target_port
        self.__tester_ip = Config.tester_ip
        self.__tester_addr = Config.tester_addr

        self.__socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.__isTcpConnect = False
        self.__routine_activated = False
        self.__sock_recv_flag = False

        self.__recv_thread = threading.Thread(target=self._socket_recv)
        self.__recv_thread.setName("doip_recv")
        self.__req_flag = threading.Condition()
        self.__resp_flag = threading.Condition()
        self.__req_lock = threading.Lock()

        self.__phy_req_check_flag = False
        self.__func_req_check_flag = False
        self.__resp_check_flag = False
        self.__raw_resp_payload = bytearray(b'')
        self.__uds_resp_payload = bytearray(b'')

        log_path = os.path.join(file_path, 'doip_log')
        if not os.path.exists(log_path):
            print('make doip_log dir')
            os.makedirs(log_path)

        logging.basicConfig(filename = os.path.join(log_path, 'doip_log_' + time.strftime('%Y-%m-%d_%H-%M-%S', time.localtime()) + '.log'), \
                            filemode="w", \
                            format='%(asctime)s.%(msecs)03d %(levelname)s\t [%(filename)s:%(lineno)d] %(message)s', \
                            datefmt='%Y-%M-%d %H:%M:%S', \
                            level=Config.log_level)

    def connectDoipServer(self) -> bool:
        self.__socket.settimeout(0.01)
        ret = self.__socket.connect_ex((self.__target_ip, self.__target_port))
        if ret == 0:
            self.__isTcpConnect = True
            print("time:{} tcp connect to {} succeed".format(time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(time.time())), self.__target_ip))
            self.__sock_recv_flag = True
            self.__recv_thread.start()
        else:
            print("time:{} tcp connect to {} failed".format(time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(time.time())), self.__target_ip))
        return self.__isTcpConnect
    
    def DisconnectToDoipServer(self):
        if self.__isTcpConnect:
            try:
                self.__sock_recv_flag = False
                self.__recv_thread.join()
                self.__socket.shutdown(socket.SHUT_RDWR)  # 关闭该socket的输入和输出部分
                self.__socket.close()
                print("Disconnect to Doip server succeed")
            except socket.error as err:
                print("Unable to disconnect from socket at %s:%d. Socket failed with error: %s." % (self.__target_ip, self.__target_port, err))
                print("Warning :: Socket is currently in a metastable state.")
            finally:
                self._isTcpConnect = False
        else:
            print("Error :: DoIP client is not connected to a server")

    def _socket_recv(self):
        while self.__isTcpConnect and self.__sock_recv_flag:
            try:
                byte_stream = self.__socket.recv(1024)
                self.__raw_resp_payload.extend(byte_stream)     # assemble socket packages (some resp length is over 1024) 
                logging.debug('tcp rx: ' + byte_stream.hex(" "))
                if len(self.__raw_resp_payload) != 0:
                    self._doip_resp_parse()
            except socket.timeout:
                continue

    def RoutingActivationRequest(self, activationType=DoipPara.DEFAULT_ACTIVATION) -> bool:
        if self.__isTcpConnect:
            DoipHeader = DoipPara.PROTOCOL_VERSION.to_bytes(1, 'big') + DoipPara.INVERSE_PROTOCOL_VERSION.to_bytes(1, 'big') + DoipPara.DOIP_ROUTING_ACTIVATION_REQUEST.to_bytes(2, 'big')
            Payload = self.__tester_addr.to_bytes(2, 'big') + activationType.to_bytes(1, 'big') + DoipPara.ACTIVATION_SPACE_RESERVED_BY_ISO.to_bytes(4, 'big') + DoipPara.ACTIVATION_SPACE_RESERVED_BY_OEM.to_bytes(4, 'big')
            Payloadlenth = len(Payload).to_bytes(4, 'big')
            routing_activate_req_stream = DoipHeader + Payloadlenth + Payload

            self.__socket.send(routing_activate_req_stream)
            logging.warning('doip tx:'+ routing_activate_req_stream.hex(" "))

            self.__req_flag.acquire()
            if not self.__req_flag.wait(Config.DOIP_ROUTING_ACTIVATION_INTERVAL):
                logging.error("routine activation timeout")
            self.__req_flag.release()
            if self.__routine_activated:
                print("Routing activation success")
        else:
            logging.error("Unable to request routing activation. Currently not connected to a DoIP server")
        return self.__routine_activated
    
    def UDS_req_send(self, addr, req_byte_stream) -> bool:
        ret = False
        self.__req_lock.acquire()
        if self.__isTcpConnect and self.__routine_activated:
            doip_payload = self.__tester_addr.to_bytes(2, 'big') + addr.to_bytes(2, 'big') + req_byte_stream
            doip_header = DoipPara.PROTOCOL_VERSION.to_bytes(1, 'big') + \
                          DoipPara.INVERSE_PROTOCOL_VERSION.to_bytes(1, 'big') + \
                          DoipPara.DOIP_DIAGNOSTIC_MESSAGE.to_bytes(2, 'big') + \
                          len(doip_payload).to_bytes(4, 'big')
            
            logging.warning('doip tx: ' + (doip_header + doip_payload).hex(" "))
            self.__req_flag.acquire()
            self.__socket.send(doip_header + doip_payload)
            if self.__req_flag.wait(Config.DOIP_DIAGNOSTIC_MESSAGE_CONFIRMATION):
                if addr == self.__target_phy_addr:
                    ret = self.__phy_req_check_flag
                    self.__phy_req_check_flag = False
                elif addr == self.__target_func_addr:
                    ret = self.__func_req_check_flag
                    self.__func_req_check_flag = False
            else:
                logging.error("UDS req ack timeout")
            self.__req_flag.release()
        self.__req_lock.release()
        return ret
    
    def UDS_resp_recv(self, timer) -> bytes:
        ret = b''
        self.__resp_flag.acquire()
        if len(self.__uds_resp_payload) == 0:
            # wait if there is no uds resp in __uds_resp_payload
            if self.__resp_flag.wait(timer):
                if self.__resp_check_flag:
                    # ret = self.__uds_payload
                    ret = bytes(self.__uds_resp_payload)
                    self.__resp_check_flag = False
                else:
                    logging.error("uds resp format check failed")
            else:
                logging.error("UDS resp timeout")
        else:
            # extract resp in __uds_resp_payload if it is not empty
            ret = bytes(self.__uds_resp_payload)
        self.__uds_resp_payload.clear()     # clear __uds_resp_payload after previous content is extracted
        self.__resp_flag.release()
        return ret      # ret will be empty bytes if resp is not right
    
    def _doip_resp_parse(self):
        if self.__raw_resp_payload[0] in DoipPara.list_protocolversion:
            if self.__raw_resp_payload[1] in DoipPara.list_inverseprotocolversion:
                if int.from_bytes(self.__raw_resp_payload[2:4], 'big') in DoipPara.list_payloadtype:
                    length = int.from_bytes(self.__raw_resp_payload[4:8], 'big')
                    if length <= len(self.__raw_resp_payload) - 8:
                        # __raw_resp_payload has at least one complete doip resp
                        if Config.log_level > logging.INFO and length > 50:
                            # if log level is above info and one doip message is too long, print truncated message
                            logging.warning('doip rx: ' + self.__raw_resp_payload[:(8+50)].hex(" ") + " ... (doip payload length is " + str(length) + ")")
                        else:
                            # if log level is below info, print whole message
                            logging.warning('doip rx: ' + self.__raw_resp_payload[:(8+length)].hex(" "))
                        self._doip_payload_parse(int.from_bytes(self.__raw_resp_payload[2:4], 'big'), self.__raw_resp_payload[8:(8+length)])
                        del self.__raw_resp_payload[0:8+length]     # delete processed doip resp
                        if (len(self.__raw_resp_payload) > 0):
                            logging.debug('need to fragmentate tcp package')
                            self._doip_resp_parse()
                    else:
                        logging.debug('need to assemble tcp package')
                else:
                    logging.error('Doip payload type ERROR')
            else:
                logging.error("Doip inverse protocol version ERROR")
        else:
            logging.error('Doip protocol version ERROR')

    def _doip_payload_parse(self, message_type, byte_stream):
        if message_type == DoipPara.DOIP_ROUTING_ACTIVATION_RESPONSE:  # 0006
            if self.__tester_addr != int.from_bytes(byte_stream[0:2],'big'):        # vcc will return actual routing activation req in real car, so address may not be adcc's
                logging.error('routing activation resp tester logical address error: ' + byte_stream[0:2].hex(" "))
            elif DoipPara.ROUTING_ACTIVATION_RESPONSE_CODE != byte_stream[4]:
                logging.error('routing activation resp Routing activation response error: ' + str(byte_stream[4]))
            else:
                logging.info("routing activation response receive succeed")
                self.__req_flag.acquire()
                self.__routine_activated = True
                self.__req_flag.notify()
                self.__req_flag.release()
        elif message_type == DoipPara.DOIP_DIAGNOSTIC_MESSAGE:  # 8001
            if self.__target_phy_addr != int.from_bytes(byte_stream[0:2],'big'):
                logging.error("diag message resp target logical address error: " + byte_stream[0:2].hex(" "))
            elif self.__tester_addr != int.from_bytes(byte_stream[2:4],'big'):
                logging.error("diag message resp tester logical address error: " + byte_stream[2:4].hex(" "))
            else:
                logging.info("diag message receive succeed")
                self.__resp_flag.acquire()
                self.__resp_check_flag = True
                # self.__uds_payload = byte_stream[4:]
                self.__uds_resp_payload.extend(byte_stream[4:])
                self.__resp_flag.notify()
                self.__resp_flag.release()
        elif message_type == DoipPara.DOIP_DIAGNOSTIC_POSITIVE_ACKNOWLEDGE:  # 8002
            self.__req_flag.acquire()
            if self.__tester_addr != int.from_bytes(byte_stream[2:4],'big'):
                logging.error("diag message positive ack tester logical address ERROR: " + byte_stream[2:4])
            elif byte_stream[4] != 0x00:        # 8002 ack code
                logging.error("diag message positive ack code error: " + str(byte_stream[4]))
            elif self.__target_phy_addr == int.from_bytes(byte_stream[0:2],'big'):
                logging.info("diag message positive ack of phy addr receive succeed")
                self.__phy_req_check_flag = True
                self.__req_flag.notify()
            elif self.__target_func_addr == int.from_bytes(byte_stream[0:2],'big'):
                logging.info("diag message positive ack of func addr receive succeed")
                self.__func_req_check_flag = True
                self.__req_flag.notify()
            self.__req_flag.release()    
        else:
            logging.error('unrecognized doip message type, message type = 0x' + str(message_type))
        
