
#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

git config --global --add safe.directory /workspaces

REPO_ROOT=$(git rev-parse --show-toplevel)
if [ -z "$REPO_ROOT" ]; then
    REPO_ROOT=$PWD
fi

echo "Repository root: $REPO_ROOT"

# Default config and build paths (platform build)
SPHINX_DOC_PATH="$REPO_ROOT/tools/docs/source"
BUILD_DIR="${BUILD_DIR:-$REPO_ROOT/.build/html}"

# Default change directory is repo root; overridden per customer
CHANGE_DIR="$REPO_ROOT"

case "$1" in
    --ppj_fvg4)
        CHANGE_DIR="$REPO_ROOT/customers/ppj_fvg4"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --isuzu)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_isuzu"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --nissan)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_nissan"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --msil)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_msil"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --byd)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_byd"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --gwm)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_gwm"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --chery)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_chery"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    --jetour)
        CHANGE_DIR="$REPO_ROOT/customers/cpj_jetour"
        SPHINX_DOC_PATH="doc"
        BUILD_DIR=".build"
        ;;
    "")
        # Platform build: use repository-level Sphinx configuration and defaults
        echo "No project flag specified. Running platform documentation build using tools/docs/source."
        ;;
    *)
        echo "Unknown project flag '$1'. Supported: --ppj_fvg4, --isuzu, --nissan, --msil, --byd, --gwm, --chery, --jetour."
        exit 1
        ;;
esac

cd "$CHANGE_DIR" || exit 1

echo "Using Sphinx config path: $SPHINX_DOC_PATH"
echo "Sourcedir: $CHANGE_DIR"
echo "HTML will be built in: $BUILD_DIR"

echo "Starting Sphinx documentation generation process..."
sphinx-build -c "$SPHINX_DOC_PATH" "$CHANGE_DIR" "$BUILD_DIR"
DOCS_EXIT_CODE=$?
if [ $DOCS_EXIT_CODE -ne 0 ]; then
    exit 1
fi

# Ensure build directory exists before setting permissions
if [ -d "$BUILD_DIR" ]; then
    echo "Setting read and write permissions for other users..."
    chmod -R o+rw "$BUILD_DIR"
else
    echo "Build directory not found: $BUILD_DIR"
    exit 1
fi

echo "HTML build path: $BUILD_DIR"
