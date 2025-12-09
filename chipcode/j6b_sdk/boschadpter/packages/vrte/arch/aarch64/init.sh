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

# --- Step 1: Set MAC on physical interface first ---
if ifconfig -a | grep -q "dwceqos0"; then
    echo "Setting MAC address for dwceqos0..."
    ifconfig dwceqos0 ether 02:51:52:00:00:0B
else
    echo "Warning: Interface dwceqos0 not found, skipping MAC address configuration."
fi

# --- Step 2: Create VLAN interface if needed ---
if ! ifconfig -a | grep -q "dwceqos0.62"; then
    echo "Creating network interface dwceqos0.62..."
    ifconfig dwceqos0.62 create
fi

# --- Step 3: Configure VLAN IP and ARP table---
echo "Configuring IP for dwceqos0.62..."
ifconfig dwceqos0.62 inet 192.168.62.11 netmask 255.255.255.0 up
arp -d -a
arp -s 192.168.62.31 02:51:52:00:00:1F

# --- Step 4: Run VRTE startup if available ---
if [ -f /opt/vrte/etc/startup.sh ]; then
    echo "VRTE: startup found, executing..."
    /opt/vrte/etc/startup.sh
else
    echo "VRTE: startup not found."
fi

echo "BSW: Initialization complete."
