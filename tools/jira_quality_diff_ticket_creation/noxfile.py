"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""Nox configuration file for JIRA quality ticket creation."""

import nox

# To test with different python versions, add them to the list below and set `venv_backend` on each sessions to uv.
PYTHON_VERSIONS = ["3.10"]


def uv_pip_install(session, *packages):
    """Installs packages using the uv pip."""
    session.run("uv", "pip", "install", *packages)


def setup_session(session):
    """Sets environment variables and installs dependencies."""
    session.env["UV_LINK_MODE"] = "symlink"

    requirements = nox.project.load_toml("pyproject.toml")["project"]["dependencies"]
    session.run("uv", "pip", "install", "--no-deps", "--no-build-isolation", "--offline", "--editable", ".")
    uv_pip_install(session, *requirements)


@nox.session(python=PYTHON_VERSIONS, venv_backend="none", reuse_venv=True)
def ruff(session):
    """Run ruff for code formatting."""
    setup_session(session)
    uv_pip_install(session, "ruff")
    session.run("ruff", "format", "--config", "../../../pyproject.toml", "--check", ".")
    session.run("ruff", "check", "--config", "../../../pyproject.toml", ".")


@nox.session(python=PYTHON_VERSIONS, venv_backend="none", reuse_venv=True)
def test(session):
    """Run tests with coverage."""
    setup_session(session)
    uv_pip_install(session, "coverage", "pytest")
    session.run("coverage", "run", "--rcfile=pyproject.toml", include_outer_env=False)
    session.run("coverage", "report", "--rcfile=pyproject.toml")


@nox.session(python=PYTHON_VERSIONS, venv_backend="none", reuse_venv=True)
def type(session):
    """Run mypy for type checking."""
    setup_session(session)
    uv_pip_install(session, "mypy")
    session.run(
        "mypy",
        "--config-file",
        "../../../pyproject.toml",
        "--package",
        "jira_quality_diff_ticket_creation",
        external=True,
    )
