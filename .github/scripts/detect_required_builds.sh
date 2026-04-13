#!/bin/bash
# Copyright (C) 2025-2026 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

set -euo pipefail

# ---------------------------------------------------------
# Script: detect_required_builds.sh
# Purpose: Detect which project variants need to be built based on changed files
# Usage: ./detect_required_builds.sh [EVENT_NAME] [BASE_REF]
# ---------------------------------------------------------

# ---------------------------------------------------------
# CONFIGURATION: Define all known variants here
# ---------------------------------------------------------
ALL_VARIANTS="ppj_fvg4,isuzu,msil,nissan,chery,gwm,jetour,byd,platform"

# --- Initialization ---
REQUIRED_BUILDS=""
SKIP_DETECTION="false"

# --- Parse Arguments ---
EVENT_NAME="${1:-}"
BASE_REF="${2:-}"

# --- 1. Determine Event Type & Strategy ---
if [[ "$EVENT_NAME" == "pull_request" ]]; then
    echo "🔀 Pull Request detected. Will calculate diffs against $BASE_REF."
elif [[ "$EVENT_NAME" == "push" ]]; then
    echo "🚀 Push detected. Will calculate diffs against $BASE_REF."
else
    echo "📅 Schedule or Manual trigger detected. Building ALL variants."
    REQUIRED_BUILDS="$ALL_VARIANTS"
    SKIP_DETECTION="true"
fi

# --- 2. Change Detection (Only run if NOT a full build) ---
if [[ "$SKIP_DETECTION" == "false" ]]; then

    # Get list of changed files
    if [ -z "$BASE_REF" ]; then
        CHANGED_FILES=$(git ls-files || true)
    else
        CHANGED_FILES=$(git diff --name-only "$BASE_REF" HEAD || true)
    fi

    # Check for affected variants
    AFFECTED_VARIANTS=()

    if echo "$CHANGED_FILES" | grep -Eq "^customers/ppj_fvg4/"; then
        AFFECTED_VARIANTS+=( "ppj_fvg4" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_isuzu/"; then
        AFFECTED_VARIANTS+=( "isuzu" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_msil/"; then
        AFFECTED_VARIANTS+=( "msil" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_nissan/"; then
        AFFECTED_VARIANTS+=( "nissan" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_chery/"; then
        AFFECTED_VARIANTS+=( "chery" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_gwm/"; then
        AFFECTED_VARIANTS+=( "gwm" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_jetour/"; then
        AFFECTED_VARIANTS+=( "jetour" )
    fi

    if echo "$CHANGED_FILES" | grep -Eq "^customers/cpj_byd/"; then
        AFFECTED_VARIANTS+=( "byd" )
    fi

    # Convert array to comma-separated string
    REQUIRED_BUILDS=$(IFS=,; echo "${AFFECTED_VARIANTS[*]}")

    # Fallback: If no specific variant changes, default to 'ppj_fvg4'
    if [ -z "$REQUIRED_BUILDS" ]; then
        echo "No specific variant changes found. Defaulting to 'ppj_fvg4'."
        REQUIRED_BUILDS="ppj_fvg4"
    fi

    # Always include ppj_fvg4 on PRs to ensure preview hosting works
    if [[ "$EVENT_NAME" == "pull_request" ]]; then
        if [[ "$REQUIRED_BUILDS" != *"ppj_fvg4"* ]]; then
            REQUIRED_BUILDS="${REQUIRED_BUILDS},ppj_fvg4"
        fi
    fi
fi

# --- 3. Output Generation ---
JSON_ARRAY=$(printf '%s\n' ${REQUIRED_BUILDS//,/ } | jq -R . | jq -s -c .)

echo "✅ Determined builds: $REQUIRED_BUILDS"

# Output for GitHub Actions
if [ -n "${GITHUB_OUTPUT:-}" ]; then
    echo "builds=$JSON_ARRAY" >> "$GITHUB_OUTPUT"
fi