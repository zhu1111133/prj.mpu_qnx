from pathlib import Path


def assert_path_exist(path: str, error_message: str) -> None:
    if not Path(path).exists():
        raise FileNotFoundError(error_message)
