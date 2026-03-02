import os
import sys
import logging

_LOG_FORMAT = "[%(levelname)s] %(asctime)s - %(name)s - %(message)s"


def assign_log_file_path():
    customer_name = os.getenv("CUSTOMER_NAME")
    workspace_root = os.getenv("KMS_WORKSPACE_ROOT")

    if not customer_name or not workspace_root:
        # Env vars not set yet (e.g. kms_keyderive_mcu called before set_kms_config_for_customer)
        # Fall back to console-only logging — do not block the build
        return None

    if customer_name == "ppj_fvg4":
        log_dir = os.path.join(
            workspace_root,
            "ws", "system", "security", "kms",
            "keys", "platform",
        )
    else:
        log_dir = os.path.join(
            workspace_root,
            "ws", "system", "security", "kms",
            "keys", "customer",
        )

    os.makedirs(log_dir, exist_ok=True)
    return os.path.join(log_dir, "log.txt")

def setup_logging():
    root_logger = logging.getLogger()

    if root_logger.handlers:
        return

    root_logger.setLevel(logging.INFO)

    formatter = logging.Formatter(_LOG_FORMAT)

    log_file_path = assign_log_file_path()

    if log_file_path:
        logging.info("KMS log file path : %s", log_file_path)
        file_handler = logging.FileHandler(log_file_path, mode="a")
        file_handler.setFormatter(formatter)
        root_logger.addHandler(file_handler)

    console_handler = logging.StreamHandler(sys.stdout)
    console_handler.setFormatter(formatter)
    root_logger.addHandler(console_handler)

    if os.getenv("KMS_DEBUG", "0") == "1":
        root_logger.setLevel(logging.DEBUG)
        root_logger.debug("Debug logging enabled")
