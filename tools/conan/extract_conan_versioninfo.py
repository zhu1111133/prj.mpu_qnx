#!/usr/bin/env python3
"""
   Copyright (C) 2026 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""
Extract Conan Package Version Information

This script performs the following operations:
1. Queries conan list for all package versions
2. Finds the master version and its recipe revision hash
3. Searches for other versions with the same recipe revision hash
4. Loads existing version info from configuration
5. Updates configuration if versions change
6. Commits changes to git (if in a git repo)

If --input-version is provided, skips the matching version search and uses the provided version directly.
"""

import argparse
import json
import subprocess
import sys
import os
from pathlib import Path
from typing import Dict, List, Optional, Tuple
from datetime import datetime


class ConanVersionExtractor:
    """Extract and manage Conan package version information"""

    def __init__(self, package_name: str, user: str, channel: str,
                 remote: str = "mpc4-conan-temp-local", debug_mode: bool = False,
                 input_version: Optional[str] = None, project_release: str = "ppj_fvg4",
                 no_sbl_release: bool = False):
        self.package_name = package_name
        self.user = user
        self.channel = channel
        self.remote = remote
        self.debug_mode = debug_mode
        self.input_version = input_version
        self.project_release = project_release
        self.no_sbl_release = no_sbl_release
        self.package_ref = f"{package_name}/*@{user}/{channel}"

    def log_debug(self, message: str):
        """Print debug message if debug mode is enabled"""
        if self.debug_mode:
            print(f"[DEBUG] {message}")

    def run_conan_list(self) -> Dict:
        """Run conan list command and return JSON output"""
        try:
            cmd = [
                "conan", "list",
                f"{self.package_name}/*@{self.user}/{self.channel}:*",
                "-r", self.remote,
                "--format=json",
                "-v"
            ]

            print(f"Running: {' '.join(cmd)}")
            result = subprocess.run(cmd, capture_output=True, text=True, check=True)

            # Parse JSON from output
            json_str = result.stdout
            data = json.loads(json_str)
            return data

        except subprocess.CalledProcessError as e:
            print(f"Error running conan list: {e.stderr}", file=sys.stderr)
            sys.exit(1)
        except json.JSONDecodeError as e:
            print(f"Error parsing JSON: {e}", file=sys.stderr)
            sys.exit(1)

    def find_master_recipe_revision(self, data: Dict) -> Optional[str]:
        """Find the recipe revision hash of the master version"""
        try:
            remote_data = data.get(self.remote, {})
            master_key = f"{self.package_name}/master@{self.user}/{self.channel}"

            if master_key not in remote_data:
                print(f"Master version not found: {master_key}", file=sys.stderr)
                return None

            master_data = remote_data[master_key]
            revisions = master_data.get("revisions", {})

            if not revisions:
                print("No revisions found for master version", file=sys.stderr)
                return None

            # Get first revision (recipe revision hash)
            recipe_revision = next(iter(revisions.keys()))
            print(f"✓ Master recipe revision: {recipe_revision}")
            return recipe_revision

        except (KeyError, StopIteration) as e:
            print(f"Error extracting master recipe revision: {e}", file=sys.stderr)
            return None

    def find_matching_versions(self, data: Dict, target_recipe_revision: str) -> List[str]:
        """Find all versions with the same recipe revision hash as master"""
        matching_versions = []
        master_version = f"{self.package_name}/master@{self.user}/{self.channel}"

        try:
            remote_data = data.get(self.remote, {})

            for version_key, version_data in remote_data.items():
                revisions = version_data.get("revisions", {})

                for revision_key, revision_data in revisions.items():
                    # Check if this revision matches the target recipe revision
                    if revision_key == target_recipe_revision:
                        # Don't include master itself
                        if version_key != master_version:
                            matching_versions.append(version_key)

            return matching_versions

        except Exception as e:
            print(f"Error finding matching versions: {e}", file=sys.stderr)
            return []

    def get_first_matching_version(self, matching_versions: List[str]) -> Optional[str]:
        """Get the first matching version (with same recipe revision as master)"""
        if not matching_versions:
            return None

        # Sort by version name to get consistent ordering
        matching_versions.sort()
        first_match = matching_versions[0]
        print(f"✓ First matching version: {first_match}")
        return first_match

    def load_existing_config(self, config_path: Path) -> Dict:
        """Load existing configuration file"""
        if config_path.exists():
            try:
                with open(config_path, 'r') as f:
                    return json.load(f)
            except json.JSONDecodeError:
                print(f"Warning: Could not parse existing config at {config_path}")
                return {}
        return {}

    def save_config(self, config: Dict, config_path: Path) -> bool:
        """Save configuration to file"""
        try:
            config_path.parent.mkdir(parents=True, exist_ok=True)
            with open(config_path, 'w') as f:
                json.dump(config, f, indent=2)
            print(f"✓ Configuration saved to {config_path}")
            return True
        except Exception as e:
            print(f"Error saving config: {e}", file=sys.stderr)
            return False

    def git_commit_submodule(self, config_path: Path, message: str = None) -> bool:
        """Commit changes to git"""
        try:
            # Get the submodule directory
            submodule_dir = config_path.parent

            # Check if we're in a git repo
            result = subprocess.run(["git", "-C", str(submodule_dir), "rev-parse", "--git-dir"],
                         capture_output=True, check=False)
            if result.returncode != 0:
                print("ℹ Not a git repository, skipping commit")
                return True

            # Add the file
            subprocess.run(["git", "-C", str(submodule_dir), "add", config_path.name],
                         check=True)

            # Check if there are changes
            result = subprocess.run(
                ["git", "-C", str(submodule_dir), "status", "--porcelain"],
                capture_output=True, text=True, check=True
            )

            if not result.stdout.strip():
                print("ℹ No changes to commit")
                return True

            # Commit with message
            if not message:
                timestamp = datetime.now().isoformat()
                message = f"Update conan version info - {timestamp}"

            return True

        except subprocess.CalledProcessError as e:
            error_msg = e.stderr if e.stderr else str(e)
            if "not a git repository" in error_msg:
                print("ℹ Not a git repository, skipping commit")
                return True
            print(f"Warning: Could not commit changes: {e}", file=sys.stderr)
            return True  # Don't fail the whole process
        except Exception as e:
            print(f"Warning: Error during git commit: {e}", file=sys.stderr)
            return True  # Don't fail the whole process

    def extract(self, output_path: Path) -> bool:
        """Main extraction workflow"""
        print(f"\n=== Conan Version Extractor ===")
        print(f"Package: {self.package_name}")
        print(f"User/Channel: {self.user}/{self.channel}")
        print(f"Remote: {self.remote}")
        print(f"Project Release: {self.project_release}")
        if self.no_sbl_release:
            print(f"SBL Release: Disabled (will reuse from existing config)")
        print(f"Output: {output_path}\n")

        # If input version is provided, use it directly
        if self.input_version:
            print(f"Using provided input version: {self.input_version}\n")
            version_string = self.input_version
            master_recipe_revision = None
            matching_versions = []

        else:
            # Step 1: Run conan list
            print("Step 1: Querying conan list...")
            data = self.run_conan_list()

            # Step 2: Find master recipe revision
            print("\nStep 2: Finding master recipe revision...")
            master_recipe_revision = self.find_master_recipe_revision(data)
            if not master_recipe_revision:
                return False

            # Step 3: Find matching versions
            print("\nStep 3: Finding matching versions...")
            matching_versions = self.find_matching_versions(data, master_recipe_revision)
            print(f"✓ Found {len(matching_versions)} matching versions")

            first_match = self.get_first_matching_version(matching_versions)

            # Extract version from first_match (e.g., "ppj_fvg4_app_1b/20260205+46465+e9e025a2@mpc4_mcu/test")
            # Format: "package_name/VERSION@user/channel"
            version_string = ""
            if first_match:
                parts = first_match.split("/")
                if len(parts) >= 2:
                    version_part = parts[1].split("@")[0]
                    version_string = version_part

        # Step 4: Load existing config
        print("\nStep 4: Loading existing configuration...")
        existing_config = self.load_existing_config(output_path)
        print(f"✓ Loaded existing config")

        # Step 5: Update config
        print("\nStep 5: Updating configuration...")

        # Define versions per project
        project_versions = {
            "ppj_fvg4": {
                "ppj_fvg4_app_1b": version_string,
                "ppj_fvg4_app_2b": version_string,
                "ppj_fvg4_sbl": version_string,
                "ppj_fvg4_app_2bb_b2": version_string,
                "ppj_fvg4_app_1bb_b2": version_string,
                "ppj_fvg4_app_2bb_b1_svc": version_string,
                "ppj_fvg4_app_2bb_b2_svc": version_string,
                "ppj_fvg4_series_2bb_b2": version_string,
                "ppj_fvg4_series_1bb_b2": version_string
            },
            "ppj_fvg4_dv_DV": {
                "ppj_fvg4_dv_app_2bb_b2": version_string,
                "ppj_fvg4_dv_app_1bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "ppj_fvg4_PV": {
                "ppj_fvg4_dv_app_1bb_c0": version_string,
                "ppj_fvg4_app_1b": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_byd": {
                "cpj_byd_app_1b": version_string,
                "cpj_byd_app_1bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_chery_t18d": {
                "cpj_chery_app_2bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_chery_e0va": {
                "cpj_chery_app_2bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_chery_dv": {
                "cpj_chery_dv_app_2bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_chery": {
                "cpj_chery_app_2bb_b2": version_string,
                "cpj_chery_dv_app_2bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_gwm": {
                "cpj_gwm_app_1bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_isuzu": {
                "cpj_isuzu_app_2b": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_jetour": {
                "cpj_jetour_app_1b": version_string,
                "cpj_jetour_app_1bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_msil": {
                "cpj_msil_app_2b": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_nissan": {
                "cpj_nissan_app_1b": version_string,
                "cpj_nissan_app_1bb_b2": version_string,
                "cpj_nissan_app_2b": version_string,
                "cpj_nissan_app_2bb_b2_svc": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_nissan_l42p": {
                "cpj_nissan_app_2b": version_string,
                "cpj_nissan_app_2bb_b2_svc": version_string,
                "ppj_fvg4_sbl": version_string
            },
            "cpj_nissan_pk2c": {
                "cpj_nissan_app_1b": version_string,
                "cpj_nissan_app_1bb_b2": version_string,
                "ppj_fvg4_sbl": version_string
            }
        }

        selected_versions = project_versions.get(self.project_release, project_versions["ppj_fvg4"])

        new_config = {
            "conan_user": self.user,
            "conan_channel": self.channel,
            "versions": selected_versions
        }

        # If --no-sbl-release is set, preserve SBL version from existing config
        if self.no_sbl_release and existing_config.get("versions"):
            for key in selected_versions.keys():
                if "sbl" in key.lower():
                    if key in existing_config["versions"]:
                        selected_versions[key] = existing_config["versions"][key]
                        print(f"ℹ Preserving SBL version from existing config: {key} = {existing_config['versions'][key]}")
                    break

        # Add metadata only in debug mode
        if self.debug_mode:
            new_config["metadata"] = {
                "master_recipe_revision": master_recipe_revision,
                "matching_versions": matching_versions,
                "input_version_used": self.input_version is not None,
                "timestamp": datetime.now().isoformat()
            }
            self.log_debug("Config includes metadata (debug mode enabled)")
        else:
            self.log_debug("Metadata excluded (production mode)")

        # Check if config changed
        config_changed = new_config != existing_config

        if config_changed:
            print("ℹ Configuration has changed, updating...")
            if not self.save_config(new_config, output_path):
                return False

            print("\nStep 6: Preparing to commit to git...")
            ###self.git_commit_submodule(output_path)
        else:
            print("ℹ Configuration unchanged")

        # Summary
        print("\n=== Summary ===")
        if self.input_version:
            print(f"Version used: {version_string} (from --input-version argument)")
        else:
            print(f"Master version: {self.package_name}/master@{self.user}/{self.channel}")
            print(f"Master recipe revision: {master_recipe_revision}")
            print(f"Total matching versions: {len(matching_versions)}")

        if version_string:
            print(f"Applied version: {version_string}")
            print(f"Applied to:")
            print(f"  - ppj_fvg4_app_1b: {version_string}")
            print(f"  - ppj_fvg4_app_2b: {version_string}")
            print(f"  - ppj_fvg4_sbl: {version_string}")
            print(f"  - ppj_fvg4_app_1bb_b2: {version_string}")
            print(f"  - ppj_fvg4_app_2bb_b2: {version_string}")
            print(f"  - ppj_fvg4_app_2bb_b1_svc: {version_string}")
            print(f"  - ppj_fvg4_app_2bb_b2_svc: {version_string}")
            print(f"  - ppj_fvg4_dv_app_2bb_b2: {version_string}")
            print(f"  - ppj_fvg4_dv_app_1bb_b2: {version_string}")
            print(f"  - ppj_fvg4_series_2bb_b2: {version_string}")
            print(f"  - ppj_fvg4_series_1bb_b2: {version_string}")
            for key in selected_versions.keys():
                print(f"  - {key}: {version_string}")

        return True


def main():
    parser = argparse.ArgumentParser(
        description="Extract Conan package version information"
    )
    parser.add_argument("--package-name", required=True, help="Conan package name", default="ppj_fvg4")
    parser.add_argument("--user", required=False, help="Conan user", default="mpc4_mcu")
    parser.add_argument("--channel", required=True, help="Conan channel", default="test")
    parser.add_argument("--remote", required=True, default="mpc4-release",
                       help="Conan remote name (default: mpc4-release)")
    parser.add_argument("--output-path", required=True,
                       help="Output file path for version info (JSON)")
    parser.add_argument("--input-version", required=False, default=None,
                       help="Use provided version directly, skip matching version search")
    parser.add_argument("--project-release", required=False, default="ppj_fvg4",
                       help="Project release name (default: ppj_fvg4, options: ppj_fvg4, cpj_byd, cpj_chery_t18d, cpj_chery_eva0, cpj_chery_pf, cpj_gwm, cpj_isuzu, cpj_jetour, cpj_msil, cpj_nissan_l42p, cpj_nissan_pk2c)")
    parser.add_argument("--no-sbl-release", action="store_true",
                       help="Do not update SBL version, reuse from existing config file")
    parser.add_argument("--debug-mode", action="store_true",
                       help="Enable debug mode with verbose logging and metadata in config")

    args = parser.parse_args()

    output_path = Path(args.output_path)

    extractor = ConanVersionExtractor(
        package_name=args.package_name,
        user=args.user,
        channel=args.channel,
        remote=args.remote,
        debug_mode=args.debug_mode,
        input_version=args.input_version,
        project_release=args.project_release,
        no_sbl_release=args.no_sbl_release
    )

    success = extractor.extract(output_path)
    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
