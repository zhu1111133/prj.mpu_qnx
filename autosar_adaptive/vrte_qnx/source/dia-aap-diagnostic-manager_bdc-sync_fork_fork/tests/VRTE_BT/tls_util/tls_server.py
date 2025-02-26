#!/usr/bin/env python
# @copyright 2024 ETAS GmbH. All rights reserved.

"""
TLS Server Module

This module implements a basic TLS (Transport Layer Security) server using Python's built-in
`ssl` and `socket` libraries.
It is designed to accept secure connections from clients, optionally process clear text messages,
and respond accordingly. The server enforces TLS versions up to 1.2 for enhanced security and loads
its certificate and private key from specified PEM files to establish a secure context.

Features:
- Creates an SSL context with CLIENT_AUTH as the purpose.
- Enforces TLS version 1.0 to 1.2 for connections.
- Loads server's certificate and private key from PEM files.
- Binds to a specified address and listens for incoming connections.
- Accepts connections and optionally processes messages in clear text or hexadecimal format.
- Logs all operations, including data received and sent, using the standard logging module.

Usage:
The server requires the server's certificate and private key to be specified in PEM format.
It can be run with optional arguments to specify behavior such as processing messages in clear text.

Note:
This is a basic implementation intended for development purposes. It can be used as Mock for the
binary tests which requires a TLS connection until diagnostic manager supports TLS connections.
"""

# server.py
import socket
import ssl
import logging
import binascii
import argparse

def setup_logging():
    """
    Setup logging configuration to log INFO level messages to the console.
    """
    logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

def setup_context():
    """
    Setup an SSL context with CLIENT_AUTH as the purpose and load the server's certificate and private key.
    """
    logging.info("Creating a new SSL context with the purpose set to CLIENT_AUTH")
    context = ssl.create_default_context(ssl.Purpose.CLIENT_AUTH)

    # Enforce TLS up to 1.2 only
    context.minimum_version = ssl.TLSVersion.TLSv1
    context.maximum_version = ssl.TLSVersion.TLSv1_2

    logging.info("Loading the server's certificate and private key from PEM files. Using the following files: ../certificates/server_cert.pem, ../certificates/server_key.pem")
    context.load_cert_chain(certfile='../certificates/server_cert.pem', keyfile='../certificates/server_key.pem')
    return context

def run_server(context, clear_text):
    """
    Run the server by creating a new socket, binding it to the address ('localhost', 3496),
    listening for incoming connections, and accepting them. Process incoming messages in clear text
    or hexadecimal format based on the clearText flag.
    """
    logging.info("Creating a new socket")
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM, 0) as sock:
        logging.info("Binding the socket to the address ('localhost', 3555)")
        sock.bind(('localhost', 3555))
        logging.info("Listening for incoming connections")
        sock.listen(5)
        logging.info("Accepting incoming connections")
        with context.wrap_socket(sock, server_side=True) as ssock:
            conn, addr = ssock.accept()
            while True:
                try:
                    logging.info("Receiving data from the client")
                    data = conn.recv(1024)
                    if not data:
                        break

                    if clear_text:
                        decoded_data = data.decode('utf-8', errors='replace')
                        logging.info("RX: %s", decoded_data)
                        response = 'Answering : ' + decoded_data
                        logging.info("TX: %s", response)
                        conn.sendall(response.encode('utf-8'))
                    else:
                        hex_data = binascii.hexlify(data).decode('utf-8')
                        spaced_hex_data = ' '.join(hex_data[i:i+2] for i in range(0, len(hex_data), 2))
                        logging.info("RX Hex: %s", hex_data)

                        if hex_data == '03fc00050000000b0767000000000000000000':
                            logging.info('Received routing request')
                            # Convert hex string to bytes
                            data_to_send = bytes.fromhex("03fc00060000000d07670747100000000000000000")
                            conn.sendall(data_to_send)
                            # Format the bytes as a space-separated string and log it
                            formatted_data = ' '.join(f'{byte:02x}' for byte in data_to_send)
                            logging.info("TX: Hex: %s", formatted_data)
                        elif hex_data == '03fc800100000006076707471001':
                            logging.info('Received diagnostic session control to session 01')

                            # send positive acknowledgement message
                            data_to_send = bytes.fromhex("03fc800200000006076707471001")
                            conn.sendall(data_to_send)
                            logging.info("TX ACK: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))

                            # send response message
                            data_to_send = bytes.fromhex("03fc80010000000a074707675001003201f4")
                            conn.sendall(data_to_send)
                            logging.info("TX RSP: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))

                        elif hex_data == '03fc800100000006076707471002':
                            logging.info('Received diagnostic session control to session 02')

                            # send positive acknowledgement message
                            data_to_send = bytes.fromhex("03fc800200000006076707471002")
                            conn.sendall(data_to_send)
                            logging.info("TX ACK: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))

                            # send response message
                            data_to_send = bytes.fromhex("03fc80010000000a074707675002003201f4")
                            conn.sendall(data_to_send)
                            logging.info("TX: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))

                        elif hex_data == '03fc800100000006076707471003':
                            logging.info('Received diagnostic session control to session 03')

                            # send positive acknowledgement message
                            data_to_send = bytes.fromhex("03fc800200000006076707471003")
                            conn.sendall(data_to_send)
                            logging.info("TX ACK: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))

                            data_to_send = bytes.fromhex("03fc80010000000a074707675003003201f4")
                            conn.sendall(data_to_send)
                            logging.info("TX: Hex: %s", ' '.join(f'{byte:02x}' for byte in data_to_send))
                        else:
                            logging.info("RX spaced Hex: %s", spaced_hex_data)
                            response = 'Answering in Hex: ' + spaced_hex_data
                            logging.info("TX: %s", response)
                            conn.sendall(response.encode('utf-8'))
                except ConnectionResetError:
                    logging.error("Connection closed by the client")
                    break
                except BrokenPipeError:
                    logging.error("Client closed the connection before the data could be sent")
                    break
        logging.info("Closing the connection")

def main():
    """
    Main function to run the TLS server. Parses optional arguments to specify behavior.
    """
    parser = argparse.ArgumentParser(description="TLS Server")
    parser.add_argument("--clearText", action="store_true", help="Output received data as clear text if true, otherwise as hex data.")
    args = parser.parse_args()

    print("This is the TLS Server\n")
    setup_logging()
    context = setup_context()
    run_server(context, args.clearText)

if __name__ == "__main__":
    main()
