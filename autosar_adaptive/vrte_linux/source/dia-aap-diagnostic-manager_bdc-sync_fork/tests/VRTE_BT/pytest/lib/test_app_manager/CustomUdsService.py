########################################################################################################################
# \file
#
# \brief  Standard libraries required to run this program
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
########################################################################################################################
import socket
import sys
import binascii
import time

def transmitCustomUdsMessage(hostname, port, f_SendString=None, f_LogString=None, f_LogEnabled=0, f_ExpectedResponseString='>'):

    # Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    sock.settimeout(5)

    msg = "- Sending Custom UDS Message through TCP to TestApp"
    print (msg)

    try:
        # Connect the socket to the port where the server is listening
        server_address = (hostname, int(port))
        if(f_LogEnabled):
            msg = '- Connecting to '+ str(server_address)
            print (msg)
        sock.connect(server_address)
    except OSError as err:
        msg = "- Exception caught : " + str(err)
        print (msg)
        return False

    ret = False
    try:
        print('TX: %s --> %s [Timestamp %f ]'%(f_SendString,f_LogString,time.time()))
        sendString=f_SendString.replace(' ','')
        sock.send(binascii.unhexlify(sendString))

        t = time.time()
        while((time.time()-t) < 1.5): #timeout time 1.5s
            rsp = sock.recv(8)
            if rsp:
                break
            
        print ('RX: %s [Timestamp %f ]'%(binascii.hexlify(rsp),time.time()))
        if(binascii.unhexlify(f_ExpectedResponseString.replace(' ',''))==rsp):
            ret = True
        else:
            print('Response is not expected. Expected: %s'%f_ExpectedResponseString.replace(' ',''))

    finally:
        if(f_LogEnabled):
            msg = '\n- Closing socket'
            print (msg)
        sock.close()

    return ret

if __name__ == "__main__":
    # execute only if run as a script
    hostname = "127.0.0.1"
    port = 13040
    #print('Number of arguments: {}'.format(len(sys.argv)))
    #print('Argument(s) passed: {}'.format(str(sys.argv)))
    if len(sys.argv) < 4:
        print ("Request and Response Data not given as parameter")
        print ("usage: python CustomUdsService.py <Send Data> <Log String> <Expected Response Data> [<port>]")
        sys.exit(-1)
    f_SendString = sys.argv[1]
    f_LogString = sys.argv[2]
    f_ExpectedResponseString = sys.argv[3]
    if len(sys.argv) > 4:
        port = int(sys.argv[4])
    print ("hostname: " + hostname)
    print ("port: " + str(port))
    print ("f_SendString: " + f_SendString)
    print ("f_LogString: " + f_LogString)
    print ("f_ExpectedResponseString: " + f_ExpectedResponseString)
    transmitCustomUdsMessage(hostname, port, f_SendString, f_LogString, 0, f_ExpectedResponseString)
