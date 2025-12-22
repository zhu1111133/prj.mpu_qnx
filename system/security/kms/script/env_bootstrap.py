# env_bootstrap.py
import os
import logging

logger = logging.getLogger(__name__)

def workspace_root():
    cwd = os.getcwd()
    if "ws" not in cwd:
        raise RuntimeError("Expected to run inside workspace containing 'ws'")
    return cwd.split("ws")[0]

PRJ_ROOT = workspace_root()

CUSTOMER_OPTIONS = {
    "1": ("ppj_fvg4", "platform"),
    "2": ("cpj_nissan", "customer/cpj_nissan"),
    "3": ("cpj_msil", "customer/cpj_msil"),
    "4": ("cpj_isuzu", "customer/cpj_isuzu"),
}

KMS_KEY_CFG_MAP = {
    "ppj_fvg4": {
        "dir": ("keys", "platform"),
        "file": "kms_key.cfg",
    },
    "cpj_nissan": {
        "dir": ("keys", "customer"),
        "file": "kms_key_cpj_nissan.cfg",
    },
    "cpj_msil": {
        "dir": ("keys", "customer"),
        "file": "kms_key_cpj_msil.cfg",
    },
    "cpj_isuzu": {
        "dir": ("keys", "customer"),
        "file": "kms_key_cpj_isuzu.cfg",
    },
}

def ensure_customer_base_dir_interactive() -> str:
    if "CUSTOMER_BASE_DIR" in os.environ:
        return os.environ["CUSTOMER_BASE_DIR"]

    print("\nSelect CUSTOMER for this execution:\n")
    for key, (name, _) in CUSTOMER_OPTIONS.items():
        print(f"  {key}. {name}")

    while True:
        choice = input("\nEnter choice [1-4]: ").strip()
        if choice not in CUSTOMER_OPTIONS:
            print("Invalid choice")
            continue

        customer_name, relative_dir = CUSTOMER_OPTIONS[choice]

        # ONLY export relative path
        os.environ["CUSTOMER_NAME"] = customer_name
        os.environ["CUSTOMER_BASE_DIR"] = relative_dir

        # Resolve kms_key.cfg path
        if customer_name not in KMS_KEY_CFG_MAP:
            raise ValueError(f"No KMS key config mapping for {customer_name}")

        entry = KMS_KEY_CFG_MAP[customer_name]

        kms_key_cfg_path = os.path.join(
            PRJ_ROOT,
            "ws", "system", "security", "kms",
            *entry["dir"],
            entry["file"],
        )
        if not os.path.exists(kms_key_cfg_path):
            raise FileNotFoundError(
                f"KMS key config file does not exist: {kms_key_cfg_path}"
            )

        # ---- export workspace root for others ----
        os.environ["KMS_WORKSPACE_ROOT"] = PRJ_ROOT
        os.environ["KMS_KEY_CFG_PATH"] = kms_key_cfg_path

        logger.info("Customer selected        : %s", customer_name)
        logger.info("CUSTOMER_BASE_DIR         : %s", relative_dir)
        logger.info("KMS_KEY_CFG_PATH          : %s", kms_key_cfg_path)

        return relative_dir

