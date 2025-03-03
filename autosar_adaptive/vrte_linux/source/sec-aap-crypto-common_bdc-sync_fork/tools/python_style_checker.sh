#!/bin/bash

[[ $# -lt 1 ]] && echo "error: no python file given" && exit 1

black "$1"
flake8 "$1"
