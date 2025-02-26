"""
Socket utils for test synchronizer/control channel.
"""

import socket
import struct
import logging
import os
import fcntl

logger = logging.getLogger()


class ServSock():
    """
    Helper class for Scapy synchronization socket.
    """

    MAX_MESSAGE_LENGTH = 128

    def __init__(self, ip_addr: str, port: int):
        """The constructor of the class, which is creating a TCP socket, and starts to
        listen and accept incoming connections on the designated IPv4 address and PORT.

        Args:
            IP (str): the IPv4 address that is used
            PORT (int): the PORT that is used
        """
        self.__s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.__s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.__blocking = True
        self.__s.bind((ip_addr, port))
        self.__s.listen(1)
        self.__conn = None
        self.accept()

    def accept(self):
        """Accepts a connection.
        Populates __conn and __addr.
        Returns:
            (__conn, __addr)
        """
        if self.__conn is not None:
            logger.warning(
                'Discarding old connection object to accept new incoming connections!')
            self.__conn.close()
        self.__conn, self.__addr = self.__s.accept()
        return (self.__conn, self.__addr)
    
    def __repr__(self) -> str:
        to_print = str("CONTROL_CHANNEL OBJECT { ")
            
        if self is None:
            to_print += " NOT CREATED! }"
            return to_print
        to_print += "< at " + str(id(self)) + " >; "
            
        try:
            # Attempt to get the peer name
            peer_address = self.__conn.getpeername()
            to_print += f"< Socket is connected to client {peer_address} >; "
        except OSError:
            to_print += "< NOT connected! > }"
            return to_print
            
        if self.__blocking:
            to_print += " < Operating in BLOCKING MODE >; "
        else:
            to_print += " < Operating in NON-BLOCKING MODE >; "
                            
        try:
            msg = self.__conn.recv(ServSock.MAX_MESSAGE_LENGTH, socket.MSG_PEEK)
            to_print += f"< BUFFER is NOT EMPTY! Containing {len(msg)} bytes; Content: {msg} > "
        except BlockingIOError:
            to_print += "< BUFFER is EMPTY! > "
            
        to_print += " }"
        return to_print   

    def get_message(self, length: int = MAX_MESSAGE_LENGTH, timeout=10) -> str:
        """Returns the message received from radar or fusion.
        The expected result should be a string.
        Returns:
            _type_: str
        """
        msg = str()
        self.__conn.settimeout(timeout)
        data = self.__conn.recv(length)
        logger.info('Received: bytes %s', len(data))
        msg = data.decode()
        return msg

    def get_byte_array(self, length, timeout=10):
        """Returns the message received from radar or fusion.
        The expected result should be a bytearray.
        Returns:
            _type_: bytearray
        """
        self.__conn.settimeout(timeout)
        data = self.__conn.recv(length)
        logger.info('Received: bytes %s', len(data))
        return data

    def send_byte_array(self, data: bytearray()) -> None:
        """Sends an array of bytes to the connected client

        Args:
            data (bytearray): The array of bytes we want to send.
        """
        self.__conn.sendall(data)

    def send_message(self, msg: str) -> None:
        """Sends a message to the connected client.

        Args:
            msg (str): The message we want to send.
        """
        self.__conn.sendall(msg.encode())

    def __close(self) -> None:
        """Closes the current socket, and allows reusing the IPv4 address provided.
        """
        self.__s.setsockopt(
            socket.SOL_SOCKET, socket.SO_LINGER, struct.pack('ii', 1, 0))
        self.__s.close()

    def __del__(self):
        """_summary_ Destroys the current object and closes the connection.
        """
        self.__close()
