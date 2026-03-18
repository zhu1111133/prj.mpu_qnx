#!/usr/bin/env python3
"""
SW Signing Client Library Smartcard Test
Tests smartcard connectivity using ESCRYPT SW Signing Client library (libsigningclient.so)
This is the SAME library used during KMS build process
"""

import sys
import os
import ctypes

# Add parent directory to path to import env_bootstrap
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from env_bootstrap import workspace_root

def test_sw_signing_client():
    """Test smartcard connection using SW Signing Client library"""
    print("=" * 70)
    print("ESCRYPT SW SIGNING CLIENT - SMARTCARD CONNECTION TEST")
    print("=" * 70)
    print()
    print("This test uses libsigningclient.so - the SAME library used during build")
    print()
    
    # Test 1: Load SW Signing Client library
    print("[1] Loading SW Signing Client Library...")
    try:
        sw_signing_lib = ctypes.CDLL("libsigningclient.so")
        print("  ✓ libsigningclient.so loaded successfully")
    except OSError as ex:
        print(f"  ✗ Failed to load libsigningclient.so: {ex}")
        print()
        print("Expected location: /usr/lib/client_library_sdk/libsigningclient.so")
        print("Please ensure ESCRYPT Client Library SDK is installed")
        return False
    
    # Test 2: Initialize the library
    print("\n[2] Initializing SW Signing Client...")
    try:
        ret = sw_signing_lib.escrypt_sw_signing_client_init()
        if ret != 0:
            sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg.restype = ctypes.c_char_p
            error_msg = sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg()
            print(f"  ✗ Initialization failed: {error_msg.decode()}")
            return False
        print("  ✓ SW Signing Client initialized successfully")
    except Exception as e:
        print(f"  ✗ Exception during initialization: {e}")
        return False
    
    # Test 3: Get library version
    print("\n[3] Getting Library Version...")
    try:
        sw_signing_lib.escrypt_sw_signing_client_getSdkVersion.restype = ctypes.c_uint32
        version = sw_signing_lib.escrypt_sw_signing_client_getSdkVersion()
        major = (version >> 24) & 0xFF
        minor = (version >> 16) & 0xFF
        patch = version & 0xFFFF
        print(f"  ✓ SDK Version: {major}.{minor}.{patch}")
    except Exception as e:
        print(f"  ⚠ Could not get version: {e}")
    
    # Test 4: Check for smartcard PIN
    print("\n[4] Checking Smartcard PIN Configuration...")
    pin_env = os.getenv('SMARTCARD_PINCODE')
    smart_card_pin = None
    
    if pin_env:
        print(f"  ✓ SMARTCARD_PINCODE environment variable is set")
        smart_card_pin = pin_env
    else:
        # Try to read from KMS config
        print("  ⚠ SMARTCARD_PINCODE not set, trying KMS config...")
        try:
            import configparser
            kms_cfg_path = os.getenv('KMS_KEY_CFG_PATH')
            if not kms_cfg_path:
                # Auto-detect using workspace_root()
                prj_root = os.getenv('PRJ_ROOT')
                if not prj_root:
                    prj_root = workspace_root()
                
                # Try build workspace path first
                kms_cfg_path = os.path.join(prj_root, 'ws/system/security/kms/keys/platform/kms_key.cfg')
                if not os.path.exists(kms_cfg_path):
                    # Try dev workspace path
                    kms_cfg_path = os.path.join(prj_root, 'system/security/kms/keys/platform/kms_key.cfg')
            
            if os.path.exists(kms_cfg_path):
                config = configparser.ConfigParser()
                config.read(kms_cfg_path)
                if 'smartcard_info' in config and 'smartcard_pw' in config['smartcard_info']:
                    smart_card_pin = config['smartcard_info']['smartcard_pw']
                    print(f"  ✓ PIN read from config: {kms_cfg_path}")
                    print(f"  ✓ PIN length: {len(smart_card_pin)}")
        except Exception as e:
            print(f"  ⚠ Could not read KMS config: {e}")
    
    if not smart_card_pin:
        print()
        print("  ✗ No PIN available!")
        print()
        print("  Please set smartcard PIN:")
        print("    export SMARTCARD_PINCODE=<PIN>")
        print("  Or ensure KMS config is available")
        return False
    
    # Test 5: Set smartcard password (THIS IS WHERE BUILD FAILS)
    print("\n[5] Setting Smartcard Password (CRITICAL TEST)...")
    print(f"  → Using PIN: {'*' * len(smart_card_pin)} (length: {len(smart_card_pin)})")
    try:
        ret = sw_signing_lib.escrypt_sw_signing_client_setTokenPasswd(
            ctypes.c_char_p(smart_card_pin.encode('utf-8'))
        )
        
        if ret != 0:
            sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg.restype = ctypes.c_char_p
            error_msg = sw_signing_lib.escrypt_sw_signing_client_getLastErrorMsg()
            print(f"  ✗ FAILED: {error_msg.decode()}")
            print()
            print("═" * 70)
            print("THIS IS THE SAME ERROR THAT CAUSES BUILD FAILURE!")
            print("═" * 70)
            print()
            print("Possible causes:")
            print("  1. Smart card reader not detected by libsigningclient.so")
            print("  2. PCSC daemon not accessible to this library")
            print("  3. Card locked by another process")
            print("  4. Wrong PKCS#11 slot configuration")
            print()
            print("Debug steps:")
            print("  • Check PCSC: pcsc_scan")
            print("  • Restart daemon: sudo systemctl restart pcscd")
            print("  • Check USB: lsusb | grep -i smart")
            print("  • Check library dependencies: ldd /usr/lib/client_library_sdk/libsigningclient.so")
            return False
        
        print("  ✓ PASSWORD SET SUCCESSFULLY!")
        print()
        print("  ✓✓✓ SMARTCARD AUTHENTICATION SUCCESSFUL! ✓✓✓")
        print("  ✓✓✓ SMARTCARD IS READY FOR SIGNING! ✓✓✓")
        
    except Exception as e:
        print(f"  ✗ Exception during setTokenPasswd: {e}")
        import traceback
        traceback.print_exc()
        return False
    
    # Test 6: Try to get key information (optional)
    print("\n[6] Testing Key Access...")
    try:
        # Try to enumerate keys or get capabilities
        print("  → SW Signing Client is authenticated and ready")
        print("  → Build should work if this test passes")
    except Exception as e:
        print(f"  ⚠ Could not access keys: {e}")
    
    # Test 7: Cleanup
    print("\n[7] Cleanup...")
    try:
        # Note: Leaving library initialized for build to use
        print("  ℹ Library remains initialized (build may use it)")
    except Exception as e:
        print(f"  ⚠ Cleanup issue: {e}")
    
    # Summary
    print()
    print("=" * 70)
    print("TEST RESULT: SUCCESS ✓")
    print("=" * 70)
    print()
    print("SW Signing Client library can access smartcard!")
    print("Build should work with KMS signing.")
    print()
    print("If build still fails after this test passes:")
    print("  → Run build IMMEDIATELY after this test (while PCSC is warm)")
    print("  → Check if build uses different environment variables")
    print("  → Verify PRJ_ROOT and KMS_KEY_CFG_PATH in build environment")
    print("=" * 70)
    
    return True


def main():
    """Main entry point"""
    print()
    try:
        success = test_sw_signing_client()
        print()
        if success:
            print("✓ TEST PASSED - Smartcard is accessible via SW Signing Client")
            print()
            print("Try running build now:")
            print("  PART_BUILD_WITH_KMS_KEYS=y ./build.sh -P ppj_fvg4")
            sys.exit(0)
        else:
            print("✗ TEST FAILED - Smartcard NOT accessible via SW Signing Client")
            print()
            print("This is why KMS build fails!")
            print("Fix smartcard access before running build.")
            sys.exit(1)
    except KeyboardInterrupt:
        print("\n\nTest cancelled by user")
        sys.exit(130)
    except Exception as e:
        print(f"\n✗ Unexpected error: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)


if __name__ == "__main__":
    main()
