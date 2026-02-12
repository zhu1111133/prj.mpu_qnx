#!/usr/bin/env python3
"""
Test script to print ECUPKI Client Library version information.

This script loads the ECUPKI client library and prints its version details.
"""

import sys
import os
import logging

# Add parent directory to path to import lib_ecupki_client
script_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(script_dir)
if parent_dir not in sys.path:
    sys.path.insert(0, parent_dir)

# Setup logging to see debug output
logging.basicConfig(
    level=logging.DEBUG,
    format='%(asctime)s - %(name)s - %(levelname)s - %(message)s'
)

try:
    from lib_ecupki_client import EcupkiClient
    
    print("=" * 70)
    print("ECUPKI Client Library Version Test")
    print("=" * 70)
    print()
    
    # Instantiate the client (this will trigger version logging in __init__)
    print("Initializing ECUPKI Client...")
    client = EcupkiClient()
    
    # Get the library handle
    lib = client.get_handle()
    
    # Get version information directly
    sdk_version = lib.escrypt_ecupki_client_getSdkVersion()
    lib_version = lib.escrypt_ecupki_client_getInterfaceVersion()
    
    print()
    print("=" * 70)
    print("Version Information:")
    print("=" * 70)
    print()
    
    # Extract version components
    sdk_major = (sdk_version >> 24) & 0xFF
    sdk_minor = (sdk_version >> 16) & 0xFF
    sdk_patch = (sdk_version >> 8) & 0xFF
    
    lib_major = (lib_version >> 24) & 0xFF
    lib_minor = (lib_version >> 16) & 0xFF
    lib_patch = (lib_version >> 8) & 0xFF
    
    print(f"Client Library SDK Version:")
    print(f"  - Version String: {sdk_major}.{sdk_minor}.{sdk_patch}")
    print(f"  - Raw Value: 0x{sdk_version:08X} ({sdk_version})")
    print(f"  - Major: {sdk_major}")
    print(f"  - Minor: {sdk_minor}")
    print(f"  - Patch: {sdk_patch}")
    print()
    
    print(f"Library Interface Version:")
    print(f"  - Version String: {lib_major}.{lib_minor}.{lib_patch}")
    print(f"  - Raw Value: 0x{lib_version:08X} ({lib_version})")
    print(f"  - Major: {lib_major}")
    print(f"  - Minor: {lib_minor}")
    print(f"  - Patch: {lib_patch}")
    print()
    
    print("=" * 70)
    print("PIN Status:")
    print("=" * 70)
    print(f"PIN Set: {client.is_pin_set()}")
    print()
    
    print("=" * 70)
    print("✓ ECUPKI Client Library loaded successfully!")
    print("=" * 70)
    
except ImportError as e:
    print(f"ERROR: Failed to import lib_ecupki_client: {e}")
    print("Make sure you're running this from the correct directory.")
    sys.exit(1)
except Exception as e:
    print(f"ERROR: {e}")
    print()
    print("Common issues:")
    print("  1. ECUPKI Client Library not installed")
    print("  2. Wrong version of ClientLibrary SDK")
    print("  3. Missing kms_lib package")
    print("  4. Library path not in LD_LIBRARY_PATH")
    sys.exit(1)
