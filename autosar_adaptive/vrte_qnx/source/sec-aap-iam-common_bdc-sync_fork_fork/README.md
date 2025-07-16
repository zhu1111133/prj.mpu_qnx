# Mockups for Identity and Access Management

---

## Dependencies of IAM as mockups

Policy Decision Point (PDP)

Ecu Configuration (ECUCFG)

--

## Usage

```
find_package(iam 0.0.0 QUIET REQUIRED)
IF(IAM_FOUND) 
    set(vrte_com_iam ON)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Dvrte_com_iam")
    MESSAGE( STATUS "IAM found!")
ELSE(IAM_FOUND) 
	 MESSAGE( STATUS "IAM not found!")
ENDIF(IAM_FOUND)
```

```
include_directories(${IAM_INCLUDE_DIRS})
link_directories(${IAM_LIBRARY_DIRS})
link_libraries(${IAM_LIBRARIES})
```
