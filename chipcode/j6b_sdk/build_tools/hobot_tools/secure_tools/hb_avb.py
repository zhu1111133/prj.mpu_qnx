#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import sys
from hb_sec import avb_sec

if __name__ == '__main__':
    avb = avb_sec()
    avb(*sys.argv[1:])

