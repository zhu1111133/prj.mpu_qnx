#!/usr/bin/env python3
"""
Example: Using escrypt_ecupki_client_authenticate for MFA

This example demonstrates how to use the escrypt_ecupki_client_authenticate
function for Multi-Factor Authentication with the ECUPKI client library.

Usage:
    python mfa_authenticate_example.py
    
Reference: ClientLibrarySDK_UserGuide.pdf
"""

import sys
import os
import ctypes
import getpass
import logging

# Add parent directory to path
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


def authenticate_user_oauth():
    """
    Authenticate a user using escrypt_ecupki_client_authenticate (OAuth MFA)
    
    This function implements OAuth-based Multi-Factor Authentication using soft tokens.
    It opens a web browser for the user to complete MFA with the identity provider.
    
    Returns:
        bool: True if authentication successful, False otherwise
    """
    try:
        from lib_ecupki_client import EcupkiClient
        
        # Initialize ECUPKI client
        logger.info("Initializing ECUPKI Client...")
        client = EcupkiClient()
        lib_handle = client.get_handle()
        
        # Check if OAuth authenticate function exists
        if not hasattr(lib_handle, 'escrypt_ecupki_client_authenticate'):
            logger.error("escrypt_ecupki_client_authenticate not available")
            logger.error("SecurityToken configuration may not be set to 'oauth'")
            return False
        
        # Call OAuth authenticate function (NO parameters - opens browser)
        logger.info("Starting OAuth MFA authentication...")
        logger.info("→ This will open your web browser for authentication")
        logger.info("→ Please complete MFA in the browser window")
        logger.info("→ Using soft token (OAuth) authentication")
        logger.info("")
        
        # Call the authenticate function with NO parameters (OAuth flow)
        # This opens the default web browser to the identity provider login page
        # and waits for the user to complete MFA
        status_code = lib_handle.escrypt_ecupki_client_authenticate()
        
        # Check result
        if client.is_successful_statuscode(status_code):
            logger.info("✓ OAuth MFA authentication successful")
            logger.info("✓ OAuth tokens obtained from identity provider")
            return True
        else:
            error_msg = client.get_error_message(status_code)
            logger.error(f"✗ OAuth MFA authentication failed: {error_msg}")
            logger.error(f"   Status code: {status_code}")
            return False
            
    except ImportError as e:
        logger.error(f"Failed to import ECUPKI client: {e}")
        logger.error("Make sure you're running in the KMS Docker environment")
        return False
    except Exception as e:
        logger.error(f"Authentication error: {e}")
        return False


def authenticate_interactive():
    """Interactive OAuth MFA authentication (browser-based)"""
    print("=" * 70)
    print("ECUPKI OAUTH MFA AUTHENTICATION EXAMPLE")
    print("=" * 70)
    print()
    print("This uses OAuth-based Multi-Factor Authentication (soft token)")
    print("")
    print("How it works:")
    print("  1. Opens your default web browser")
    print("  2. Navigates to identity provider login page")
    print("  3. You complete MFA in the browser")
    print("  4. OAuth tokens are returned to the client")
    print()
    print("Configuration requirement:")
    print("  • SecurityToken = oauth (in client library config)")
    print()
    print("⚠ WARNING: Do NOT run as administrator/root user!")
    print("  (to avoid launching browser with elevated permissions)")
    print()
    
    # Confirm user wants to proceed
    confirm = input("Proceed with browser-based OAuth MFA? (yes/no): ").strip().lower()
    if confirm not in ['yes', 'y']:
        print("\nAuthentication cancelled by user")
        return False
    
    print()
    print("Starting OAuth MFA authentication...")
    print("-" * 70)
    
    # Perform OAuth authentication (opens browser)
    success = authenticate_user_oauth()
    
    print("-" * 70)
    if success:
        print("\n✓ SUCCESS: OAuth MFA authentication completed")
        print("✓ OAuth tokens obtained and ready for KMS backend access")
    else:
        print("\n✗ FAILURE: OAuth MFA authentication failed")
    print("=" * 70)
    
    return success


def authenticate_non_interactive():
    """Non-interactive OAuth MFA authentication (still requires browser)"""
    logger.info("=" * 70)
    logger.info("ECUPKI OAUTH MFA AUTHENTICATION (Non-Interactive Mode)")
    logger.info("=" * 70)
    logger.info("")
    logger.info("Note: OAuth MFA ALWAYS requires browser interaction")
    logger.info("This mode just skips the confirmation prompt")
    logger.info("")
    
    success = authenticate_user_oauth()
    
    logger.info("=" * 70)
    if success:
        logger.info("✓ OAuth MFA authentication successful")
    else:
        logger.error("✗ OAuth MFA authentication failed")
    logger.info("=" * 70)
    
    return success


def main():
    """Main function"""
    import argparse
    
    parser = argparse.ArgumentParser(
        description='ECUPKI OAuth MFA Authentication Example (Soft Token)',
        epilog='Reference: ClientLibrarySDK_UserGuide.pdf - escrypt_ecupki_client_authenticate',
        formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument(
        '-i', '--interactive',
        action='store_true',
        help='Interactive mode with confirmation prompts'
    )
    parser.add_argument(
        '-v', '--verbose',
        action='store_true',
        help='Enable verbose logging'
    )
    
    args = parser.parse_args()
    
    if args.verbose:
        logging.getLogger().setLevel(logging.DEBUG)
    
    # Display OAuth MFA information
    if not args.interactive:
        print("\n" + "=" * 70)
        print("OAUTH MFA AUTHENTICATION")
        print("=" * 70)
        print("This example uses OAuth soft token authentication")
        print("A web browser will open for you to complete MFA")
        print("=" * 70 + "\n")
    
    # Determine authentication mode
    if args.interactive:
        # Interactive mode with prompts
        success = authenticate_interactive()
    else:
        # Non-interactive mode (still opens browser, just no confirmation)
        success = authenticate_non_interactive()
    
    # Exit with appropriate code
    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
