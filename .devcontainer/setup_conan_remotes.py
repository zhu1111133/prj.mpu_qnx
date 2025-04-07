#!/usr/bin/env python3

"""
   Copyright (C) 2024 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file
   as well as the communication of its contents to others without
   express authorization is prohibited. Offenders will be held
   liable for the payment of damages. All rights reserved in the
   event of the grant of a patent, utility model or design.
"""

# Script to automatically setup all needed conan remotes

import netrc
import os
import subprocess
import sys
from conan import conan_version

# Print the Conan version
print(f"[INFO] Conan version: {conan_version}")

# Extract the major version
conan_major_version = conan_version.major

print("[INFO] This script will setup the conan remotes.")

# Check if NETRC file exists
try:
    n = netrc.netrc()
    print("[INFO] Attempting to authenticate conan remotes with netrc credentials...")
except FileNotFoundError:
    print("Warning: Skipping conan authentication as netrc file was not found")
    sys.exit(0)

# Get the list of Conan remotes
remotes = subprocess.run(
    ["conan", "remote", "list"], capture_output=True, text=True, check=True
).stdout.splitlines()

# Loop through all the available remotes
for remote in remotes:
    remote_name, remote_url = remote.split()[0].replace(':', ''), remote.split()[1]

    # Extract the base URL to match against .netrc machines
    conan_server = remote_url.split("/")[2]

    # Check if the Conan server matches any machine in ~/.netrc
    auth = n.authenticators(conan_server)
    if auth:
        username, _, password = auth
    else:
        print(f"Error: No credentials found for {remote_name} ({remote_url}). Please update credential!")
        sys.exit(1)

    # Login to the Conan remote using the extracted credentials
    conan_options = []
    if conan_major_version < 2:
        conan_options = ["conan", "user", "-p", password, "-r", remote_name, username]
    else:
        conan_options = ["conan", "remote", "login", "-p", password, remote_name, username]

    # Check if dry run mode is enabled
    if os.getenv("DRY_RUN", "0") == "1":
        conan_options[3] = "*****************"
        print(f"Dry run mode enabled. The following command would be executed: {conan_options}")
    else:
        try:
            print(f"Authenticating {remote_name} ({remote_url})...")
            subprocess.run(conan_options, check=True)
        except subprocess.CalledProcessError:
            print(f"Error: Failed to log in to Conan remote '{remote_name}'")
            sys.exit(1)

# Finished with conan login
print("[INFO] Conan login done successfully")
