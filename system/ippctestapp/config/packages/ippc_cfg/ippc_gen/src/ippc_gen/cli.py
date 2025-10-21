"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  @copyright (c) 2024 by Robert Bosch GmbH.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================

import argparse
import logging
from pathlib import Path

from .config import IppcConfig
from .generator import IppcGenerators

# Set up logging
logging.basicConfig(
    format="%(name)s - %(levelname)s - %(message)s",
    level=logging.INFO,
)


def main() -> int:
    parser = argparse.ArgumentParser(prog="ippc_gen", description="Generate IPPC interface and registry code")
    parser.add_argument("config", type=Path, help="Path to the registry configuration file")
    parser.add_argument("output", type=Path, help="Base path for output files")

    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument("--interface-only", "-i", action="store_true", default=False, help="Generate only interface")
    group.add_argument("--docs-only", "-d", action="store_true", default=False, help="Generate only documentation")

    parser.add_argument("--verbose", "-v", action="store_true", default=False, help="Enable verbose logging")

    args = parser.parse_args()

    if args.verbose:
        logging.getLogger().setLevel(logging.DEBUG)

    if not args.config.exists():
        print(f"ERROR: Config file {args.config} does not exist")  # noqa: T201
        return 1

    registry_config = IppcConfig.load(args.config)

    generator = IppcGenerators(registry_config, args.output)
    if not args.docs_only:
        generator.interface()

    if not args.interface_only:
        generator.docs()

    return 0
