# copyright 2023 Robert Bosch GmbH. All rights reserved.

import os
import pathlib
from typing import List

import subprocess


_CONAN_VRTE_REMOTE = "vrte-rbdn-conan-snapshots-local"
_CONAN_VRTE_USER = "vrte-ci"
_CONAN_TIMEOUT = 90


def conan_cache_dir() -> pathlib.Path:
    """
    Gets the conan cache root path, checking environment variables.

    :return: Absolute path to .conan directory.
    """
    p = pathlib.Path.home()
    if os.environ.get("CONAN_USER_HOME") is not None:
        p = pathlib.Path(os.environ["CONAN_USER_HOME"]).absolute()
    p /= ".conan"

    if not p.exists():
        raise FileNotFoundError(f'Could not find ".conan" directory at path "{str(p)}".')
    else:
        return p


def conan_search(remote: str, package: str) -> List[str]:
    """
    Runs 'conan search' command to find full recipes for package in remote.

    :param remote: Remote in which to search package
    :param package: Package for which to find recipes
    :return: List of recipes found in remote package
    """
    cmd = f'conan search -r "{remote}" "{package}"'
    try:
        res = subprocess.run(cmd, shell=True, timeout=_CONAN_TIMEOUT, capture_output=True)
    except TimeoutError:
        raise RuntimeError(f"Command '{cmd}' timed out; run 'conan user' and ensure that remote "
                           f"'{_CONAN_VRTE_REMOTE}' is authenticated.")

    # decode bytes into str
    out: str = res.stdout.decode("utf-8")
    err: str = res.stderr.decode("utf-8")

    # check we didn't get an error
    if err:
        raise RuntimeError(f"Conan search error: {err}")
    else:
        out = out.strip().replace('\r', "")
        return [o for o in out.split('\n') if o.startswith(package)]


def conan_download(recipe: str, remote: str) -> None:
    """
    Runs 'conan download' command to download a recipe from a remote.

    :param recipe: Recipe to download
    :param remote: Remote from which to download recipe
    """
    cmd = f'conan download "{recipe}" -r "{remote}"'
    try:
        res = subprocess.run(cmd, shell=True, timeout=_CONAN_TIMEOUT, capture_output=True)
    except TimeoutError:
        raise RuntimeError(f"Command '{cmd}' timed out; run 'conan user' and ensure that remote "
                           f"'{_CONAN_VRTE_REMOTE}' is authenticated.")

    # decode bytes into str
    err: str = res.stderr.decode("utf-8")

    # check we didn't get an error
    if err:
        raise RuntimeError(f"Conan download error: {err}")


def conan_vrte_recipes(package: str, channel: str) -> List[str]:
    """
    Gets all recipes for package-channel combination available on VRTE remote for user.

    :param package: Package for which to find recipes
    :param channel: Usually "stable", "develop", or "tools"
    :return: List of recipes found in remote for package
    """
    remote = _CONAN_VRTE_REMOTE
    user = _CONAN_VRTE_USER

    # get all recipes
    recipes = conan_search(remote, package)
    if not recipes:
        raise RuntimeError(f'Package "{package}" not found by conan in remote "{remote}".')

    # only keep recipes matching user and channel
    recipes = [r for r in recipes if r.endswith(f"@{user}/{channel}")]
    if not recipes:
        raise RuntimeError(f'Package "{package}" found by conan in remote "{remote}" but no recipes '
                           f'matching "@{user}/{channel}".')

    return recipes


def conan_cache_recipe_dir(recipe: str) -> pathlib.Path:
    """
    Get root directory of downloaded recipe.
    If there are multiple package ids, picks the first one as returned by the filesystem.

    :param recipe: Recipe for package to find in local cache.
    :return: Absolute path to root directory of recipe.
    """
    # split recipe into components
    package, version = recipe.split('@')[0].split('/')
    user, channel = recipe.split('@')[1].split('/')

    # make our way into package directory
    pkg_dir = conan_cache_dir() / "data" / package / version / user / channel / "package"
    if not pkg_dir.exists():
        raise FileNotFoundError(f'Could not find directory for recipe "{recipe}" expected at path "{str(pkg_dir)}".')

    # should be at least a single package id available
    pkg_ids = list(pkg_dir.glob("*"))
    if not pkg_ids:
        raise FileNotFoundError(f'Could not find package id for recipe "{recipe}" at path "{str(pkg_dir)}".')
    else:
        # if more than one pkg_id, probably just corresponds to different platforms
        # just take the first one
        pkg_dir /= pkg_ids[0]

    return pkg_dir


def conan_obtain_latest_vrte_package_dir(package: str, channel: str) -> pathlib.Path:
    """
    Download package, and obtain root directory to downloaded package from conan cache.

    :param package: Package for which to get path
    :param channel: Usually "stable", "develop", or "tools"
    :return: Absolute path to root directory of package
    """
    _recipes: List[str] = conan_vrte_recipes(package, channel)

    # _recipes guaranteed to not be empty
    # only keep last recipe, i.e. the latest version
    recipe: str = _recipes[-1]

    # download recipe
    conan_download(recipe, _CONAN_VRTE_REMOTE)

    # get recipe dir
    return conan_cache_recipe_dir(recipe)
