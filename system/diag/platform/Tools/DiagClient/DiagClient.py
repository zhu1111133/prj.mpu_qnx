import Config
import time
import signal
import threading
import re
import traceback
from enum import Enum
import os

import DoipClient
import UDSPara

class Soc(Enum):
    master = 0
    slave = 1

class UDSClient(object):
    def __init__(self, path) -> None:
        self.doip_client = DoipClient.DoipClient(path)
        self.__file_path = path

        self.__tester_present_thread = threading.Thread(target=self._tester_present, args=(Config.tester_present_interval,))
        self.__tester_present_flag = Config.tester_present_flag

    def start(self) -> bool:
        ret = False
        count = 0
        while not ret and count < 10:
            ret = self.doip_client.connectDoipServer()
            count += 1
            time.sleep(1)
        if ret:
            ret = self.doip_client.RoutingActivationRequest()
            if self.__tester_present_flag:
                self.__tester_present_thread.setName("tester_present")
                self.__tester_present_thread.start()
        return ret

    def stop(self):
        if self.__tester_present_thread.is_alive():
            self.__tester_present_flag = False
            self.__tester_present_thread.join()
        self.doip_client.DisconnectToDoipServer()

    def input_req(self, req):
        result = False      # incase there is no ret to analyse
        if req == 'pull master log' or req == 'pull slave log':
            if req == 'pull master log':
                soc = Soc.master
                path = '/log/MASTER_LOG.zip'
            elif req == 'pull slave log':
                soc = Soc.slave
                path = '/log/SLAVE_LOG.zip'
            if self._log_packaging(soc):
                self._read_file(path)
                self._delete_file(path)
        elif req == 'read file':
            path = input('please input the file path: ')
            self._read_file(path)
        elif req == 'delete file':
            path = input('please input the file path: ')
            self._delete_file(path)
        else:
            req_bytes = self._uds_req_process(bytes.fromhex(req))
            self._req(req_bytes)

    def _uds_req_process(self, input_bytes) -> bytes:
        if (input_bytes[UDSPara.SID_POSITION] == UDSPara.SECURITY_ACCESS_SERVICE and 
            input_bytes[UDSPara.SUB_FUNC_POSITION] in Config.unlock_key_length and 
            len(input_bytes) == 3):
            # req is sendKey of SecurityAccess and need complete dummy key
            req_bytes = input_bytes + bytes([input_bytes[-1]] * (Config.unlock_key_length[input_bytes[UDSPara.SUB_FUNC_POSITION]] - 1))
        else:
            req_bytes = input_bytes
        return req_bytes

    def _log_packaging(self, soc) -> bool:
        print("log packaging start ...")
        rid_start = b'\x31\x01\xFE\x35' + soc.value.to_bytes(1, 'big')
        result, resp = self._req(rid_start)
        if result and resp[-1] == 0x00:
            rid_request_result = b'\x31\x03\xFE\x35' + soc.value.to_bytes(1, 'big')
            result, resp = self._req(rid_request_result)
            time.sleep(5)
            while result and resp[4] == 0x02:
                result, resp = self._req(rid_request_result)
                time.sleep(5)
            if result:
                if resp[4] == 0x00:
                    print("log packaging success")
                    result = True
                elif resp[4] == 0x01:
                    print("log packaging failed")
                    result = False
                else:
                    print("log packaging result unknown")
                    result = False
        else:
            print('log packaging failed')
        return result
    
    def _read_file(self, path) -> bool:
        result = False
        path_len = len(path)
        file_name = os.path.basename(path)
        if len(file_name):
            request_read_file = b'\x38\x04' + path_len.to_bytes(2,byteorder='big') + path.encode() + b'\x10'
            print('file pull start ...')
            result, resp = self._req(request_read_file)
            if result:
                file_size = int.from_bytes(resp[-8:], byteorder='big', signed=False)        # get log file size from resp
                result = self._data_transfer(resp[UDSPara.REQUEST_FILE_TRANSFER_MODE_POSI], file_name, file_size)
            if result:
                print('read file success')
            else:
                print('read file failed')
        else:
            print("no file in path")
        return result

    def _delete_file(self, path) -> bool:
        result = False
        path_len = len(path)
        file_name = os.path.basename(path)
        if len(file_name):
            request_read_file = b'\x38\x02' + path_len.to_bytes(2,byteorder='big') + path.encode()
            result, resp = self._req(request_read_file)
            if result:
                print('delete file success')
            else:
                print('delete file failed')
        else:
            print("no file in path")
        return result
 
    def _data_transfer(self, mode, file_name, file_size) -> bool:
        seq = 1
        result = False
        if mode ==UDSPara.FILE_TRANSFER_MODE_READ_FILE:
            file = open(os.path.join(self.__file_path, file_name), 'wb')
            result, uds_ret = self._req(UDSPara.TRANSFER_DATA.to_bytes(1, 'big') + seq.to_bytes(1, 'big'))
            while result and uds_ret[0] == (UDSPara.TRANSFER_DATA + 0x40) and uds_ret[1] == seq:
                file.write(uds_ret[2:])
                if seq == 255:
                    seq = 0
                else:
                    seq += 1
                result, uds_ret = self._req(UDSPara.TRANSFER_DATA.to_bytes(1, 'big') + seq.to_bytes(1, 'big'))
            result, uds_ret = self._req(UDSPara.REQUEST_TRANSFER_EXIT.to_bytes(1, 'big'))
            file.close()
            if result:
                result = (os.path.getsize(os.path.join(self.__file_path, file_name)) == file_size)
                if not result:
                    print('file size do not equal to 78 resp')
        return result

    def safe_ba2ascii(self, byte_stream):
        ret = ''
        if byte_stream[0] == UDSPara.ROUTINE_CONTROL or byte_stream[0] == UDSPara.ROUTINE_CONTROL + 0x40:
            ret = re.sub(r'[^\x20-\x7e]', r' ', byte_stream[4:].decode('ascii', errors='ignore'))
        elif byte_stream[0] == UDSPara.READ_DATA_BY_IDENTIFIER + 0x40 or byte_stream[0] == UDSPara.WRITE_DATA_BY_IDENTIFIER:
            ret = re.sub(r'[^\x20-\x7e]', r' ', byte_stream[3:].decode('ascii', errors='ignore'))
        elif byte_stream[0] == UDSPara.REQUEST_FILE_TRANSFER:
            ret = re.sub(r'[^\x20-\x7e]', r' ', byte_stream[4:int.from_bytes(byte_stream[4:5], byteorder='big')].decode('ascii', errors='ignore'))
        return ret

    def _req(self, req):
        result = False
        uds_ret = b''
        print("uds req : " + req.hex(" ") + " - " + self.safe_ba2ascii(req))
        # print("ascii: " + self.safe_ba2ascii(req))
        if self.doip_client.UDS_req_send(Config.target_phy_addr, req):
            ret = self.doip_client.UDS_resp_recv(Config.P2_CLIENT)
            if len(ret) == 0:
                print("no resp before P2Client timeout")
            else:
                if ret[0] == 0x76 and len(ret) > 5:
                    print("uds resp: " + ret[:5].hex(" ") + " ... (diag message length is " + str(len(ret)) + ")")
                else:
                    print("uds resp: " + ret.hex(" ") + " - " + self.safe_ba2ascii(ret))
                    # print("ascii: " + )
                uds_ret = ret
                while ret[0] == UDSPara.NEGATIVE_RESPONSE and ret[2] == UDSPara.NRC78:
                    ret = self.doip_client.UDS_resp_recv(Config.P2_CLIENT_STAR)
                    if len(ret) == 0:
                        print("no resp before P2Client* timeout")
                        break
                    else:
                        if ret[0] == 0x76:
                            print("uds resp: " + ret[:2].hex(" ") + " ... (diag message length is " + str(len(ret)) + ")")
                        else:
                            print("uds resp: " + ret.hex(" ") + " - " + self.safe_ba2ascii(ret))
                            # print("ascii: " + self.safe_ba2ascii(ret))
            if len(ret) != 0 and ret[0] != UDSPara.NEGATIVE_RESPONSE:
                uds_ret = ret
                result = True
        else:
            print("ERROR: UDS request failed")
        return result, uds_ret

    def _tester_present(self, interval):
        send_ret = True
        while self.__tester_present_flag and send_ret:
            send_ret = self.doip_client.UDS_req_send(Config.target_func_addr, UDSPara.TESTER_PRESENT.to_bytes(1, 'big') + UDSPara.ZERO_SUB_FUNCTION.to_bytes(1, 'big'))
            time.sleep(interval)

global client

def signal_handler(signum, frame):
    client.stop()

def is_hex_string(string):
    pattern = r"^[a-fA-F0-9]+$"
    return bool(re.match(pattern, string))

command = ['exit', 'pull master log', 'pull slave log', 'read file', 'delete file']

if __name__ == "__main__":
    try:
        current_path = os.path.dirname(os.path.abspath(__file__))
        client = UDSClient(current_path)
        signal.signal(signal.SIGINT, signal_handler)
        ret = client.start()
        loop = True
        while ret and loop:
            request = input('please input request: ')
            while request not in command and (len(request) % 2 != 0 or not is_hex_string(request)):
                request = input('please input request again (length should be hex and even): ')
            if request == "exit":
                loop = False
            else:
                # req_stream = bytes.fromhex(request)
                client.input_req(request)
                if request == "1101":
                    break

        client.stop()
    except Exception as e:
        # in case some thread crash but others keep running cause whole process could not shutdown
        traceback.print_exc()
        client.stop()