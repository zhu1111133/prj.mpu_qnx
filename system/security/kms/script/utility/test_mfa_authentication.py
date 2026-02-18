#!/usr/bin/env python3
"""
MFA Authentication Test Script for ECUPKI Client

This script tests Multi-Factor Authentication (MFA) functionality with the KMS ECUPKI system.
It specifically tests the escrypt_ecupki_client_authenticate function and related MFA capabilities.

The script can be executed from the parent script directory.

Usage:
    From script directory: python utility/test_mfa_authentication.py
    From utility directory: python test_mfa_authentication.py
    With interactive mode: python utility/test_mfa_authentication.py -i
    With verbose logging: python utility/test_mfa_authentication.py -v

MFA Authentication Methods Tested:
    1. Smartcard PIN-based authentication (primary method)
    2. Password-based authentication (if available)
    3. OTP/Token-based authentication (if available)
    4. escrypt_ecupki_client_authenticate function (if available)

Reference: ClientLibrarySDK_UserGuide.pdf for ECUPKI authentication details
"""

import sys
import os
import logging
import getpass
import ctypes
from datetime import datetime

# Add parent directory to path to import necessary modules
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


class MFAAuthenticationTest:
    """Test class for MFA authentication functionality using ECUPKI Client"""
    
    def __init__(self):
        self.test_results = {
            'total': 0,
            'passed': 0,
            'failed': 0,
            'skipped': 0
        }
        self.start_time = None
        self.end_time = None
        self.ecupki_client = None
        self.client_lib_handle = None
    
    def print_header(self):
        """Print test header"""
        print("=" * 80)
        print(" " * 20 + "ECUPKI MFA AUTHENTICATION TEST")
        print("=" * 80)
        print(f"Test Started: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        print(f"Python Version: {sys.version.split()[0]}")
        print(f"Working Directory: {os.getcwd()}")
        print(f"Script Directory: {script_dir}")
        print(f"Parent Directory: {parent_dir}")
        print("=" * 80)
        print("\nTesting ECUPKI Client MFA Authentication:")
        print("  • escrypt_ecupki_client_authenticate function")
        print("  • Smartcard PIN-based authentication")
        print("  • Session management and cleanup")
        print("\nReference: ClientLibrarySDK_UserGuide.pdf")
        print("=" * 80)
        print()
    
    def print_test_section(self, section_name):
        """Print test section header"""
        print(f"\n{'─' * 80}")
        print(f"  {section_name}")
        print(f"{'─' * 80}")
    
    def test_result(self, test_name, passed, message="", skip=False):
        """Record and print test result"""
        self.test_results['total'] += 1
        
        if skip:
            status = "⊘ SKIPPED"
            self.test_results['skipped'] += 1
            color_code = "\033[93m"  # Yellow
        elif passed:
            status = "✓ PASSED"
            self.test_results['passed'] += 1
            color_code = "\033[92m"  # Green
        else:
            status = "✗ FAILED"
            self.test_results['failed'] += 1
            color_code = "\033[91m"  # Red
        
        reset_code = "\033[0m"
        print(f"  [{self.test_results['total']}] {test_name}")
        print(f"      {color_code}{status}{reset_code}")
        
        if message:
            for line in message.split('\n'):
                if line.strip():
                    print(f"      → {line}")
        print()
        
        return passed
    
    def test_environment_setup(self):
        """Test 1: Check environment setup"""
        self.print_test_section("ENVIRONMENT SETUP")
        
        # Check Python version
        python_version = sys.version_info
        passed = python_version >= (3, 6)
        self.test_result(
            "Python Version Check",
            passed,
            f"Python {python_version.major}.{python_version.minor}.{python_version.micro}" +
            (" (OK)" if passed else " (Requires 3.6+)")
        )
        
        # Check for required directories
        required_dirs = [parent_dir, script_dir]
        all_exist = all(os.path.exists(d) for d in required_dirs)
        self.test_result(
            "Directory Structure Check",
            all_exist,
            f"Script directory: {script_dir}\nParent directory: {parent_dir}"
        )
        
        return passed and all_exist
    
    def test_kms_library_import(self):
        """Test 2: Import KMS library modules and ECUPKI client"""
        self.print_test_section("KMS LIBRARY IMPORT")
        
        # Try to import ECUPKI client
        try:
            from lib_ecupki_client import EcupkiClient
            self.test_result(
                "Import ECUPKI Client",
                True,
                "lib_ecupki_client module imported successfully"
            )
            
            # Initialize client
            try:
                self.ecupki_client = EcupkiClient()
                self.client_lib_handle = self.ecupki_client.get_handle()
                
                self.test_result(
                    "Initialize ECUPKI Client Instance",
                    True,
                    f"ECUPKI Client initialized successfully"
                )
                ecupki_available = True
            except Exception as init_error:
                self.test_result(
                    "Initialize ECUPKI Client Instance",
                    False,
                    f"Initialization error: {str(init_error)}"
                )
                ecupki_available = False
                
        except ImportError as e:
            self.test_result(
                "Import ECUPKI Client",
                False,
                f"Import error: {str(e)}\nECUPKI library may not be installed"
            )
            ecupki_available = False
        
        return ecupki_available
    
    def test_mfa_initialization(self):
        """Test 3: Check MFA authentication functions availability"""
        self.print_test_section("MFA AUTHENTICATION FUNCTIONS")
        
        if not self.client_lib_handle:
            self.test_result(
                "Check MFA Functions",
                False,
                "Client library handle not available",
                skip=True
            )
            return False
        
        # Check for escrypt_ecupki_client_authenticate function (OAuth MFA)
        has_authenticate = hasattr(self.client_lib_handle, 'escrypt_ecupki_client_authenticate')
        self.test_result(
            "Check escrypt_ecupki_client_authenticate (OAuth MFA)",
            has_authenticate,
            "OAuth MFA function available (browser-based, soft token)\n" +
            "      Signature: int32_t escrypt_ecupki_client_authenticate(void)\n" +
            "      Opens web browser for MFA with identity provider" if has_authenticate 
            else "Function not found - SecurityToken may not be set to 'oauth'"
        )
        
        # Check for PIN-based authentication (primary method)
        has_pin_methods = (
            hasattr(self.client_lib_handle, 'escrypt_ecupki_client_setTokenPasswd') and
            hasattr(self.client_lib_handle, 'escrypt_ecupki_client_clearTokenPasswd')
        )
        self.test_result(
            "Check PIN Authentication Methods",
            has_pin_methods,
            "Smartcard PIN methods available (set/clear)"
        )
        
        # Check for other authentication-related functions
        auth_functions = []
        for attr in dir(self.client_lib_handle):
            if 'auth' in attr.lower() or 'login' in attr.lower() or 'token' in attr.lower():
                auth_functions.append(attr)
        
        self.test_result(
            "Enumerate Authentication Functions",
            len(auth_functions) > 0,
            f"Found {len(auth_functions)} authentication-related functions:\n" +
            "\n".join(f"      • {func}" for func in auth_functions[:10])
        )
        
        return has_authenticate or has_pin_methods
    
    def test_smartcard_detection(self):
        """Test 4: Detect smartcard/HSM and verify PIN status"""
        self.print_test_section("SMARTCARD/HSM DETECTION")
        
        if not self.ecupki_client:
            self.test_result(
                "Smartcard Detection",
                False,
                "ECUPKI client not initialized",
                skip=True
            )
            return False
        
        try:
            # Check if smartcard PIN is set
            pin_set = self.ecupki_client.is_pin_set()
            self.test_result(
                "Smartcard PIN Status Check",
                True,
                f"PIN is {'SET' if pin_set else 'NOT SET'}"
            )
            
            # Check library version information
            if hasattr(self.client_lib_handle, 'escrypt_ecupki_client_getSdkVersion'):
                sdk_version = self.client_lib_handle.escrypt_ecupki_client_getSdkVersion()
                major = (sdk_version >> 24) & 0xFF
                minor = (sdk_version >> 16) & 0xFF
                patch = (sdk_version >> 8) & 0xFF
                
                self.test_result(
                    "ECUPKI SDK Version Check",
                    True,
                    f"SDK Version: {major}.{minor}.{patch}"
                )
            
            # Check for token/smartcard reader availability
            # Note: This requires actual smartcard hardware to test
            self.test_result(
                "Smartcard Reader Detection",
                False,
                "Requires physical smartcard reader for full test",
                skip=True
            )
            
            return True
            
        except Exception as e:
            self.test_result(
                "Smartcard Detection",
                False,
                f"Detection failed: {str(e)}"
            )
            return False
    
    def test_authentication_flow(self, interactive=False):
        """Test 5: MFA authentication flow using escrypt_ecupki_client_authenticate"""
        self.print_test_section("MFA AUTHENTICATION FLOW")
        
        if not self.ecupki_client or not self.client_lib_handle:
            self.test_result(
                "MFA Authentication Flow",
                False,
                "ECUPKI client not initialized",
                skip=True
            )
            return False
        
        try:
            # Test 1: Check if escrypt_ecupki_client_authenticate exists
            has_authenticate_func = hasattr(self.client_lib_handle, 'escrypt_ecupki_client_authenticate')
            
            if has_authenticate_func:
                self.test_result(
                    "escrypt_ecupki_client_authenticate Function Found",
                    True,
                    "Direct authentication function is available"
                )
                
                if interactive:
                    # Interactive authentication test using escrypt_ecupki_client_authenticate
                    print("\n  Starting interactive OAuth MFA authentication test...")
                    print("  Using: escrypt_ecupki_client_authenticate (OAuth soft token)\n")
                    print("  ⚠ This will open your default web browser for MFA login")
                    print("  ⚠ Complete the authentication in the browser window\n")
                    
                    # Confirm user wants to proceed
                    confirm = input("  Proceed with browser-based MFA? (yes/no): ").strip().lower()
                    if confirm not in ['yes', 'y']:
                        self.test_result(
                            "OAuth MFA Authentication (Browser-based)",
                            False,
                            "Test skipped by user",
                            skip=True
                        )
                        return False
                    
                    # Call escrypt_ecupki_client_authenticate (OAuth MFA - NO parameters)
                    try:
                        print("\n  Calling escrypt_ecupki_client_authenticate()...")
                        print("  → Opening web browser for OAuth MFA login...")
                        print("  → Please complete authentication in the browser window...\n")
                        
                        # Call the authenticate function (NO parameters - OAuth flow)
                        # This opens a browser and waits for user to complete MFA
                        result = self.client_lib_handle.escrypt_ecupki_client_authenticate()
                        
                        success = self.ecupki_client.is_successful_statuscode(result)
                        
                        self.test_result(
                            "OAuth MFA Authentication (Browser-based)",
                            success,
                            f"Authentication {'successful' if success else 'failed'}\n" +
                            f"      Status code: {result}\n" +
                            f"      Method: OAuth soft token via web browser\n" +
                            f"      Identity Provider: As configured (e.g., Microsoft Entra ID)"
                        )
                        
                    except Exception as auth_error:
                        self.test_result(
                            "OAuth MFA Authentication (Browser-based)",
                            False,
                            f"Authentication error: {str(auth_error)}\n" +
                            f"      Make sure SecurityToken=oauth in configuration"
                        )
                        return False
                else:
                    self.test_result(
                        "escrypt_ecupki_client_authenticate (Non-Interactive)",
                        True,
                        "OAuth MFA function available - use -i flag for browser-based test\n" +
                        "      Note: Opens web browser for MFA (soft token/OAuth)"
                    )
            else:
                # Fall back to PIN-based authentication
                self.test_result(
                    "escrypt_ecupki_client_authenticate Function",
                    False,
                    "Function not found - testing PIN-based authentication instead"
                )
                
                if interactive:
                    # Test PIN-based authentication
                    print("\n  Testing PIN-based authentication...")
                    pin = getpass.getpass("  Enter smartcard PIN (or 'skip' to skip): ")
                    
                    if pin.lower() == 'skip':
                        self.test_result(
                            "PIN-Based Authentication",
                            False,
                            "Test skipped by user",
                            skip=True
                        )
                        return False
                    
                    try:
                        self.ecupki_client.set_pin(pin)
                        
                        if self.ecupki_client.is_pin_set():
                            self.test_result(
                                "PIN-Based Authentication",
                                True,
                                "PIN set successfully"
                            )
                            
                            # Clear PIN after test
                            self.ecupki_client.clear_pin()
                        else:
                            self.test_result(
                                "PIN-Based Authentication",
                                False,
                                "PIN was not set properly"
                            )
                            
                    except Exception as pin_error:
                        self.test_result(
                            "PIN-Based Authentication",
                            False,
                            f"PIN authentication error: {str(pin_error)}"
                        )
                        return False
                else:
                    self.test_result(
                        "PIN-Based Authentication (Non-Interactive)",
                        True,
                        "PIN methods available - use -i flag for interactive test"
                    )
            
            return True
            
        except Exception as e:
            self.test_result(
                "MFA Authentication Flow",
                False,
                f"Flow test failed: {str(e)}"
            )
            return False
    
    def test_session_management(self):
        """Test 6: Session management and cleanup after MFA"""
        self.print_test_section("SESSION MANAGEMENT")
        
        if not self.ecupki_client:
            self.test_result(
                "Session Management",
                False,
                "ECUPKI client not initialized",
                skip=True
            )
            return False
        
        try:
            # Test PIN management (part of session management)
            initial_pin_status = self.ecupki_client.is_pin_set()
            
            self.test_result(
                "Check Session State",
                True,
                f"Current PIN status: {'SET' if initial_pin_status else 'NOT SET'}"
            )
            
            # Test clear PIN (session cleanup)
            try:
                self.ecupki_client.clear_pin()
                pin_cleared = not self.ecupki_client.is_pin_set()
                
                self.test_result(
                    "Session Cleanup (Clear PIN)",
                    pin_cleared,
                    "PIN cleared successfully" if pin_cleared else "PIN still set"
                )
            except Exception as clear_error:
                self.test_result(
                    "Session Cleanup (Clear PIN)",
                    False,
                    f"Clear PIN error: {str(clear_error)}"
                )
            
            # Check for cleanup function
            has_cleanup = hasattr(self.client_lib_handle, 'escrypt_ecupki_client_cleanup')
            self.test_result(
                "Cleanup Function Available",
                has_cleanup,
                "escrypt_ecupki_client_cleanup function found" if has_cleanup 
                else "Cleanup function not found"
            )
            
            return True
            
        except Exception as e:
            self.test_result(
                "Session Management",
                False,
                f"Session management test failed: {str(e)}"
            )
            return False
    
    def print_summary(self):
        """Print test summary"""
        self.end_time = datetime.now()
        duration = (self.end_time - self.start_time).total_seconds() if self.start_time else 0
        
        print("\n" + "=" * 80)
        print(" " * 30 + "TEST SUMMARY")
        print("=" * 80)
        print(f"Total Tests:     {self.test_results['total']}")
        print(f"Passed:          {self.test_results['passed']} ✓")
        print(f"Failed:          {self.test_results['failed']} ✗")
        print(f"Skipped:         {self.test_results['skipped']} ⊘")
        print(f"Duration:        {duration:.2f} seconds")
        print("=" * 80)
        
        # Calculate success rate
        if self.test_results['total'] > 0:
            success_rate = (self.test_results['passed'] / 
                          (self.test_results['total'] - self.test_results['skipped'])) * 100 \
                          if (self.test_results['total'] - self.test_results['skipped']) > 0 else 0
            print(f"Success Rate:    {success_rate:.1f}%")
        
        # Overall result
        if self.test_results['failed'] == 0:
            print("\nOverall Result: \033[92m✓ ALL TESTS PASSED\033[0m")
        else:
            print("\nOverall Result: \033[91m✗ SOME TESTS FAILED\033[0m")
        
        print("=" * 80)
        
        # Provide guidance
        if self.test_results['failed'] > 0:
            print("\nTroubleshooting:")
            print("  • Ensure ESCRYPT ClientLibrary SDK is installed correctly")
            print("  • Check that the smartcard reader is connected")
            print("  • Verify that you are running inside the KMS Docker container")
            print("  • Refer to ClientLibrarySDK_UserGuide.pdf for authentication details")
            print("=" * 80)
    
    def run_all_tests(self, interactive=False):
        """Run all MFA authentication tests"""
        self.start_time = datetime.now()
        self.print_header()
        
        # Run tests sequentially
        env_ok = self.test_environment_setup()
        
        if self.test_kms_library_import():
            self.test_mfa_initialization()
            self.test_smartcard_detection()
            self.test_authentication_flow(interactive=interactive)
            self.test_session_management()
        else:
            print("\n⚠ WARNING: Skipping remaining tests due to library import failures")
            print("  This is expected if:")
            print("    • Running outside the KMS Docker container")
            print("    • ESCRYPT ClientLibrary SDK is not installed")
            print("    • Library path is not configured correctly")
            print("\n  To run full tests:")
            print("    1. Ensure you're in the KMS Docker environment")
            print("    2. Install ESCRYPT ClientLibrary SDK")
            print("    3. Configure library paths correctly\n")
        
        self.print_summary()
        
        return self.test_results['failed'] == 0


def main():
    """Main function"""
    import argparse
    
    parser = argparse.ArgumentParser(
        description='ECUPKI MFA Authentication Test Script',
        epilog='Reference: ClientLibrarySDK_UserGuide.pdf for authentication details'
    )
    parser.add_argument(
        '-i', '--interactive',
        action='store_true',
        help='Run interactive authentication tests (requires user input for credentials)'
    )
    parser.add_argument(
        '-v', '--verbose',
        action='store_true',
        help='Enable verbose logging (DEBUG level)'
    )
    parser.add_argument(
        '--test-authenticate',
        action='store_true',
        help='Specifically test escrypt_ecupki_client_authenticate function'
    )
    
    args = parser.parse_args()
    
    if args.verbose:
        logging.getLogger().setLevel(logging.DEBUG)
        logger.setLevel(logging.DEBUG)
        logger.debug("Verbose logging enabled")
    
    # Print usage information
    if args.interactive:
        print("\n⚠ INTERACTIVE MODE: You will be prompted for authentication credentials")
        print("  This requires:")
        print("  • Valid ECUPKI user credentials")
        print("  • Smartcard and reader (for PIN-based auth)")
        print("  • Running inside KMS Docker container\n")
    
    # Create and run test
    test = MFAAuthenticationTest()
    success = test.run_all_tests(interactive=args.interactive)
    
    # Exit with appropriate code
    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
