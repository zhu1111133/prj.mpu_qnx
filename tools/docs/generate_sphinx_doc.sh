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

# Default config and build paths (project documentation under tools/docs)
SPHINX_DOC_PATH="$REPO_ROOT/tools/docs/source"
BUILD_DIR="${BUILD_DIR:-$REPO_ROOT/.build/html}"

case "$1" in
    --ppj_fvg4)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/ppj_fvg4/doc"
        BUILD_DIR="$REPO_ROOT/customers/ppj_fvg4/.build/html"
        ;;
    --isuzu)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_isuzu/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_isuzu/.build/html"
        ;;
    --nissan)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_nissan/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_nissan/.build/html"
        ;;
    --msil)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_msil/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_msil/.build/html"
        ;;
    --byd)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_byd/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_byd/.build/html"
        ;;
    --jetour)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_jetour/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_jetour/.build/html"
        ;;
    --gwm)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_gwm/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_gwm/.build/html"
        ;;
    --chery)
        SPHINX_DOC_PATH="$REPO_ROOT/customers/cpj_chery/doc"
        BUILD_DIR="$REPO_ROOT/customers/cpj_chery/.build/html"
        ;;
    ""|*)
        # default: project-wide docs from tools/docs/source (no change)
        ;;
esac

cd "$REPO_ROOT" || exit 1

if [ ! -d "$SPHINX_DOC_PATH" ]; then
    echo "Sphinx config directory '$SPHINX_DOC_PATH' not found. Falling back to global docs config."
    SPHINX_DOC_PATH="$REPO_ROOT/tools/docs/source"
    BUILD_DIR="$REPO_ROOT/.build/html"
fi

echo "Using Sphinx config path: $SPHINX_DOC_PATH"
echo "HTML will be built in: $BUILD_DIR"

echo "Starting Sphinx documentation generation process..."
sphinx-build -c "$SPHINX_DOC_PATH" "$REPO_ROOT" "$BUILD_DIR"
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
