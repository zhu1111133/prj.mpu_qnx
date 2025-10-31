#!/bin/sh
set -e

echo "BSW: App initialization"

# Remount /opt as read-write (temporary)
if mount | grep -q 'on /opt '; then
    echo "Remounting /opt as read-write..."
    mount -uw /opt
else
    echo "Warning: /opt not mounted, skipping remount."
fi

# Setup Ethernet interface dwceqos1.62 if not present
if ! ifconfig -a | grep -q "dwceqos1.62"; then
    echo "Creating network interface dwceqos1.62..."
    ifconfig dwceqos1.62 create
fi

# Configure IP address and bring up interface
echo "Configuring IP for dwceqos1.62..."
ifconfig dwceqos1.62 inet 192.168.62.11 netmask 255.255.255.0 up

# Run VRTE startup script if available
if [ -f /opt/vrte/etc/startup.sh ]; then
    echo "VRTE: startup found, executing..."
    /opt/vrte/etc/startup.sh
else
    echo "VRTE: startup not found."
fi

echo "BSW: Initialization complete."
