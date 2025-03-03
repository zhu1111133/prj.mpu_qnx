#!/bin/bash

if [ "$#" -lt 2 ]; then
    echo "Usage: publish.sh DOCUPEDIA_ROOT DOCUPEDIA_TOKEN"
	echo "         DOCUPEDIA_ROOT: e.g. Inter+Node+Communication, if document shall be published in https://inside-docupedia.bosch.com/confluence/display/ESPHome/Inter+Node+Communication"
	echo "         DOCUPEDIA_TOKEN: your Personal Access Token from  https://inside-docupedia.bosch.com/confluence/plugins/personalaccesstokens/usertokens.action"
    exit 0
fi

export DOCUPEDIA_KEY="ESPHome"
export DOCUPEDIA_ROOT="$1"
export DOCUPEDIA_PAT="$2"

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

$SPHINXBIN -E -a -b confluence doc build