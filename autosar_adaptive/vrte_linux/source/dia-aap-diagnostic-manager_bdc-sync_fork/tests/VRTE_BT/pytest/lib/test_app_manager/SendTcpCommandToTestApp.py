########################################################################################################################
# \file
#
# \brief  Function for sending a TCP command to a test application and fetch the result.
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import socket
import struct

def SendTcpCommandToTestApp(f_hostName, f_port, f_command, f_expectedReturnBytes = 1):
    # Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    sock.settimeout(5)
    
    msg = "\n- Sending f_command through TCP to GenericTestApp"

    try:
        # Connect the socket to the f_port where the server is listening
        server_address = (f_hostName, int(f_port))
        msg += '\n- Connecting to '+ str(server_address)
        print (msg)
        sock.connect(server_address)
    except OSError as err:
        msg += "\n- Exception caught : " + str(err)
        print (msg)
        return False

    try:
        packet = struct.pack('i', f_command)
        sock.send(packet)

        # Look for the response
        amount_received = 0
        amount_expected = f_expectedReturnBytes
        returnString = ''
        while amount_received < amount_expected:
            data = sock.recv(1)
            returnString += ('%s '%data.hex())
            
            amount_received += len(data)
            if (len(data) == 0):
                print('\n- Error: Received empty data')
                break;
            elif (data[0] == 0xFF):
                print ('\n- Received NEG ACK ')
                returnString = None
                break

    finally:
        print ('\n- Closing socket')
        sock.close()

    print('returnString = %s'%returnString)
    return returnString

if __name__ == "__main__":
    # execute only if run as a script
    f_hostName = "127.0.0.1"
    f_port = 14000
    f_command = 0x04
    print ("f_hostName: " + f_hostName)
    print ("f_port: " + str(f_port))
    print ("f_command: " + str(f_command))
    SendTcpCommandToTestApp(f_hostName, f_port, f_command)
