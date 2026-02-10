# env_bootstrap.py
import os
import json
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
    # Try build workspace path first
    ws_path = os.path.join(PRJ_ROOT, "ws", "system", "security", "kms", "configs", "kms_config_mapping.json")
    if os.path.exists(ws_path):
        return ws_path
    
    # Try dev workspace path
    dev_path = os.path.join(PRJ_ROOT, "system", "security", "kms", "configs", "kms_config_mapping.json")
    if os.path.exists(dev_path):
        return dev_path
    
    # Fallback: relative to this script file
    script_dir = os.path.dirname(os.path.abspath(__file__))
    fallback_path = os.path.join(script_dir, "..", "configs", "kms_config_mapping.json")
    return os.path.normpath(fallback_path)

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
    print(f"\n[DEBUG:env_bootstrap.py] set_kms_config_for_customer() called with: '{customer_name}'")
    
    # Normalize customer name
    customer_name = customer_name.lower().strip()
    print(f"[DEBUG:env_bootstrap.py] Normalized customer name: '{customer_name}'")
    
    print(f"[DEBUG:env_bootstrap.py] Available customers in KMS_KEY_CFG_MAP: {list(KMS_KEY_CFG_MAP.keys())}")
    
    # Validate customer exists in mapping
    if customer_name not in KMS_KEY_CFG_MAP:
        valid_customers = ", ".join(KMS_KEY_CFG_MAP.keys())
        print(f"[ERROR:env_bootstrap.py] Customer '{customer_name}' NOT FOUND in KMS_KEY_CFG_MAP!")
        print(f"[ERROR:env_bootstrap.py] Valid customers: {valid_customers}")
        raise ValueError(
            f"Unknown customer '{customer_name}'. Valid options: {valid_customers}"
        )
    
    entry = KMS_KEY_CFG_MAP[customer_name]
    print(f"[DEBUG:env_bootstrap.py] Customer entry: {entry}")
    print(f"[DEBUG:env_bootstrap.py] PRJ_ROOT = {PRJ_ROOT}")
    
    # Build absolute path to kms_key.cfg (handle both workspace structures)
    # Try build workspace path first
    kms_key_cfg_path = os.path.join(
        PRJ_ROOT,
        "ws", "system", "security", "kms",
        *entry["dir"],
        entry["file"],
    )
    
    print(f"[DEBUG:env_bootstrap.py] Trying build workspace path: {kms_key_cfg_path}")
    print(f"[DEBUG:env_bootstrap.py] File exists: {os.path.exists(kms_key_cfg_path)}")
    
    if not os.path.exists(kms_key_cfg_path):
        # Try dev workspace path
        kms_key_cfg_path = os.path.join(
            PRJ_ROOT,
            "system", "security", "kms",
            *entry["dir"],
            entry["file"],
        )
        print(f"[DEBUG:env_bootstrap.py] Trying dev workspace path: {kms_key_cfg_path}")
        print(f"[DEBUG:env_bootstrap.py] File exists: {os.path.exists(kms_key_cfg_path)}")
    
    if not os.path.exists(kms_key_cfg_path):
        print(f"[ERROR:env_bootstrap.py] KMS key config file NOT FOUND at: {kms_key_cfg_path}")
        raise FileNotFoundError(
            f"KMS key config file does not exist: {kms_key_cfg_path}"
        )
    
    # Export environment variables
    os.environ["CUSTOMER_NAME"] = customer_name
    os.environ["KMS_WORKSPACE_ROOT"] = PRJ_ROOT
    os.environ["KMS_KEY_CFG_PATH"] = kms_key_cfg_path
    
    print(f"[DEBUG:env_bootstrap.py] Environment variables set:")
    print(f"[DEBUG:env_bootstrap.py]   CUSTOMER_NAME       = {customer_name}")
    print(f"[DEBUG:env_bootstrap.py]   KMS_WORKSPACE_ROOT  = {PRJ_ROOT}")
    print(f"[DEBUG:env_bootstrap.py]   KMS_KEY_CFG_PATH    = {kms_key_cfg_path}")
    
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

