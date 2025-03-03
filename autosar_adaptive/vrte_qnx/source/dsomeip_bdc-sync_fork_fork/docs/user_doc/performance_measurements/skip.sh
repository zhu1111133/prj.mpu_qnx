#!/usr/bin/bash

MY_FILE=${1}

tmpfile=$(mktemp /tmp/abc-script.XXXXXX)
tail -n+5 ${MY_FILE} > ${tmpfile}
mv ${tmpfile} ${MY_FILE}



# create file descriptor 3 for writing to a temporary file so that# echo ... >&3 writes to that fileexec 3>"$tmpfile"