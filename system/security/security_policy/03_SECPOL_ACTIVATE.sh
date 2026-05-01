#!/bin/sh
# Required input:  $SECPOL_ACTIVATE
# Assumed being sourced from /etc/profile.d/03_SECPOL_ACTIVATE.sh
if [ "$SECPOL_ACTIVATE" = true ]; then
    echo "SECPOL_ACTIVATE is true - Executing secpolpush."
    ln -Ps /var/tmp/secpol.bin /proc/boot/secpol.bin
    secpolpush
elif [ "$SECPOL_ACTIVATE" = debug ]; then
    echo "SECPOL_ACTIVATE is debug - Executing debugging mode."
    ln -Ps /var/tmp/secpol.bin /proc/boot/secpol.bin
    secpolpush
    on -T secpolgen_t secpolgenerate -lv
else
    echo "SECPOL_ACTIVATE is not true - Secpolgenerate being executed."
    secpolgenerate -u -t 50
    ln -Ps /lib/libsecpol-gen.so.1 /proc/boot/libsecpol.so.1
    secpolpush 
fi