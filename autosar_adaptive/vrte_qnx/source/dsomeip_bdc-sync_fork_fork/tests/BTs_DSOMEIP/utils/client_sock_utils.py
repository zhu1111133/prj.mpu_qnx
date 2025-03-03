"""
Socket utils for test synchronizer/control channel.
"""

import socket
import struct
import logging
import time
import os
import fcntl

logger = logging.getLogger()
logger.setLevel(logging.INFO)


class ClientSock():
    """
    Helper class for Scapy synchronization socket.
    """

    MAX_MESSAGE_LENGTH = 128
    DEFAULT_POLL_RATE = 0.1

    def __init__(self, ip_addr: str, port: int, poll_rate: int = DEFAULT_POLL_RATE):
        """The constructor of the class, which is creating a TCP socket, and starts to
        listen and accept incoming connections on the designated IPv4 address and PORT.

        Args:
            IP (str): the IPv4 address that is used
            PORT (int): the PORT that is used
        """
        self.__s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.__s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.__IP = ip_addr
        self.__port = port
        self.__blocking = True
        self.__poll_rate = poll_rate
        logger.info(f'Attempting to connect to {ip_addr}:{port}...')
        self.connect(ip_addr, port)
        logger.info(f'Connected to {ip_addr}:{port}...')
        
    def __repr__(self) -> str:
        self.set_non_blocking()
        to_print = str("CONTROL_CHANNEL OBJECT { ")
            
        if self is None:
            to_print += " NOT CREATED! }"
            return to_print
        to_print += "< at " + str(id(self)) + " >; "
            
        try:
            # Attempt to get the peer name
            peer_address = self.__s.getpeername()
            to_print += f"< Socket is connected to client {peer_address} >; "
        except OSError:
            to_print += "< NOT connected! > }"
            return to_print
            
        if self.__blocking:
            to_print += " < Operating in BLOCKING MODE >; "
        else:
            to_print += " < Operating in NON-BLOCKING MODE >; "
                            
        try:
            msg = self.__s.recv(ClientSock.MAX_MESSAGE_LENGTH, socket.MSG_PEEK)
            to_print += f"< BUFFER is NOT EMPTY! Containing {len(msg)} bytes; Content: {msg} > "
        except BlockingIOError:
            to_print += "< BUFFER is EMPTY! > "
            
        to_print += " }"
        return to_print   

        
    def set_non_blocking(self) -> None:
        """Set socket non-blocking mode. This disables the blocking status flag.
        """
        logger.debug('Set non blocking mode for socket')
        fcntl.fcntl(self.__s, fcntl.F_SETFL, os.O_NONBLOCK)
        self.__blocking = False
        
    def connect(self, IP: str, port: int) -> None:
        """Connect to designated peer represented by IP:port.
        Retries every <poll_rate> seconds to connect to the designated peer.
        Args:
            IP (str): IPv4 address of peer
            port (int): port of peer
        """
        old_poll_rate = self.__poll_rate
        while True:
            try:
                self.__s.connect((IP, port))
                break
            except Exception as e:
                logger.error(f'Error while attempting to connect to {IP}:{port}! Reason: {e}')
                logger.debug('Trying to connect again...')
                self.__close()
                self.__init(IP, port)
                self.__poll_rate = old_poll_rate
                time.sleep(self.__poll_rate)

    def get_message(self, length: int = MAX_MESSAGE_LENGTH, timeout=10) -> str:
        """Returns the message received from radar or fusion.
        The expected result should be a string.
        Returns:
            _type_: str
        """
        msg = str()
        self.__s.settimeout(timeout)
        data = self.__s.recv(length)
        logger.info('Received %s bytes', len(data))
        msg = data.decode()
        return msg

    def get_byte_array(self, length, timeout=10) -> bytearray:
        """Returns the message received from radar or fusion.
        The expected result should be a bytearray.
        Returns:
            _type_: bytearray
        """
        msg = str()
        self.__s.settimeout(timeout)
        data = self.__s.recv(length)
        logger.info('Received %s bytes', len(data))
        return data

    def send_byte_array(self, data: bytearray) -> None:
        """Sends an array of bytes to the connected client

        Args:
            data (bytearray): The array of bytes we want to send.
        """
        self.__s.send(data)

    def send_message(self, msg: str) -> None:
        """Sends a message to the connected client.

        Args:
            msg (str): The message we want to send.
        """
        self.__s.send(msg.encode())

    
         
    def establish_connection(self) -> str:
        """_summary_ This function is needed because the connection occurs on
        the other side later, so some synchronization is needed until that
        point. It polls until the first command arrives on the socket and
        then, returns it's value.

        Returns:
            str : First value command that is transmitted in order to establish
            a connection.
        """
        if self.__poll_rate is None:
            raise ValueError("Error! Object must be created while attempting to access this method!")
        if self.__blocking:
            raise ValueError("Error! In order to use this, socket must be created in non blocking mode!")
        message = str()
        while(True) : # this gives time to scapy to reach the point were connection is established
            # socket is created to operate in non-blocking mode
            self.__close()
            time.sleep(self.__poll_rate)
            IP, port = self.__IP, self.__port
            self.__init__(IP, port)
            try :
                message = self.get_message(1, 1)
                if len(message) != 0 :
                    break
            except socket.error:
                logger.debug('Still waiting for connection to be established...')
                continue
        return message
    
    def __close(self) -> None:
        """Closes the current socket, and allows reusing the IPv4 address provided.
        """
        self.__s.setsockopt(
            socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
        self.__s.close()

    def __del__(self):
        """_summary_ Destroys the current object and closes the connection.
        """
        try:
            self.__close()
        except OSError: # this is for the cases when socket is already closed
            pass
        
