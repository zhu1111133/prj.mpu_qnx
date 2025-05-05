import logging
from argparse import ArgumentParser

from .config import Config
from .executor import Executor

_config: Config = None


def init(test_executable_name: str) -> None:
    parser = ArgumentParser(
        prog="GoogleTestBaremetal Qualification",
        description="Test runner for Google Test Baremetal",
    )
    parser.add_argument(
        "-p",
        "--profile_name",
        required=True,
        help="Name of the test profile where executable would run",
    )
    (known_args, _) = parser.parse_known_args()
    logging.basicConfig(format="%(levelname)s: %(message)s", level=logging.INFO)
    global _config
    _config = Config(test_executable_name, known_args.profile_name)
    logging.debug(f"Framework is initialized. Config: {_config}")


def get_config() -> Config:
    global _config
    if _config is None:
        raise RuntimeError("Framework is not setup. Config is not initialized")
    return _config


def create_executor() -> Executor:
    return Executor(get_config())
