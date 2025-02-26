#!/usr/bin/env python
# @copyright 2024 ETAS GmbH. All rights reserved.

"""
This module implements a simple TLS client using Python's built-in ssl module.
It sets up an SSL context, loads the client's certificate and private key, and
establishes a secure connection to a server. It then sends a series of messages
to the server and logs the server's responses.
"""

# client.py
import socket
import ssl
import time
import logging

def setup_logging():
    '''
    Set up the logging module to print the log messages to the console.
    The log messages will include the timestamp, the log level, and the message.
    '''
    logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')

def setup_context():
    '''
    Create a new SSL context with the purpose set to SERVER_AUTH. This context is configured with
    default settings for the specified purpose. Load the client's certificate and private key from
    PEM files. The certfile string must be the path to a single file in PEM format containing
    the certificate as well as any number of CA certificates needed to establish the certificate’s
    authenticity. The keyfile string, if present, must point to a file containing the private key.
    If the private key is encrypted, a password will be needed to load it. Load a set of
    “certification authority” (CA) certificates used to validate other peers’ certificates when
    `verify_mode` is `CERT_REQUIRED`. The cafile string, if present, is the path to a file of
    concatenated CA certificates in PEM format.
    '''
    logging.info("Creating a new SSL context with the purpose set to SERVER_AUTH")
    context = ssl.create_default_context(ssl.Purpose.SERVER_AUTH)

    # Enforce TLS up to 1.2 only
    context.minimum_version = ssl.TLSVersion.TLSv1
    context.maximum_version = ssl.TLSVersion.TLSv1_2

    logging.info("Loading the client's certificate and private key from PEM files. Using the folllowing files: ../certificates/client_cert.pem, ../certificates/client_key.pem")
    context.load_cert_chain(certfile='../certificates/client_cert.pem', keyfile='../certificates/client_key.pem')

    logging.info("Loading a set of 'certification authority' (CA) certificates used to validate other peers' certificates. Using the following file: server_cert.pem")
    context.load_verify_locations(cafile='../certificates/server_cert.pem')
    return context

def run_client(context):
    '''
    Create a new socket and connect to the server. Wrap the socket with the SSL context. Send
    three messages to the server and print the server's response. Close the connection after
    sending the messages.
    '''
    logging.info("Creating a new socket")
    with socket.create_connection(('localhost', 3555)) as sock:
        logging.info("Wrapping the socket with the SSL context")
        with context.wrap_socket(sock, server_hostname='localhost') as ssock:
            logging.info("Sending messages to the server")
            for i in range(3):
                message = f'Hello, server! This is message number {i+1}'
                logging.info("TX: %s", message)
                ssock.sendall(message.encode('utf-8'))
                data = ssock.recv(1024)
                decoded_data = data.decode('utf-8')
                logging.info('RX: %s', repr(decoded_data))
            logging.info("Closing the connection")
            time.sleep(1)

def main():
    '''
    The main function of the script. This function is executed when the script is run. It prints
    a message to the console, sets up the logging module, creates the SSL context, and runs the
    client.
    '''
    print("This is the TLS Client\n")
    setup_logging()
    context = setup_context()
    run_client(context)

if __name__ == "__main__":
    main()
