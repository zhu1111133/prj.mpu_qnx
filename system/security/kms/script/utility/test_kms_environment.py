#!/usr/bin/env python3
"""
Test script to check ECUPKI Client Library availability and version.

This script attempts to load the ECUPKI client library and print version info.
It handles cases where kms_lib is not available (e.g., outside Docker).
"""

import sys
import os
import logging
from ctypes.util import find_library

# Add parent directory to path to import lib_ecupki_client
script_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(script_dir)
if parent_dir not in sys.path:
    sys.path.insert(0, parent_dir)

# Setup logging
logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s - %(levelname)s - %(message)s'
)

logger = logging.getLogger(__name__)

print("=" * 70)
print("ECUPKI Client Library Environment Check")
print("=" * 70)
print()

# Check Python environment
print(f"Python Version: {sys.version}")
print(f"Python Path: {sys.executable}")
print(f"Working Directory: {os.getcwd()}")
print()

# Check for kms_lib module
print("=" * 70)
print("Checking kms_lib availability...")
print("=" * 70)
try:
    import kms_lib
    print("✓ kms_lib module is available")
    print(f"  Location: {kms_lib.__file__}")
    
    # Try to import from kms_lib
    from kms_lib.kms.kms_exceptions import KmsError, KmsLoginError
    print("✓ kms_lib.kms.kms_exceptions imported successfully")
    
    kms_lib_available = True
except ImportError as e:
    print(f"✗ kms_lib not available: {e}")
    print()
    print("NOTE: kms_lib is only available in Docker build environment.")
    print("To run this test with full functionality:")
    print("  ./build_docker.sh python3 system/security/kms/script/test_ecupki_version.py")
    kms_lib_available = False

print()

# Check for ECUPKI client library
print("=" * 70)
print("Checking ECUPKI Client Library...")
print("=" * 70)

lib_name = "ecupkiclient"
lib_path = find_library(lib_name)

if lib_path:
    print(f"✓ {lib_name} library found")
    print(f"  Path: {lib_path}")
    
    if kms_lib_available:
        print()
        print("Attempting to load full ECUPKI client...")
        try:
            from lib_ecupki_client import EcupkiClient
            
            client = EcupkiClient()
            lib = client.get_handle()
            
            # Get version information
            sdk_version = lib.escrypt_ecupki_client_getSdkVersion()
            lib_version = lib.escrypt_ecupki_client_getInterfaceVersion()
            
            sdk_major = (sdk_version >> 24) & 0xFF
            sdk_minor = (sdk_version >> 16) & 0xFF
            sdk_patch = (sdk_version >> 8) & 0xFF
            
            lib_major = (lib_version >> 24) & 0xFF
            lib_minor = (lib_version >> 16) & 0xFF
            lib_patch = (lib_version >> 8) & 0xFF
            
            print()
            print("=" * 70)
            print("ECUPKI Client Version Information")
            print("=" * 70)
            print()
            print(f"SDK Version: {sdk_major}.{sdk_minor}.{sdk_patch}")
            print(f"Interface Version: {lib_major}.{lib_minor}.{lib_patch}")
            print()
            print(f"PIN Set: {client.is_pin_set()}")
            print()
            print("=" * 70)
            print("✓ ECUPKI Client loaded and tested successfully!")
            print("=" * 70)
            
        except Exception as e:
            print(f"✗ Failed to load ECUPKI client: {e}")
            import traceback
            traceback.print_exc()
else:
    print(f"✗ {lib_name} library not found")
    print()
    print("The ECUPKI client library is not installed or not in the library path.")
    print("This is expected if running outside the Docker environment.")

print()
print("=" * 70)
print("Environment Variables:")
print("=" * 70)

env_vars = [
    'LD_LIBRARY_PATH',
    'PYTHONPATH',
    'PART_BUILD_WITH_KMS_KEYS',
    'RB_CUSTOMER_NAME',
    'KMS_KEY_CFG_PATH',
]

for var in env_vars:
    value = os.getenv(var, '<not set>')
    print(f"{var}: {value}")

print()
print("=" * 70)
print("Summary:")
print("=" * 70)
if kms_lib_available and lib_path:
    print("✓ Environment is ready for KMS operations")
elif not kms_lib_available:
    print("⚠ Run inside Docker for full KMS functionality")
    print("  Command: ./build_docker.sh <your_command>")
else:
    print("⚠ ECUPKI library not found - check installation")

print("=" * 70)
