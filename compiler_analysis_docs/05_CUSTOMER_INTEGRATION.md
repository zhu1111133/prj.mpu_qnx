# Customer Integration Module - PPJ FVG4 Configuration

**Customer:** PPJ FVG4  
**Path:** `customers/ppj_fvg4/`  
**Build Command:** `./build.sh -P ppj_fvg4`  
**Vehicle Type:** D01, Hardware Type: A0  

## Customer-Specific Configuration

### Build Parameters (from buildinfo.txt)
```bash
CUSTOMER=ppj_fvg4
BUILD_TYPE=debug
VEHICLE_TYPE=D01  
HARDWARE_TYPE=A0
BUILD_TIMESTAMP=2025-08-19 13:53:39 UTC
VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER=00.00.00
SYSTEM_SUPPLIER_IDENTIFIER=1ME
```

### Platform Setup Script
**Path:** `customers/ppj_fvg4/scripts/platform_build.sh`  
**Purpose:** Customer-specific build environment initialization  

### Customer Build Integration
```bash
# Customer path setup
export ROOT_CUSTOMER_PATH=$ROOT_CUSTOMERS_PATH/$CUSTOMER

# Platform-specific setup
source $ROOT_CUSTOMER_PATH/scripts/platform_build.sh
platform_setup
```

## Vehicle-Specific Adaptations

### Hardware Configuration
- **SoC Platform:** Horizon J6B  
- **Vehicle Type:** D01 (specific vehicle variant)
- **Hardware Revision:** A0
- **ECU Type:** Domain Controller

### Software Configuration
- **AUTOSAR Version:** Adaptive Platform
- **QNX Version:** SDP 8.0
- **Safety Level:** Production-ready
- **Update Mechanism:** OTA capable

## Build Outputs for PPJ FVG4

### System Images
- **QNX Boot Image**
- **AUTOSAR Runtime Image**  
- **Application Container Images**
- **Update Packages**

### Customer-Specific Components
- **Vehicle-specific drivers**
- **Calibration data**
- **Security certificates**
- **Network configurations**

## Integration Points

### OEM Requirements
- Specific compiler flags for certification
- Custom memory layouts
- Vehicle-specific APIs
- Diagnostic requirements

### Supplier Integration  
- Bosch AUTOSAR components
- Customer-specific services
- Third-party library integration

## Key Findings
- **Customer isolation:** Clean separation of customer-specific code
- **Parameterized builds:** Vehicle and hardware type variants
- **OTA ready:** Built with update capability
- **Production quality:** Debug builds with optimization for development
