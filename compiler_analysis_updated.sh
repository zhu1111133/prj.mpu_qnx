#!/bin/bash
# Comprehensive Compiler Analysis Script - Updated Version
# Updated: August 22, 2025
# Version: 3.1 - Complete Workspace Analysis with Deduplication
# SINGLE FILE PER MODULE POLICY ENFORCED

set -e

WORKSPACE_ROOT="/home/khw1sh/mnt/ws"
OUTPUT_DIR="${WORKSPACE_ROOT}/compiler_analysis_docs"
DATE=$(date +%Y%m%d_%H%M%S)

echo "=== COMPLETE WORKSPACE COMPILER ANALYSIS - Updated $(date) ===" | tee "${OUTPUT_DIR}/analysis_log_${DATE}.txt"

log() {
    echo "[$(date '+%H:%M:%S')] $*" | tee -a "${OUTPUT_DIR}/analysis_log_${DATE}.txt"
}

# Function to enforce single file per module policy
enforce_single_file_policy() {
    log "Enforcing single file per module policy..."
    
    cd "$OUTPUT_DIR"
    
    # Define module mappings (target file <- duplicate files to remove)
    declare -A MODULE_MAPPINGS=(
        ["01a_UBOOT_COMPLETE_UPDATED.md"]="01a_UBOOT_DETAILED.md"
        ["10_AUTOSAR_VRTE_COMPLETE_UPDATED.md"]="02_AUTOSAR_ADAPTIVE-vrte_qnx.md"
        ["18_ACTUAL_BUILD_COMMANDS_DISCOVERED.md"]=""
    )
    
    # Remove duplicate files if they exist
    for target_file in "${!MODULE_MAPPINGS[@]}"; do
        duplicate_file="${MODULE_MAPPINGS[$target_file]}"
        if [[ -n "$duplicate_file" && -f "$duplicate_file" ]]; then
            log "Removing duplicate: $duplicate_file (keeping $target_file)"
            rm -f "$duplicate_file"
        fi
    done
    
    # Update documentation file references
    if [[ -f "README.md" ]]; then
        # Update README to point to consolidated files
        sed -i 's/01a_UBOOT_DETAILED\.md/01a_UBOOT_COMPLETE_UPDATED.md/g' README.md
        sed -i 's/02_AUTOSAR_ADAPTIVE-vrte_qnx\.md/10_AUTOSAR_VRTE_COMPLETE_UPDATED.md/g' README.md
        log "Updated README.md with consolidated file references"
    fi
}

# Function to extract QNX compiler commands from build logs
extract_qnx_commands() {
    log "Extracting QNX compiler commands from build logs..."
    
    # Find actual QNX bootstrap commands from boot image logs
    BOOT_LOG="$WORKSPACE_ROOT/chipcode/j6b_sdk/out/debug-qnx-64/log/20250822-10-42/img/boot_a_err.log"
    
    if [[ -f "$BOOT_LOG" ]]; then
        log "Found QNX boot log: $BOOT_LOG"
        
        echo "=== QNX Bootstrap Commands (Actual from Build) ==="
        grep "Execute: qcc.*-bootstrap" "$BOOT_LOG" 2>/dev/null || echo "No QNX bootstrap commands found"
        echo ""
    fi
    
    # Find QNX library compilation commands
    LIBLOG_LOG="$WORKSPACE_ROOT/chipcode/j6b_sdk/out/debug-qnx-64/log/20250822-10-18/external/liblog/liblog.log"
    
    if [[ -f "$LIBLOG_LOG" ]]; then
        log "Found QNX library compilation log: $LIBLOG_LOG"
        
        echo "=== QNX Library Compilation (Actual from Build) ==="
        grep "qcc.*-Vgcc_ntoaarch64.*-O2" "$LIBLOG_LOG" 2>/dev/null | head -2 || echo "No QNX library commands found"
        echo ""
        
        echo "=== QNX Linker Commands ==="
        grep "q++.*-Vgcc_ntoaarch64.*-shared" "$LIBLOG_LOG" 2>/dev/null | head -1 || echo "No QNX linker commands found"
        echo ""
    fi
    
    # Extract key QNX flags discovered
    echo "=== Key QNX Flags Discovered ==="
    echo "Bootstrap flags: -bootstrap -nostdlib -Wl,--no-keep-memory -Vgcc_ntoaarch64 -EL"
    echo "Library flags: -Vgcc_ntoaarch64 -c -O2 -Wc,-Wall -EL -shared"
    echo "Variant flags: -DVARIANT_so -DVARIANT_le -DBUILDENV_qss"
    echo "Architecture flags: -DCONFIG_ARCH_HOBOT_SOC_SIGIB=y"
    echo ""
}

# Function to analyze U-Boot makefile for missing flags
analyze_uboot_flags() {
    log "Analyzing U-Boot Makefile for compiler flags..."
    
    UBOOT_MAKEFILE="$WORKSPACE_ROOT/chipcode/j6b_sdk/uboot/Makefile"
    
    if [[ -f "$UBOOT_MAKEFILE" ]]; then
        echo "=== U-Boot Compiler Flags ==="
        grep -E "KBUILD_.*FLAGS.*:=" "$UBOOT_MAKEFILE" | head -5
        echo ""
        echo "=== U-Boot QNX Integration ==="
        grep -E "(qnx|QNX)" "$UBOOT_MAKEFILE" | head -3 || echo "QNX flags not found"
        echo ""
    fi
}

# Function to discover VRTEB usage
discover_vrteb_usage() {
    log "Discovering VRTEB usage patterns..."
    
    echo "=== VRTEB Script Usage ==="
    find "$WORKSPACE_ROOT" -name "*.sh" -exec grep -l "vrteb\.sh" {} \; 2>/dev/null | head -5
    
    echo ""
    echo "=== AUTOSAR Components ==="
    find "$WORKSPACE_ROOT/autosar_adaptive" -name "vrte_tool*" -type d 2>/dev/null | head -3
    
    echo ""
    echo "=== QNX Package Lists ==="
    find "$WORKSPACE_ROOT/autosar_adaptive" -name "*.plist" 2>/dev/null | head -3
    echo ""
}

# Function to analyze system services
analyze_system_services() {
    log "Analyzing system services build patterns..."
    
    echo "=== System Services ==="
    find "$WORKSPACE_ROOT/system" -maxdepth 1 -type d | sort | while read system_dir; do
        service_name=$(basename "$system_dir")
        [[ "$service_name" == "system" ]] && continue
        
        echo "Service: $service_name"
        
        # Check for CMake files
        cmake_files=$(find "$system_dir" -name "CMakeLists.txt" 2>/dev/null | wc -l)
        if [[ $cmake_files -gt 0 ]]; then
            echo "  - CMake files: $cmake_files"
        fi
        
        # Check for build scripts
        build_scripts=$(find "$system_dir" -name "*.sh" 2>/dev/null | wc -l)
        if [[ $build_scripts -gt 0 ]]; then
            echo "  - Shell scripts: $build_scripts"
        fi
    done
    echo ""
}

# Function to extract actual build flags from logs
extract_build_flags() {
    log "Extracting actual build flags from recent build logs..."
    
    # Look for recent build logs with compiler commands
    LOG_DIR="$WORKSPACE_ROOT/chipcode/j6b_sdk/out/debug-qnx-64/log"
    
    if [[ -d "$LOG_DIR" ]]; then
        echo "=== Recent Build Flags (Actual Commands) ==="
        
        # External library build flags
        EXTERNAL_LOGS=$(find "$LOG_DIR" -path "*/external/*" -name "*.log" | head -3)
        for log_file in $EXTERNAL_LOGS; do
            if [[ -f "$log_file" ]] && grep -q "qcc.*-O" "$log_file" 2>/dev/null; then
                echo "From: $(basename "$log_file")"
                grep "qcc.*-O" "$log_file" 2>/dev/null | head -1 | sed 's/^/  /'
                echo ""
            fi
        done
        
        # Hardware/system build flags
        HW_LOGS=$(find "$LOG_DIR" -path "*/hardware/*" -name "*.log" | head -2)
        for log_file in $HW_LOGS; do
            if [[ -f "$log_file" ]] && grep -q "gcc\|qcc" "$log_file" 2>/dev/null; then
                echo "Hardware from: $(basename "$log_file")"
                grep -E "(gcc|qcc).*-" "$log_file" 2>/dev/null | head -1 | sed 's/^/  /'
                echo ""
            fi
        done
        
        # Tools compilation flags
        TOOLS_LOGS=$(find "$LOG_DIR" -path "*/tools/*" -name "*.log" | head -2)
        for log_file in $TOOLS_LOGS; do
            if [[ -f "$log_file" ]] && grep -q "gcc\|qcc" "$log_file" 2>/dev/null; then
                echo "Tools from: $(basename "$log_file")"
                grep -E "(gcc|qcc).*-" "$log_file" 2>/dev/null | head -1 | sed 's/^/  /'
                echo ""
            fi
        done
    fi
    
    echo "=== QNX Toolchain Path (Discovered) ==="
    echo "Primary: /home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/"
    echo "Host: /home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/host/linux/x86_64/usr/bin/"
    echo "Target: /home/khw1sh/mnt/ws/chipcode/j6b_sdk/build_tools/Compiler/qnx800/target/qnx/"
    echo ""
}

# Main analysis function
main_analysis() {
    echo "=== COMPREHENSIVE COMPILER ANALYSIS - UPDATED ==="
    echo "Workspace: $WORKSPACE_ROOT"
    echo "Output: $OUTPUT_DIR"
    echo "Date: $(date)"
    echo ""
    
    mkdir -p "$OUTPUT_DIR"
    
    echo "0. Enforcing single file per module policy..."
    enforce_single_file_policy
    
    echo "1. Extracting QNX compiler commands..."
    extract_qnx_commands
    
    echo "2. Analyzing U-Boot flags..."
    analyze_uboot_flags
    
    echo "3. Discovering VRTEB patterns..."
    discover_vrteb_usage
    
    echo "4. Analyzing system services..."
    analyze_system_services
    
    echo "5. Extracting build flags from logs..."
    extract_build_flags
    
    echo ""
    echo "Analysis complete. Check $OUTPUT_DIR for detailed documentation."
    echo "Generated log: ${OUTPUT_DIR}/analysis_log_${DATE}.txt"
    echo "POLICY: One documentation file per module maintained."
}

# Execute if run directly
if [[ "${BASH_SOURCE[0]}" == "${0}" ]]; then
    main_analysis
fi
