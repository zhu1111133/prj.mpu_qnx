# Hardware Monitor Sub-module - Detailed Compiler Analysis

**Path:** `system/hw_monitor/`  
**CMakeLists.txt:** `system/hw_monitor/CMakeLists.txt`  
**Build System:** CMake  

## Compiler Configuration

### Platform Definitions
```cmake
# Enable Platform Health Management
add_definitions(-DENABLE_PHM)

# Hardware platform identification  
add_definitions(-DHW_J6)

# QNX platform support
add_definitions(-DQNXVERSION)
add_definitions(-DQNX_VERSION)
```

### Custom Interface Configuration
```cmake
# Windows interface customization (for cross-platform compatibility)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DWIN_INTERFACE_CUSTOM")
```

## Purpose and Functionality

The Hardware Monitor service provides:
- **Temperature monitoring** - CPU, GPU, ambient sensors
- **Voltage monitoring** - Power rail supervision  
- **System health checks** - Hardware fault detection
- **Platform Health Management** - Integration with PHM framework
- **Cross-platform support** - Windows interface abstraction for development

## Build Configuration

### Debug Build
- PHM debugging enabled
- Verbose hardware monitoring
- All sensor interfaces active

### Release Build
- Optimized sensor polling
- Minimal logging overhead
- Production sensor thresholds

## Integration Points
- **PHM Framework** - Reports hardware status to Platform Health Management
- **QNX Services** - Integrates with QNX system services
- **Hardware Abstraction** - Uses J6B-specific hardware interfaces

## Key Findings
- **Hardware-specific:** Tailored for Horizon J6B SoC
- **PHM integration:** Central to platform health monitoring
- **Cross-platform development:** Windows interface abstraction
- **QNX native:** Built specifically for QNX runtime environment
