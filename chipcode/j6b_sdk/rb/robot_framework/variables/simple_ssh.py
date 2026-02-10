# Direct functions for SSH access in Robot Framework tests
import paramiko
import sys
import os
from robot.api import logger

# Global variables to store connection state
_client = None
_current_host = None
_current_port = None
_current_username = None

def open_connection(host="192.168.8.2", port=22, timeout=30, alias=None):
    """Open an SSH connection to the specified host."""
    global _current_host, _current_port
    
    # Store connection info
    _current_host = host
    _current_port = port
    
    logger.info(f"Python version: {sys.version}")
    logger.info(f"Paramiko version: {paramiko.__version__}")
    logger.info(f"Opening connection to {host}:{port}")
    
    return alias or host
    
def login(username="root", password="", timeout=30):
    """Login to the current SSH connection."""
    global _client, _current_username, _current_host, _current_port
    
    if not _current_host:
        raise RuntimeError("No connection opened. Call 'Open Connection' first.")
    
    _current_username = username
    logger.info(f"Logging in to {_current_host}:{_current_port} as {username}")
    
    # Create a new client
    _client = paramiko.SSHClient()
    _client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    
    try:
        _client.connect(
            _current_host,
            port=_current_port,
            username=username,
            password=password,
            allow_agent=False,
            look_for_keys=False,
            timeout=timeout,
            disabled_algorithms={"pubkeys": ["rsa-sha2-256", "rsa-sha2-512"]}
        )
        
        # Test the connection
        stdin, stdout, stderr = _client.exec_command("echo 'Connection test'")
        output = stdout.read().decode()
        logger.info(f"Test output: {output}")
        
        logger.info("Login successful")
        return True
    except Exception as e:
        logger.error(f"Login failed: {e}")
        _client = None
        raise RuntimeError(f"Login failed: {e}")

def execute_command(command, timeout=30):
    """Execute a command on the current SSH connection."""
    global _client
    
    if not _client:
        raise RuntimeError("Not logged in. Call 'Login' first.")
    
    try:
        logger.info(f"Executing command: {command}")
        
        # Convert timeout to float if it's a string with units like '30 seconds'
        timeout_value = timeout
        if isinstance(timeout, str):
            # Handle common time units
            if "second" in timeout.lower():
                timeout_value = float(timeout.split()[0])
            elif "minute" in timeout.lower():
                timeout_value = float(timeout.split()[0]) * 60
            else:
                # Default to seconds if no unit is specified
                try:
                    timeout_value = float(timeout)
                except ValueError:
                    timeout_value = 30  # Default to 30 seconds if conversion fails
                    
        stdin, stdout, stderr = _client.exec_command(command, timeout=timeout_value)
        output = stdout.read().decode('utf-8').strip()
        error = stderr.read().decode('utf-8').strip()
        
        if error:
            logger.warn(f"{error}")
            logger.info(f"Command output: {output}")
            return error
        
        logger.info(f"Command output: {output}")
        return output
    except Exception as e:
        logger.error(f"Command execution failed: {e}")
        raise RuntimeError(f"Command execution failed: {e}")

def close_connection():
    """Close the current SSH connection."""
    global _client, _current_host, _current_port, _current_username
    
    if not _client:
        logger.warn("No connection to close")
        return
    
    try:
        logger.info(f"Closing connection to {_current_host}")
        _client.close()
        _client = None
        _current_host = None
        _current_port = None
        _current_username = None
        logger.info("SSH connection closed successfully")
    except Exception as e:
        logger.error(f"Failed to close SSH connection: {e}")
        raise RuntimeError(f"Failed to close SSH connection: {e}")

def close_all_connections():
    """Close all SSH connections."""
    close_connection()

def get_script_directory():
    return os.path.dirname(os.path.abspath(__file__))
