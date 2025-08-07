#!/bin/bash

if [ -e ~/.local/bin/sphinx-build ]
then
  # If the operator returns true, print a message saying the file exists.
  SPHINXBIN=~/.local/bin/sphinx-build
elif [ -e /usr/local/bin/sphinx-build ]
then
  # assume SPHINX installes on PATH /usr/bin or /usr/local/bin 
  SPHINXBIN=/usr/local/bin/sphinx-build
elif [ -e /usr/bin/sphinx-build ] 
then
  SPHINXBIN=/usr/bin/sphinx-build
else
  echo "Sphinx not found - check your installation\n"
  exit 1
fi

$SPHINXBIN -M html source build
