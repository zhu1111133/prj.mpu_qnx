# PHM Contribution Tests

## Testcase Phm_Contribution_Tests_1

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContribTest1`
        - checkpoint `svcp1_se101_phmcontrib_test1` with process `proc_se101`
        - checkpoint `svcp2_se101_phmcontrib_test1` with process `proc_se101`
        - checkpoint `svcp1_se102_phmcontrib_test1` with process `proc_se102`
        - checkpoint `svcp2_se102_phmcontrib_test1` with process `proc_se102`
- SwClusters
    - SwCluster `SwClusterPhmContribTest1`
        - process `proc_se101`
        - process `proc_se102`

### Expected Results

- No error is reported for the above configuration.


## Testcase Phm_Contribution_Tests_2

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContribTest2`
        - checkpoint `svcp1_se201_phmcontrib_test2` with process `proc_se201`
        - checkpoint `svcp2_se201_phmcontrib_test2` with process `proc_se201`
        - checkpoint `svcp1_se202_phmcontrib_test2` with process `proc_se202`
        - checkpoint `svcp2_se202_phmcontrib_test2` with process `proc_se202`
- SwClusters
    - SwCluster `SwCluster1PhmContribTest2`
        - process `proc_se201`
    - SwCluster `SwCluster2PhmContribTest2`
        - process `proc_se202`

### Expected Results

- Error is reported for a configuration which contains multiple software clusters with single phm contribution.


## Testcase Phm_Contribution_Tests_3

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContrib1Test3`
        - checkpoint `svcp1_se301_phmcontrib_test3` with process `proc_se301`
        - checkpoint `svcp2_se301_phmcontrib_test3` with process `proc_se301`
    - PhmContribution `PhmContrib2Test3`
        - checkpoint `svcp1_se302_phmcontrib_test3` with process `proc_se302`
        - checkpoint `svcp2_se302_phmcontrib_test3` with process `proc_se302`
- SwClusters
    - SwCluster `SwCluster1PhmContribTest3`
        - process `proc_se301`
    - SwCluster `SwCluster2PhmContribTest3`
        - process `proc_se302`

### Expected Results

- No error is reported for the above configuration.


## Testcase Phm_Contribution_Tests_4

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContribTest4`
        - checkpoint `svcp1_se401_phmcontrib_test4` with process `proc_se401`
        - checkpoint `svcp2_se401_phmcontrib_test4` with process `proc_se401`
        - checkpoint `svcp1_se402_phmcontrib_test4` with process `proc_se402`
        - checkpoint `svcp2_se402_phmcontrib_test4` with process `proc_se402`
- SwClusters
    - SwCluster `SwClusterPhmContribTest4`
        - process `proc_se401`

### Expected Results

- Error is reported for missing reference of `proc_se402` to any software cluster.


## Testcase Phm_Contribution_Tests_5

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContrib1Test5`
        - checkpoint `svcp1_se501_phmcontrib1_test5` with process `proc_se501`
        - checkpoint `svcp11_se502_phmcontrib1_test5` with process `proc_se502`
        - checkpoint `svcp31_se501_phmcontrib1_test5` with process `proc_se502`
        - checkpoint `svcp33_se501_phmcontrib1_test5` with process `proc_se502`
    - PhmContribution `PhmContrib2Test5`
        - checkpoint `svcp2_se501_phmcontrib2_test5` with process `proc_se501`
        - checkpoint `svcp21_se501_phmcontrib2_test5` with process `proc_se501`
        - checkpoint `svcp32_se501_phmcontrib2_test5` with process `proc_se501`
- Configure cross references from one PhmContribution to another PhmContribution.
- SwClusters
    - SwCluster `SwClusterPhmContribTest5`
        - process `proc_se501`

### Expected Results

- Error is reported for all cross-references among PhmContributions.
    

## Testcase Phm_Contribution_Tests_6

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContrib1Test6`
        - checkpoint `svcp1_se601_phmcontrib1_test6` with process `proc_se601`
        - checkpoint `svcp2_dup_se601_phmcontrib1_test6` with process `proc_se601`
        - checkpoint `svcp21_se601_phmcontrib1_test6` with process `proc_se601`
        - checkpoint `svcp23_se601_phmcontrib1_test6` with process `proc_se601`
    - PhmContribution `PhmContrib2Test6`
        - checkpoint `svcp2_se601_phmcontrib2_test6` with process `proc_se601`
        - checkpoint `svcp21_dup_se601_phmcontrib2_test6` with process `proc_se601`
        - checkpoint `svcp22_se601_phmcontrib2_test6` with process `proc_se601`
        - checkpoint `svcp23_dup_se601_phmcontrib2_test6` with process `proc_se601`
- Duplicate configuration elements if a reference from another PhmContribution is required.
- SwClusters
    - SwCluster `SwClusterPhmContribTest6`
        - process `proc_se601`

### Expected Results

- No error is reported for above configuration.
- Generated configuration files contain wrong data for Local Supervision even though error is not reported by DSL. This 
is documented under known limitations.


## Testcase Phm_Contribution_Tests_7

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContrib1Test7`
        - checkpoint `svcp1_se701_phmcontrib1_test7` with process `proc_se701`
        - checkpoint `svcp2_se701_phmcontrib1_test7` with process `proc_se701`
    - PhmContribution `PhmContrib2Test7`
        - checkpoint `svcp1_se702_phmcontrib2_test7` with process `proc_se702`
        - checkpoint `svcp2_se702_phmcontrib2_test7` with process `proc_se702`
- Cross-reference does not exist among PhmContributions.
- SwClusters
    - SwCluster `SwCluster1PhmContribTest7`
        - process `proc_se701`
        - process `proc_se702`

### Expected Results

- No error is reported for the above configuration.


## Testcase Phm_Contribution_Tests_8

### Actions

- Configure PhmContribution and SwCluster as below and run DSL.

### Configuration

- PhmContributions 
    - PhmContribution `PhmContrib1Test8`
        - checkpoint `svcp1_se801_phmcontrib1_test8` with process `proc_se801`
        - checkpoint `svcp2_se801_phmcontrib1_test8` with process `proc_se801`
- SwClusters
    - SwCluster `SwCluster1PhmContribTest8`
        - process `proc_se802`

### Expected Results

- No error is reported for the above configuration.
- Note: This configuration is skipped as referenced process `proc_se801` in `PhmContrib1Test8` is not configured in the SwCluster `SwCluster1PhmContribTest8`.


