#!/bin/bash
openssl ecparam -out ecdsa-private-key.pem -name prime256v1 -genkey
openssl req -new -x509 -days 3650 -key ecdsa-private-key.pem -out RCA.bin
openssl x509 -in ./RCA.bin -outform der -out hsmrca
openssl x509 -inform der -in ./hsmrca -text -noout
