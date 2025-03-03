import re
import subprocess
import argparse
from datetime import datetime

def get_latest_remote_version(package_reference, remote_name):
    try:
        # Use subprocess to call Conan and retrieve package information
        result = subprocess.run(
            ["conan", "search", package_reference, "-r", remote_name],
            capture_output=True,
            text=True,
            check=True
        )
        
        # Find versions in the output using regex, assuming format "1.x.y"
        versions = re.findall(r"(\d+\.\d+\.\d+)", result.stdout)
        if not versions:
            raise ValueError("No valid version found")

        # Sort versions and return the latest one
        latest_version = sorted(versions, key=lambda s: list(map(int, s.split('.'))))[-1]
        return latest_version

    except subprocess.CalledProcessError as e:
        print("Failed to retrieve remote version:", e)
        return None

def get_next_version(current_version):
    # Extract major version, week number, and revision using regex
    match = re.match(r"(\d+)\.(\d+)\.(\d+)", current_version)
    if not match:
        raise ValueError("Invalid version format, expected 1.x.y")

    major_version = int(match.group(1))
    week_version = int(match.group(2))
    revision = int(match.group(3))

    # Get the current ISO week number
    current_week = datetime.now().isocalendar()[1]

    if week_version < current_week:
        # If the current week is greater than the stored week, update week and reset revision
        new_version = f"{major_version}.{current_week}.1"
    else:
        # Otherwise, only increment the revision
        new_version = f"{major_version}.{week_version}.{revision + 1}"

    return new_version

def get_next_remote_version(package_base_name, user_channel, remote_name):
    # Construct the package reference with a wildcard version to fetch all versions
    package_reference = f"{package_base_name}/*@{user_channel}"
    
    # Get the latest version from the remote
    current_version = get_latest_remote_version(package_reference, remote_name)
    if current_version:
        next_version = get_next_version(current_version)
        return next_version
    else:
        return None

def main():
    # Setup argument parser
    parser = argparse.ArgumentParser(description="Retrieve and calculate the next version for a Conan package.")
    parser.add_argument("--remote_name", required=True, help="The name of the Conan remote repository.")
    parser.add_argument("--package_base_name", required=True, help="The base name of the Conan package, e.g., bsw_sdk.")
    parser.add_argument("--user_channel", required=True, help="The user/channel for the Conan package, e.g., bsw/dev.")

    # Parse arguments
    args = parser.parse_args()

    # Retrieve next version
    next_version = get_next_remote_version(args.package_base_name, args.user_channel, args.remote_name)
    
    if next_version:
        print(next_version)
    else:
        print("Failed to determine the next version.")

# Entry point
if __name__ == "__main__":
    main()
