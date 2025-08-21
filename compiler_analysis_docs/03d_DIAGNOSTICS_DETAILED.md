# Diagnostic Services - Detailed Compiler Analysis

**Path:** `system/diag/`  
**Build System:** CMake  
**Configuration File:** `system/diag/platform/MDiag/gtest/testing.cmake`

## Module Structure
```
system/diag/
├── platform/        # Platform-specific diagnostic implementations
│   └── MDiag/       # Main diagnostic service
│       └── gtest/   # Unit testing configuration
└── ppj_fvg4/        # Project-specific diagnostic configurations
```

## Compiler Configuration

### Unit Testing Setup
**Configuration File:** `system/diag/platform/MDiag/gtest/testing.cmake`

**Coverage Exclusions:**
```cmake
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/gtest/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/Executable/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/Components/custDiag/*")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/Common/*")
```

**GoogleTest Integration:**
```cmake
set(GTEST ../../../../vrte/unitest/linux_x86/googletest_baremetal/)
```

## Thermal Integration

The diagnostic service includes thermal monitoring capabilities:

**Thermal Client Implementation:**
- **File:** `system/diag/platform/Common/rbCommon/src/DiagThermalClient.cpp`
- **Header:** `system/diag/platform/Common/rbCommon/inc/DiagThermalClient.h`

**AUTOSAR Communication:**
```cpp
#include "com/bosch/wave3/thermal/thermalinfo_proxy.h"
using com::bosch::wave3::thermal::proxy::ThermalInfoProxy;
```

**Thermal API Integration:**
- `getOverheatStatus()` - Retrieve thermal sensor overheat status
- `getFSITemperature()` - Get FSI temperature values
- AUTOSAR Adaptive communication for thermal data

## Build Characteristics

### Testing Framework
- **GoogleTest Integration:** Full unit testing framework
- **Coverage Analysis:** CoverageScanner integration with exclusions
- **Mock Framework:** Integrated mock testing support

### Platform Support
- **Multi-Platform:** Platform-specific and project-specific builds
- **AUTOSAR Integration:** Thermal service communication
- **QNX/Linux Support:** Cross-platform diagnostic capabilities

### Component Architecture
- **Modular Design:** Separate platform and project configurations
- **Service Integration:** Thermal, security, and system service integration
- **Unit Test Coverage:** Comprehensive test coverage with selective exclusions

## Integration Points

**System Services:**
- **Thermal Service:** Temperature monitoring and overheat detection
- **Security Service:** Diagnostic authentication and authorization
- **Hardware Monitor:** Low-level sensor access

**AUTOSAR Adaptive:**
- **Communication Services:** Service-oriented diagnostic communication
- **Thermal Proxy:** Real-time thermal data access
- **Event-driven Architecture:** Asynchronous diagnostic events
