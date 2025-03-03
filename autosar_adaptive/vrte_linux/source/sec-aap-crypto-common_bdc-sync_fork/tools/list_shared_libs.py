#!/usr/bin/python3

import configparser
import os


parser = configparser.ConfigParser(allow_no_value=True)

parser.read('conanbuildinfo.txt')

for key in parser['libdirs']:
    print(key)
