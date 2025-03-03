#!/bin/bash

echo -n "$1" | xxd -r -p -c 10000 | base64 -w 0
