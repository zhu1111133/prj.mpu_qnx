#!/bin/bash

echo -n "$1" | base64 -d -w 0 | xxd -p -c 10000
