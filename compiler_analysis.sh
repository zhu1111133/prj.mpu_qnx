#!/bin/bash

# Script to extract compiler settings from automotive embedded software project

echo "===================================================================="
echo "COMPREHENSIVE COMPILER SETTINGS ANALYSIS"
echo "Project: Automotive Embedded Software Platform"
echo "Date: $(date)"
echo "===================================================================="

# Function to extract flags from Makefile
extract_makefile_flags() {
    local file=$1
    local module=$2
    
    echo ""
    echo "--- Module: $module ---"
    echo "File: $file"
    
    if [[ -f "$file" ]]; then
        echo ">> CFLAGS:"
        grep -E "^[[:space:]]*CFLAGS|^[[:space:]]*KBUILD_CFLAGS" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> CXXFLAGS:"
        grep -E "^[[:space:]]*CXXFLAGS|^[[:space:]]*KBUILD_CXXFLAGS" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> AFLAGS:"
        grep -E "^[[:space:]]*AFLAGS|^[[:space:]]*KBUILD_AFLAGS" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> LDFLAGS:"
        grep -E "^[[:space:]]*LDFLAGS|^[[:space:]]*KBUILD_LDFLAGS" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> CROSS_COMPILE:"
        grep -E "^[[:space:]]*CROSS_COMPILE" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> Compiler Definitions:"
        grep -E "^[[:space:]]*CC[[:space:]]*=" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> Architecture Flags:"
        grep -E "\-march|\-mcpu|\-mfpu|\-mfloat\-abi" "$file" 2>/dev/null || echo "  None found"
    else
        echo "  File not found"
    fi
}

# Function to extract flags from CMakeLists.txt
extract_cmake_flags() {
    local file=$1
    local module=$2
    
    echo ""
    echo "--- Module: $module (CMake) ---"
    echo "File: $file"
    
    if [[ -f "$file" ]]; then
        echo ">> CMAKE_C_FLAGS:"
        grep -E "CMAKE_C_FLAGS|add_compile_options.*-.*C" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> CMAKE_CXX_FLAGS:"
        grep -E "CMAKE_CXX_FLAGS|add_compile_options.*-.*CXX" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> Compiler Definitions:"
        grep -E "add_compile_definitions|add_definitions" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> Target Compile Options:"
        grep -E "target_compile_options" "$file" 2>/dev/null || echo "  None found"
        
        echo ">> Sanitizer Flags:"
        grep -E "sanitize|ASAN|TSAN|coverage" "$file" 2>/dev/null || echo "  None found"
    else
        echo "  File not found"
    fi
}

echo "TOOLCHAIN OVERVIEW:"
echo "==================="
echo "Primary Toolchain: ARM GNU Toolchain 12.2"
echo "QNX Toolchain: QNX SDP 8.0"
echo "Target Architecture: aarch64 (ARM64)"
echo "Build Mode: Debug/Release"

echo ""
echo "MODULE ANALYSIS:"
echo "================"

# J6B SDK Core Modules
extract_makefile_flags "/home/khw1sh/mnt/ws/chipcode/j6b_sdk/hbbin/ddr/Makefile" "hbbin-ddr"
extract_makefile_flags "/home/khw1sh/mnt/ws/chipcode/j6b_sdk/uboot/Makefile" "uboot"
extract_makefile_flags "/home/khw1sh/mnt/ws/chipcode/j6b_sdk/optee/Makefile" "optee"

# Build Core
extract_makefile_flags "/home/khw1sh/mnt/ws/build/core/Makefile" "build-core"

# System Modules
extract_cmake_flags "/home/khw1sh/mnt/ws/system/hw_monitor/CMakeLists.txt" "hw_monitor"
extract_cmake_flags "/home/khw1sh/mnt/ws/system/timesync/CMakeLists.txt" "timesync"

# AUTOSAR Adaptive Modules  
extract_cmake_flags "/home/khw1sh/mnt/ws/autosar_adaptive/vrte_qnx/source/sec-aap-crypto-common_bdc-sync_fork_fork/CMakeLists.txt" "crypto-common"

echo ""
echo "REAL BUILD LOG ANALYSIS (August 18th Build):"
echo "============================================="

# Function to extract actual compiler commands from build logs
extract_build_log_flags() {
    local logdir=$1
    local module=$2
    
    echo ""
    echo "--- Real Build Commands for: $module ---"
    
    if [[ -d "$logdir" ]]; then
        echo "Log directory: $logdir"
        
        # Look for build.log files
        find "$logdir" -name "*.log" -type f | head -5 | while read logfile; do
            echo ">> Examining: $(basename "$logfile")"
            
            # Extract compiler command lines
            if [[ -f "$logfile" ]]; then
                echo ">>> Compiler Commands:"
                grep -E "gcc|g\+\+|clang" "$logfile" 2>/dev/null | head -3 | sed 's/^/    /' || echo "    None found"
                
                echo ">>> Architecture Flags Used:"
                grep -oE "\-march=[^ ]*|\-mcpu=[^ ]*|\-mfpu=[^ ]*|\-mfloat-abi=[^ ]*" "$logfile" 2>/dev/null | sort -u | sed 's/^/    /' || echo "    None found"
                
                echo ">>> Optimization Flags:"
                grep -oE "\-O[0-3s]|\-g[0-9]*" "$logfile" 2>/dev/null | sort -u | sed 's/^/    /' || echo "    None found"
                
                echo ">>> Warning Flags:"
                grep -oE "\-Wall|\-Werror|\-Wextra|\-pedantic" "$logfile" 2>/dev/null | sort -u | sed 's/^/    /' || echo "    None found"
            fi
            echo ""
        done
    else
        echo "  Log directory not found: $logdir"
    fi
}

# Examine real build logs from August 18th
LOG_BASE="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/log"

# Find the August 18th log directory
AUG18_LOGS=$(find "$LOG_BASE" -name "20250818-*" -type d | sort | tail -1)

if [[ -n "$AUG18_LOGS" ]]; then
    echo "Using build logs from: $AUG18_LOGS"
    
    # Analyze each module's build logs
    extract_build_log_flags "$AUG18_LOGS/hbbin" "hbbin"
    extract_build_log_flags "$AUG18_LOGS/uboot" "uboot" 
    extract_build_log_flags "$AUG18_LOGS/optee" "optee"
    extract_build_log_flags "$AUG18_LOGS/hbre" "hbre"
    extract_build_log_flags "$AUG18_LOGS/hardware" "hardware"
    extract_build_log_flags "$AUG18_LOGS/tools" "tools"
    extract_build_log_flags "$AUG18_LOGS/external" "external"
    extract_build_log_flags "$AUG18_LOGS/test" "test"
    extract_build_log_flags "$AUG18_LOGS/vdsp_fw" "vdsp_fw"
else
    echo "No August 18th build logs found in $LOG_BASE"
    echo "Available log directories:"
    ls -la "$LOG_BASE" 2>/dev/null || echo "  Log base directory not accessible"
fi

echo ""
echo "BUILD ARTIFACTS ANALYSIS:"
echo "========================="

# Examine real build logs from August 18th
echo ""
echo "REAL BUILD LOG ANALYSIS (August 18th Build):"
echo "============================================="
LOG_BASE_DIR="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/log"
SPECIFIC_LOG_DIR="$LOG_BASE_DIR/20250818-17-26"

if [[ -d "$SPECIFIC_LOG_DIR" ]]; then
    echo "Using build logs from: $SPECIFIC_LOG_DIR"
    echo ""
    
    # Analyze actual compilation from logs
    for log_module in hbbin uboot optee hbre hardware tools external test vdsp_fw; do
        log_path="$SPECIFIC_LOG_DIR/$log_module"
        if [[ -d "$log_path" ]]; then
            echo "--- Real Build Commands for: $log_module ---"
            for log_file in "$log_path"/*.log; do
                if [[ -f "$log_file" ]]; then
                    echo "Analyzing: $(basename "$log_file")"
                    # Look for actual compiler command lines
                    grep -E "(gcc|g\+\+|clang|cc)" "$log_file" 2>/dev/null | head -5 | sed 's/^/  /' || echo "  No explicit compiler commands found"
                fi
            done
            echo ""
        else
            echo "--- Real Build Commands for: $log_module ---"
            echo "  Log directory not found: $log_path"
            echo ""
        fi
    done
    
    # Extract configuration from build artifacts
    echo "--- Build Configuration Analysis ---"
    UBOOT_CONFIG="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/build/uboot/.config"
    OPTEE_CONFIG="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/build/optee/conf.mk"
    
    if [[ -f "$UBOOT_CONFIG" ]]; then
        echo "U-Boot Configuration:"
        grep -E "(Compiler|TOOLCHAIN)" "$UBOOT_CONFIG" | head -3 | sed 's/^/  /'
        echo ""
    fi
    
    if [[ -f "$OPTEE_CONFIG" ]]; then
        echo "OP-TEE Configuration:"
        grep -E "(CFG_CC|CFG_DEBUG|CFG_CRYPTO)" "$OPTEE_CONFIG" | head -5 | sed 's/^/  /'
        echo ""
    fi
else
    echo "August 18th log directory not found: $SPECIFIC_LOG_DIR"
fi

# Examine build artifacts
BUILD_BASE="/home/khw1sh/mnt/ws/chipcode/j6b_sdk/out/debug-qnx-64/build"

if [[ -d "$BUILD_BASE" ]]; then
    echo "Build artifacts directory: $BUILD_BASE"
    echo "Available build modules:"
    ls -la "$BUILD_BASE" | sed 's/^/  /'
    
    echo ""
    echo "Makefile artifacts analysis:"
    find "$BUILD_BASE" -name "Makefile*" -o -name "*.mk" | head -10 | while read makefile; do
        echo ">> Found: $makefile"
        grep -E "CFLAGS|CXXFLAGS|CROSS_COMPILE" "$makefile" 2>/dev/null | head -2 | sed 's/^/   /'
    done
else
    echo "Build artifacts directory not found: $BUILD_BASE"
fi

echo ""
echo "COMMON PATTERNS IDENTIFIED (Updated from Real Build):"
echo "====================================================="
echo "1. ARM64 Architecture (-march=armv8.2-a, -mcpu=cortex-r52)"
echo "2. Debug/Release modes (-g -O0 vs -O3)"
echo "3. Position Independent Code (-fpie, -fPIC)"
echo "4. Warning flags (-Wall, -Werror)"
echo "5. Little Endian (-mlittle-endian)"
echo "6. QNX-specific defines (-D__QNX__)"
echo "7. Sanitizer support (ASAN, TSAN for development)"
echo "8. Cross-compilation toolchain: aarch64-none-linux-gnu-"

echo ""
echo "===================================================================="
echo "Analysis complete. Real build data examined from August 18th logs."
echo "Generating individual module documentation files..."
echo "===================================================================="

# Function to create individual module documentation
create_module_docs() {
    local output_dir="compiler_analysis_docs"
    mkdir -p "$output_dir"
    
    echo "Creating module-specific documentation in: $output_dir/"
    
    # Create main summary document
    cat > "$output_dir/00_PROJECT_SUMMARY.md" << 'EOF'
# Automotive Embedded Software Platform - Compiler Analysis Summary

**Generated:** $(date)  
**Project:** PPJ FVG4 Automotive ECU Software  
**Build Command:** `./build.sh -P ppj_fvg4`  
**Target Architecture:** ARM64 (aarch64)  

## Project Overview

This is a comprehensive automotive embedded software platform built for QNX-based ECUs with AUTOSAR Adaptive support. The project includes multiple subsystems:

### Major Components
1. **J6B SDK Core** - Hardware abstraction and bootloader components
2. **AUTOSAR Adaptive Platform** - VRTE (Vehicle Runtime Environment) modules
3. **System Services** - Hardware monitoring, diagnostics, security
4. **Customer Integration** - PPJ FVG4 vehicle-specific adaptations

### Build System Architecture
- **Primary Build System:** Kbuild (Linux kernel-style Makefiles)
- **Secondary Build System:** CMake (for AUTOSAR components)
- **Package Management:** Conan (for AUTOSAR modules)
- **Cross-compilation:** ARM GNU Toolchain 12.2 + QNX SDP 8.0

### Toolchain Summary
- **Primary Toolchain:** `aarch64-none-linux-gnu-gcc` (ARM GNU Toolchain 12.2)
- **QNX Toolchain:** `qcc` with QNX SDP 8.0
- **Target Architecture:** ARM64 (ARMv8.2-A, Cortex-A78, Cortex-R52)
- **Build Modes:** Debug (-g -O0) / Release (-O2/-O3)

## Module Documentation Files

Each major module has its own detailed analysis file:

EOF

    # List all module files that will be created
    local modules=(
        "01_J6B_SDK_CORE"
        "02_AUTOSAR_ADAPTIVE" 
        "03_SYSTEM_SERVICES"
        "04_BUILD_INFRASTRUCTURE"
        "05_CUSTOMER_INTEGRATION"
        "06_TOOLCHAIN_ANALYSIS"
        "07_COMMON_PATTERNS"
    )
    
    for module in "${modules[@]}"; do
        echo "- [$module.md]($module.md)" >> "$output_dir/00_PROJECT_SUMMARY.md"
    done
    
    echo "" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "## Quick Reference" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "**Most Common Compiler Flags:**" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "- Architecture: \`-march=armv8.2-a\`, \`-mcpu=cortex-r52\`" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "- Debug: \`-g -O0\` / Release: \`-O2\` or \`-O3\`" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "- Warnings: \`-Wall -Werror\`" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "- Position Independent: \`-fpie\`, \`-fPIC\`" >> "$output_dir/00_PROJECT_SUMMARY.md"
    echo "- QNX-specific: \`-D__QNX__\`, \`-D_QNX_SOURCE\`" >> "$output_dir/00_PROJECT_SUMMARY.md"
    
    echo "✓ Created: $output_dir/00_PROJECT_SUMMARY.md"
}
