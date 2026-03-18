# env_bootstrap.py
import os
import json
import sys
import logging

logger = logging.getLogger(__name__)

def workspace_root():
    """
    Determine project root directory.
    Handles both build workspace (/home/user/mnt/ws) and dev workspace paths.
    """
    cwd = os.getcwd()
    
    # Check if running from build workspace (contains 'ws')
    if "ws" in cwd:
        return cwd.split("ws")[0]
    
    # Otherwise, find project root by looking for system/security/kms structure
    # Navigate up from current directory until we find the root
    current = cwd
    for _ in range(10):  # Max 10 levels up
        if os.path.exists(os.path.join(current, "system", "security", "kms")):
            return current
        parent = os.path.dirname(current)
        if parent == current:  # Reached filesystem root
            break
        current = parent
    
    # Fallback: assume we're in the kms/script directory
    # Go up: script -> kms -> security -> system -> project_root
    script_dir = os.path.dirname(os.path.abspath(__file__))
    return os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(script_dir))))

PRJ_ROOT = workspace_root()

# Load customer configuration from external JSON file
# This allows adding new customers without modifying code
def get_config_file_path():
    """Get path to customer config file, handling both workspace structures."""
    attempted = []
    ws_path = os.path.join(PRJ_ROOT, "ws", "system", "security", "kms", "configs", "kms_config_mapping.json")
    attempted.append(ws_path)
    if os.path.exists(ws_path):
        print(f"[TRACE] Found config mapping: {ws_path}", file=sys.stderr, flush=True)
        sys.stdout.write(ws_path + "\n")
        sys.stdout.flush()
        return ws_path

    dev_path = os.path.join(PRJ_ROOT, "system", "security", "kms", "configs", "kms_config_mapping.json")
    attempted.append(dev_path)
    if os.path.exists(dev_path):
        print(f"[TRACE] Found config mapping: {dev_path}", file=sys.stderr, flush=True)
        sys.stdout.write(dev_path + "\n")
        sys.stdout.flush()
        return dev_path

    script_dir = os.path.dirname(os.path.abspath(__file__))
    fallback_path = os.path.join(script_dir, "..", "configs", "kms_config_mapping.json")
    fallback_path = os.path.normpath(fallback_path)
    attempted.append(fallback_path)
    print("[TRACE] Tried config mapping paths:", file=sys.stderr, flush=True)
    for p in attempted:
        print(f"  {p} exists={os.path.exists(p)}", file=sys.stderr, flush=True)
    sys.stdout.write(fallback_path + "\n")
    sys.stdout.flush()
    return fallback_path

CUSTOMER_CONFIG_FILE = get_config_file_path()

def load_customer_config():
    """Load customer configuration from JSON file."""
    if not os.path.exists(CUSTOMER_CONFIG_FILE):
        raise FileNotFoundError(
            f"Customer config file not found: {CUSTOMER_CONFIG_FILE}\n"
            f"Please ensure kms_config_mapping.json exists in kms/configs/"
        )
    
    with open(CUSTOMER_CONFIG_FILE, 'r') as f:
        config = json.load(f)
    
    if "customers" not in config:
        raise ValueError("Invalid customer config: missing 'customers' key")
    
    return config["customers"]

# Load customer configurations
CUSTOMERS = load_customer_config()

# Build CUSTOMER_OPTIONS for backward compatibility with interactive selection
CUSTOMER_OPTIONS = {
    str(i + 1): (name, cfg["base_dir"])
    for i, (name, cfg) in enumerate(CUSTOMERS.items())
}

# Build KMS_KEY_CFG_MAP for backward compatibility
KMS_KEY_CFG_MAP = {
    name: {
        "dir": tuple(cfg["kms_config"]["dir"]),
        "file": cfg["kms_config"]["file"],
    }
    for name, cfg in CUSTOMERS.items()
}

def set_kms_config_for_customer(customer_name: str) -> str:
    """
    Automatically set KMS_KEY_CFG_PATH based on customer/project name.
    Called by build scripts with -P parameter value.

    Args:
        customer_name: Customer/project name (ppj_fvg4, cpj_nissan, etc.)

    Returns:
        Path to KMS key config file
    """
    logger.debug("set_kms_config_for_customer() called with: '%s'", customer_name)
    # Normalize customer name
    customer_name = customer_name.lower().strip()
    logger.debug("Normalized customer name: '%s'", customer_name)
    logger.debug("Available customers in KMS_KEY_CFG_MAP: %s", list(KMS_KEY_CFG_MAP.keys()))
    
    
    
    # Validate customer exists in mapping
    if customer_name not in KMS_KEY_CFG_MAP:
        valid_customers = ", ".join(KMS_KEY_CFG_MAP.keys())
        logger.error("Customer '%s' NOT FOUND in KMS_KEY_CFG_MAP!", customer_name)
        logger.error("Valid customers: %s", valid_customers)
        raise ValueError(
            f"Unknown customer '{customer_name}'. Valid options: {valid_customers}"
        )
    entry = KMS_KEY_CFG_MAP[customer_name]
    logger.debug("Customer entry: %s", entry)
    logger.debug("PRJ_ROOT = %s", PRJ_ROOT)
    # Build absolute path to kms_key.cfg (handle both workspace structures)
    attempted = []
    import sys
    kms_key_cfg_path = os.path.join(
        PRJ_ROOT,
        "ws", "system", "security", "kms",
        *entry["dir"],
        entry["file"],
    )
    attempted.append(kms_key_cfg_path)
    if os.path.exists(kms_key_cfg_path):
        print(f"[TRACE] Found key config: {kms_key_cfg_path}", file=sys.stderr)
    else:
        print(f"[TRACE] Tried key config: {kms_key_cfg_path} exists=False", file=sys.stderr)
        # Try dev workspace path
        kms_key_cfg_path = os.path.join(
            PRJ_ROOT,
            "system", "security", "kms",
            *entry["dir"],
            entry["file"],
        )
        attempted.append(kms_key_cfg_path)
        if os.path.exists(kms_key_cfg_path):
            print(f"[TRACE] Found key config: {kms_key_cfg_path}", file=sys.stderr)
        else:
            print(f"[TRACE] Tried key config: {kms_key_cfg_path} exists=False", file=sys.stderr)
    if not os.path.exists(kms_key_cfg_path):
        print("[TRACE] All attempted key config paths:", file=sys.stderr)
        for p in attempted:
            print(f"  {p} exists={os.path.exists(p)}", file=sys.stderr)
        logger.error("KMS key config file NOT FOUND at: %s", kms_key_cfg_path)
        raise FileNotFoundError(
            f"KMS key config file does not exist: {kms_key_cfg_path}"
        )
    # Only print the actual path to stdout for shell use
    print(kms_key_cfg_path)
    # Export environment variables for Python sub-processes and kms_logging
    os.environ["CUSTOMER_NAME"] = customer_name
    os.environ["KMS_WORKSPACE_ROOT"] = PRJ_ROOT
    os.environ["KMS_KEY_CFG_PATH"] = kms_key_cfg_path
    logger.debug("Environment variables set:")
    logger.debug("  CUSTOMER_NAME       = %s", customer_name)
    logger.debug("  KMS_WORKSPACE_ROOT  = %s", PRJ_ROOT)
    logger.debug("  KMS_KEY_CFG_PATH    = %s", kms_key_cfg_path)
    logger.info("Auto-detected customer   : %s", customer_name)
    logger.info("KMS_KEY_CFG_PATH         : %s", kms_key_cfg_path)
    return kms_key_cfg_path


def ensure_customer_base_dir_interactive() -> str:
    """
    Legacy interactive customer selection (for manual testing).
    For automated builds, use set_kms_config_for_customer() instead.
    """
    if "CUSTOMER_BASE_DIR" in os.environ:
        return os.environ["CUSTOMER_BASE_DIR"]

    print("\nSelect CUSTOMER for this execution:\n")
    for key, (name, _) in CUSTOMER_OPTIONS.items():
        print(f"  {key}. {name}")

    max_choice = len(CUSTOMER_OPTIONS)
    while True:
        choice = input(f"\nEnter choice [1-{max_choice}]: ").strip()
        if choice not in CUSTOMER_OPTIONS:
            print("Invalid choice")
            continue

        customer_name, relative_dir = CUSTOMER_OPTIONS[choice]

        # Use new automatic function
        set_kms_config_for_customer(customer_name)
        
        # Set legacy CUSTOMER_BASE_DIR for backward compatibility
        os.environ["CUSTOMER_BASE_DIR"] = relative_dir
        
        logger.info("CUSTOMER_BASE_DIR        : %s", relative_dir)

        return relative_dir

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="KMS Environment Bootstrapper")
    parser.add_argument('--auto-select', metavar='CUSTOMER', type=str, help='Auto-select KMS config for customer/project')
    args = parser.parse_args()
    if args.auto_select:
        try:
            cfg_path = set_kms_config_for_customer(args.auto_select)
            # Only print .cfg path to stdout for shell usage
            if cfg_path.endswith('.cfg'):
                print(cfg_path)
            else:
                print(f"[ERROR] No .cfg file found for customer '{args.auto_select}'", file=sys.stderr)
                sys.exit(1)
        except Exception as e:
            print(f"[ERROR] {e}", file=sys.stderr)
            sys.exit(1)

