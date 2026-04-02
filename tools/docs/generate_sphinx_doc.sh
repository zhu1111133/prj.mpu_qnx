#!/bin/bash

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

git config --global --add safe.directory /workspaces

REPO_ROOT=$(git rev-parse --show-toplevel)
if [ -z $REPO_ROOT ]; then
    REPO_ROOT=$PWD
fi

if [ -z "$BUILD_DIR" ]; then
    BUILD_DIR="$REPO_ROOT/.build"
fi

SPHINX_DOC_PATH=$REPO_ROOT/tools/docs

echo "Changing directory to $SPHINX_DOC_PATH"
cd $SPHINX_DOC_PATH

echo "Invoking doc gen script."
SPHINX_DOC_PATH=$REPO_ROOT/tools/docs/source

echo "Starting Sphinx documentation generation process..."
cd $REPO_ROOT
sphinx-build -c $SPHINX_DOC_PATH . $BUILD_DIR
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
