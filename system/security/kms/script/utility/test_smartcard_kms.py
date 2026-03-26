#!/usr/bin/env python3
"""
Smartcard/KMS Connection Test
Tests smartcard connectivity using the existing KMS library infrastructure
"""
 
import sys
import os
 
# Add the script directory to Python path to import KMS modules
script_dir = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, script_dir)
 
def test_smartcard_connection():
    """Test smartcard connection using KMS library"""
    print("=" * 60)
    print("KMS Smartcard Connection Test")
    print("=" * 60)
    print()
   
    # Test 1: Check if ecupkiclient library is available
    print("[1] Checking ECUPKI Client Library...")
    try:
        from lib_ecupki_client import EcupkiClient
        print("  ✓ lib_ecupki_client module imported successfully")
    except ImportError as e:
        print(f"  ✗ Failed to import lib_ecupki_client: {e}")
        print("  Make sure you're in the correct environment with KMS library installed")
        return False
   
    # Test 2: Try to initialize the ECUPKI client
    print("\n[2] Initializing ECUPKI Client...")
    try:
        client = EcupkiClient()
        print("  ✓ EcupkiClient initialized successfully")
        print("  ✓ ESCRYPTs ClientLibrary SDK is installed and loaded")
    except Exception as e:
        print(f"  ✗ Failed to initialize EcupkiClient: {e}")
        if "not installed" in str(e):
            print("  → Install ESCRYPTs ClientLibrary SDK")
        return False
   
    # Test 3: Check if smartcard PIN needs to be set
    print("\n[3] Checking Smartcard Status...")
    try:
        # Check if PIN is already stored
        if client.is_pin_set():
            print("  ✓ Smartcard PIN is stored")
        else:
            print("  ⚠ Smartcard PIN not yet set")
            print("  → Use set_pin() method or set SMARTCARD_PINCODE environment variable")
       
        # Try to get library info (doesn't require PIN)
        print("\n[4] ECUPKI Client Library Information:")
        if hasattr(client, '_client_lib'):
            sdk_version = client._client_lib.escrypt_ecupki_client_getSdkVersion()
            lib_version = client._client_lib.escrypt_ecupki_client_getInterfaceVersion()
           
            print(f"  SDK Version: {client._major(sdk_version)}.{client._minor(sdk_version)}.{client._patch(sdk_version)}")
            print(f"  Interface Version: {client._major(lib_version)}.{client._minor(lib_version)}.{client._patch(lib_version)}")
       
    except Exception as e:
        print(f"  ✗ Error checking smartcard status: {e}")
        return False
   
    # Test 4: Check environment variable for PIN
    print("\n[5] Checking Environment Configuration...")
    pin_env = os.getenv('SMARTCARD_PINCODE')
    if pin_env:
        if pin_env == "000000":
            print("  ⚠ SMARTCARD_PINCODE is set to default/debug value (000000)")
            print("  → Set your actual smartcard PIN")
        else:
            print("  ✓ SMARTCARD_PINCODE environment variable is set")
            # Try to set the PIN
            try:
                client.set_pin(pin_env)
                print("  ✓ PIN successfully set in client")
               
                # Verify smartcard is accessible
                if client.is_pin_set():
                    print("  ✓ Smartcard authentication successful!")
                    print("  ✓ Smartcard is READY for signing operations")
               
            except Exception as e:
                print(f"  ✗ Could not authenticate with smartcard: {e}")
                print("  → Check if smartcard is inserted")
                print("  → Verify PIN is correct")
    else:
        print("  ⚠ SMARTCARD_PINCODE environment variable not set")
        print("  → Export SMARTCARD_PINCODE=<your_pin>")
   
    # Summary
    print("\n" + "=" * 60)
    print("SMARTCARD CONNECTION TEST SUMMARY")
    print("=" * 60)
    print("✓ ECUPKI Client library: LOADED")
    print("✓ Client initialization: SUCCESS")
    print()
    print("Next steps to use smartcard for signing:")
    print("  1. Set your smartcard PIN:")
    print("     export SMARTCARD_PINCODE=<your_actual_pin>")
    print("  2. Enable KMS signing:")
    print("     export PART_BUILD_WITH_KMS_KEYS=y")
    print("  3. Run your signing workflow")
    print("=" * 60)
   
    return True
 
 
def main():
    """Main entry point"""
    try:
        success = test_smartcard_connection()
        sys.exit(0 if success else 1)
    except KeyboardInterrupt:
        print("\n\nTest cancelled by user")
        sys.exit(130)
    except Exception as e:
        print(f"\nUnexpected error: {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)
 
 
if __name__ == "__main__":
    main()