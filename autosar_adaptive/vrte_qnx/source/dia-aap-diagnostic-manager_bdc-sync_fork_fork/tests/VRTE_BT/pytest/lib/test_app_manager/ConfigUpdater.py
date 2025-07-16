########################################################################################################################
# \file
#
# \brief  Standard libraries required to run this program
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import socket
import os
import json
import sys
import struct
from pathlib import Path

def SendTimeoutFromJsonToUdsservicesTestApp(netConfig, filename):
    return SendTimeoutFromJson(netConfig.ipAddress, netConfig.rbDiagUdsservicesTestAppPort, filename)

def SendTimeoutFromJsonToUdsservicesTestAppUcm(netConfig, filename):
    return SendTimeoutFromJson(netConfig.ipAddress, netConfig.rbDiagUdsservicesTestAppUcmPort, filename)

def SendTimeoutFromJson(hostname, port, filename):
    if not os.path.isfile(filename):
        print ("filename: " + filename + " does not exist")
        return False

    # Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    sock.settimeout(5)

    msg = "\n- Sending Timmeout Value from JSON File through TCP to GenericTestApp"

    try:
        # Connect the socket to the port where the server is listening
        server_address = (hostname, int(port))
        msg += '\n- Connecting to '+ str(server_address)
        print (msg)
        sock.connect(server_address)
    except OSError as err:
        msg += "\n- Exception caught : " + str(err)
        print (msg)
        return False

    ret = False
    try:
        with open(filename, 'r') as f:
            data = json.load(f)
            json_data = json.dumps(data, sort_keys=False, indent=2)

        result = json_data.find('"time_out":')
        if(result > 0):
            timeOut = ""
            timeoutChar = ''
            loopCnt=0
            while (timeoutChar != ','):
                timeoutChar = json_data[result+len('"time_out": ')+loopCnt]
                loopCnt+=1
                if(timeoutChar != ','):
                    timeOut+=timeoutChar
            TimeoutVal = int(timeOut)
            if(TimeoutVal > 0):
                print("TimeOut Value from json file (in integer): ",TimeoutVal)
                packet = struct.pack('III', 0x03, len(timeOut), TimeoutVal)
                sock.send(packet)
                message = 'C'
                # Look for the response
                amount_received = 0
                amount_expected = len(message)
                while amount_received < amount_expected:
                    data = sock.recv(1)
                    amount_received += len(data)
                    if (len(data) == 0):
                        msg = '\n- Error: Received empty data'
                    elif (data[0] == 0x01):
                        msg = '\n- Received POS ACK '
                        print (msg)
                        ret = True
                    elif (data[0] == 0xFF):
                        msg = '\n- Received NEG ACK '
                        print (msg)
                    else:
                        msg = '\n- Received error value' + str(data)
                        print (msg)
                ret = True
            else:
                print("timeout configured in json file is 0. Please disable the response after timeout bit for the same.")
                ret = False
        else:
            print("Unable to find the timeout string in the provided json file")
            ret = False
    finally:
        msg = '\n- Closing socket'
        print (msg)
        sock.close()

    return ret

def SendJsonFileToUdsservicesTestApp(netConfig, filename):
    return SendJsonFileTCP(netConfig.ipAddress, netConfig.rbDiagUdsservicesTestAppPort, filename)

def SendJsonFileToUdsservicesTestAppUcm(netConfig, filename):
    return SendJsonFileTCP(netConfig.ipAddress, netConfig.rbDiagUdsservicesTestAppUcmPort, filename)

def SendJsonFileTCP(hostname, port, filename):
    json_file = Path(filename)
    bin_file = json_file.with_suffix('.bin')

    if not json_file.exists():
        print ("filename: " + filename + " does not exist")
        return False

    # convert json file to flatbuffer bin file
    flatc_cmd = './flatc'
    if os.name == 'nt':
        flatc_cmd = 'flatc'
    command = f'{flatc_cmd} -o {str(json_file.parent)} --binary TestAppData.fbs {str(json_file)}'
    if os.system(command) != 0:
        print(f'"{command}" failed!')
        return False

    # Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    sock.settimeout(5)

    msg = "\n- Sending JSON File through TCP to GenericTestApp"

    try:
        # Connect the socket to the port where the server is listening
        server_address = (hostname, int(port))
        msg += '\n- Connecting to '+ str(server_address)
        print (msg)
        sock.connect(server_address)
    except OSError as err:
        msg += "\n- Exception caught : " + str(err)
        print (msg)
        return False

    try:
        ret = False
        with open(bin_file, 'rb') as f:
            bin_data = f.read(-1)

        packet = struct.pack('II', 0x02, len(bin_data))
        packet += bin_data
        sock.send(packet)

        message = 'C'
        # Look for the response
        amount_received = 0
        amount_expected = len(message)
        while amount_received < amount_expected:
            data = sock.recv(1)
            amount_received += len(data)
            if (len(data) == 0):
                msg = '\n- Error: Received empty data'
            elif (data[0] == 0x01):
                msg = '\n- Received POS ACK '
                print (msg)
                ret = True
            elif (data[0] == 0xFF):
                msg = '\n- Received NEG ACK '
                print (msg)
            else:
                msg = '\n- Received error value' + str(data)
                print (msg)

    finally:
        msg = '\n- Closing socket'
        print (msg)
        sock.close()

    return ret

if __name__ == "__main__":
    # execute only if run as a script
    hostname = "127.0.0.1"
    port = 14000
    #print('Number of arguments: {}'.format(len(sys.argv)))
    #print('Argument(s) passed: {}'.format(str(sys.argv)))
    if len(sys.argv) < 2:
        print ("Path to config file not given as first parameter")
        print ("usage: python ConfigUpdater.py <TestAppData file name> [<port>]")
        sys.exit(-1)
    filename = sys.argv[1]
    if not os.path.isfile(filename):
        print ("filename: " + filename + " does not exist")
        sys.exit(-1)
    if len(sys.argv) > 2:
        port = int(sys.argv[2])
    print ("hostname: " + hostname)
    print ("port: " + str(port))
    print ("filename: " + filename)
    SendJsonFileTCP(hostname, port, filename)
