"""
Filter for Standard Reports - Software Architecture

All filter functions must be conform to the sphinx-needs filter function API
https://sphinx-needs.readthedocs.io/en/latest/filter.html#filter-function

© 2023 ETAS GmbH. All rights reserved.
"""

import logging

# TODO remove duplicates for valid attributes
valid_safety_levels = ['QM', 'ASIL-A', 'ASIL-B', 'ASIL-C', 'ASIL-D']

def incomplete_package(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Build Package in state accepted or verified
    |    - AND one of the following conditions is met
    |       - No 'Includes' link(s) to Software Binary
    """

    log_prefix = 'PACKAGE INCOMPLETE:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'package' and need['status'] in ['accepted', 'verified']:
            includes_sw_binary = False
            for includes_id in need['includes']:
                if needs_dict[includes_id]['type'] == 'sw_bin':
                    includes_sw_binary = True

            if not includes_sw_binary:
                results.append(need)
                logging.warning('%s %s was added due missing includes-link(s) to software binary(s).', log_prefix, need['id'])

def incomplete_sw_bin_traceability(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Software Binary in state accepted or verified
    |    - AND one of the following conditions is met
    |       - No direct or indirect 'Includes Back' link to BuildPackage in state accepted or verified
    |       - No Safety Level setting
    |       - 'Includes' link(s) to SoftwareComponent(s):
    |          - missing OR
    |          - linked to SoftwareComponent NOT in state accepted or verified
    |       - 'Tests Back' link(s) to Binary Test Specification(s) (TS_BINARY_<> or TS_BT_<>):
    |          - missing OR
    |          - linked Binary Test Specification NOT in state accepted
    """

    log_prefix = 'SW_BIN INCORRECT ACCEPTED STATE - TRACEABILITY:'
    
    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_bin' and need['status'] in ['accepted', 'verified']:
            is_valid = True

            included_by_package = False
            has_safety_level = False
            includes_component = False
            includes_unfinished_component = False
            has_binary_test_spec = False
            has_unfinished_binary_test_spec = False

            
            search_package = True
            search_depth = 0
            sw_bin_need = need
            
            while search_package and search_depth < 5:
                search_package = False
                for includes_back_id in sw_bin_need['includes_back']:
                    if needs_dict[includes_back_id]['type'] == 'package' and needs_dict[includes_back_id]['status'] in ['accepted', 'verified']:
                        included_by_package = True
                        break
                    if needs_dict[includes_back_id]['type'] == 'sw_bin' and needs_dict[includes_back_id]['status'] in ['accepted', 'verified']:
                        # Expectation is that there is only one sw_bin is linked as 'includes_back'
                        # Therefore we do not search if there is a 2nd linked sw_bin
                        # All sw_bin are checked to have an direct or indirect 'includes_back' link to package  
                        sw_bin_need = needs_dict[includes_back_id]
                        search_depth = search_depth + 1
                        search_package = True
                        break

            has_safety_level = any([x == need['safety_level'] for x in valid_safety_levels])
            for includes_id in need['includes']:
                if needs_dict[includes_id]['type'] == 'sw_comp':
                    includes_component = True
                if needs_dict[includes_id]['status'] != 'accepted':
                    includes_unfinished_component = True
                    logging.warning('%s %s was added due to software component %s not in status accepted.',
                                    log_prefix, need['id'], needs_dict[includes_id]['id'])

            for tests_back_id in need['tests_back']:
                if 'TS_BINARY' in tests_back_id or 'TS_BT' in tests_back_id: 
                    if needs_dict[tests_back_id]['type'] == 'test_spec':
                        has_binary_test_spec = True
                        if needs_dict[tests_back_id]['status'] != 'accepted':
                            has_unfinished_binary_test_spec = True
                            logging.warning('%s %s was added due to test specification %s not in status accepted.',
                                    log_prefix, need['id'], needs_dict[tests_back_id]['id'])
            
            if not included_by_package:
                logging.warning('%s %s was added due missing direct or indirect includes-link from package.', log_prefix, need['id'])
                is_valid = False
            
            if not has_safety_level:
                logging.warning('%s %s was added due to missing/incorrect safety level.', log_prefix, need['id'])
                is_valid = False
                
            if not includes_component:
                logging.warning('%s %s was added due to missing includes-link(s) to software component(s).',
                                log_prefix, need['id'])
                is_valid = False

            if not has_binary_test_spec:
                logging.warning('%s %s was added due to missing tests-link(s) from test specification(s) (TS_BINARY, TS_BT).',
                                log_prefix, need['id'])
                is_valid = False

            if includes_unfinished_component or has_unfinished_binary_test_spec:
                is_valid = False
            
            if not is_valid:
                results.append(need)

def incomplete_sw_bin_testing(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Software Binary in state accepted or verified (in future only verified)
    |    - AND one of the following conditions is met
    |       - No 'Result Of Back' link(s) for linked Binary Test TestSpecification(s) (TS_BINARY_<> or TS_BT_<>) in state accepted
    |       - No passed 'Result' for linked Binary Test TestSpecification(s) (TS_BINARY_<> or TS_BT_<>) in state accepted
    """

    log_prefix = 'SW_BIN INCORRECT ACCEPTED STATE - TESTING:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_bin' and need['status'] in ['accepted', 'verified']:
            has_missing_test_result = False
            has_failing_test_result = False

            for tests_back_id in need['tests_back']:
                if 'TS_BINARY' in tests_back_id or 'TS_BT' in tests_back_id: 
                    if needs_dict[tests_back_id]['type'] == 'test_spec' and needs_dict[tests_back_id]['status'] == 'accepted':
                        if not needs_dict[tests_back_id]['result_of_back']:
                            has_missing_test_result = True
                            logging.warning('%s %s was added due missing result for test specification %s.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])

                        for test_result_id in needs_dict[tests_back_id]['result_of_back']:
                            if needs_dict[test_result_id]['result'] != 'passed':
                                has_failing_test_result = True
                                logging.warning('%s %s was added due result of test specification %s not status passed.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                                results.append(needs_dict[test_result_id])

            if has_missing_test_result or has_failing_test_result:
                results.append(need)

def incomplete_public_interface_traceability(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Public Interface in state accepted or verified
    |    - AND one of the following conditions is met
    |       - No 'Includes Back' link to Software Binary in state accepted or verified
    |       - No 'Realized By' link(s) to SoftwareComponent(s) in state accepted or verified
    |       - No 'Satisfied By Back' link(s) to Requirement(s)
    |       - 'Tests Back' link(s) to Test Specification(s):
    |          - missing OR
    |          - linked Test Specification NOT in state accepted
    """

    log_prefix = 'PUB_IF INCOMPLETE - TRACEABILITY:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'pub_if' and need['status'] in ['accepted', 'verified']:
            is_valid = True

            included_by_binary = False
            realized_by_component = False
            satisfies_requirement = False
            has_test_spec = False
            has_unfinished_test_spec = False

            for includes_back_id in need['includes_back']:
                if needs_dict[includes_back_id]['type'] == 'sw_bin' and needs_dict[includes_back_id]['status'] in ['accepted', 'verified']:
                    included_by_binary = True
            for realized_by_id in need['realized_by']:
                if needs_dict[realized_by_id]['type'] == 'sw_comp' and needs_dict[realized_by_id]['status'] in ['accepted', 'verified']:
                    realized_by_component = True
            for satisfied_by_back_id in need['satisfied_by_back']:
                if needs_dict[satisfied_by_back_id]['type'] == 'sw_req':
                    satisfies_requirement = True
            for tests_back_id in need['tests_back']:
                if needs_dict[tests_back_id]['type'] == 'test_spec':
                    has_test_spec = True
                    if needs_dict[tests_back_id]['status'] != 'accepted':
                        has_unfinished_test_spec = True
                        logging.warning('%s %s was added due to test specification %s not in status accepted.',
                                        log_prefix, need['id'], needs_dict[tests_back_id]['id'])

            if not included_by_binary:
                logging.warning('%s %s was added due to missing includes-link from binary(s).', log_prefix, need['id'])
                is_valid = False

            if not realized_by_component:
                logging.warning('%s %s was added due to missing realized_by-link to software component(s).',
                                log_prefix, need['id'])
                is_valid = False

            if not satisfies_requirement:
                logging.warning('%s %s was added due to missing satisfied_by-link from requirement(s).',
                                log_prefix, need['id'])
                is_valid = False

            if not has_test_spec:
                logging.warning('%s %s was added due to missing tests-link from test specification(s).',
                                log_prefix, need['id'])
                is_valid = False

            if has_unfinished_test_spec:
                is_valid = False

            if not is_valid:
                results.append(need)

def incomplete_public_interface_testing(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Public Interface in state accepted or verified (in future only verified)
    |    - AND one of the following conditions is met
    |       - No 'Tests Back' link(s) for linked TestSpecification(s) in state accepted
    |       - No passed 'Result' for linked TestSpecification(s) in state accepted
    """

    log_prefix = 'PUB_IF INCOMPLETE - TESTING:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'pub_if' and need['status'] in ['accepted', 'verified']:
            has_linked_test_result = True
            has_failing_test = False

            for tests_back_id in need['tests_back']:
                if needs_dict[tests_back_id]['type'] == 'test_spec' and needs_dict[tests_back_id]['status'] == 'accepted':
                    if not needs_dict[tests_back_id]['result_of_back']:
                        has_linked_test_result = False
                        logging.warning('%s %s was added due to missing result for test specification %s.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                for test_result_id in needs_dict[tests_back_id]['result_of_back']:
                    if needs_dict[test_result_id]['result'] != 'passed':
                        has_failing_test = True
                        logging.warning('%s %s was added due to result of test specification %s not status passed.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                        results.append(needs_dict[test_result_id])

            if not has_linked_test_result or has_failing_test:
                results.append(need)

def incomplete_sw_comp_traceability(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Software Component in state accepted or verified
    |    - AND one of the following conditions is met
    |       - No 'Includes Back' link to Software Binary in state accepted or verified
    |       - No 'Relates To Back' link(s) to DesignDecision(s) in state accepted or verified
    |       - 'Tests Back' link(s) to Component Test Specification(s) (TS_COMPONENT_<> or TS_SCT_<> or TS_CT_<>):
    |          - missing OR
    |          - linked Component Test Specification NOT in state accepted
    """

    log_prefix = 'SW_COMP INCOMPLETE - TRACEABILITY:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_comp' and need['status'] in ['accepted', 'verified']:
            is_valid = True

            included_by_binary = False
            relates_back_to_design_decision = False
            has_component_test_spec = False
            has_unfinished_component_test_spec = False

            for includes_back_id in need['includes_back']:
                if needs_dict[includes_back_id]['type'] == 'sw_bin' and needs_dict[includes_back_id]['status'] in ['accepted', 'verified']:
                    included_by_binary = True
            for relates_to_back_id in need['relates_to_back']:
                if needs_dict[relates_to_back_id]['type'] == 'des_dec' and needs_dict[relates_to_back_id]['status'] in ['accepted', 'verified']:
                    relates_back_to_design_decision = True
            for tests_back_id in need['tests_back']:
                if 'TS_COMPONENT' in tests_back_id or 'TS_SCT' in tests_back_id or 'TS_CT' in tests_back_id:
                    if needs_dict[tests_back_id]['type'] == 'test_spec':
                        has_component_test_spec = True
                        if needs_dict[tests_back_id]['status'] != 'accepted':
                            has_unfinished_component_test_spec = True
                            logging.warning('%s %s was added due to test specification %s not in status accepted.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])

            if not included_by_binary:
                logging.warning('%s %s was added due to missing includes-link from binary(s) in state accepted.',
                                 log_prefix, need['id'])
                is_valid = False

            if not relates_back_to_design_decision:
                logging.warning('%s %s was added due to missing relates_to-link from design decision(s) '
                                'in state accepted.', log_prefix, need['id'])
                is_valid = False

            if not has_component_test_spec:
                logging.warning('%s %s was added due to missing tests-link from test specification(s) '
                                '(TS_COMPONENT, TS_SCT, TS_CT).', log_prefix, need['id'])
                is_valid = False
            
            if has_unfinished_component_test_spec:
                is_valid = False

            if not is_valid:
                results.append(need)

def incomplete_sw_comp_testing(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Software Component in state accepted or verified (in future only verified)
    |    - AND one of the following conditions is met
    |       - No 'Result Of Back' link(s) for linked Component Test TestSpecification(s) (TS_COMPONENT_<> or TS_SCT_<> or TS_CT_<>) in state accepted
    |       - No passed 'Result' for linked Component Test TestSpecification(s) (TS_COMPONENT_<> or TS_SCT_<> or TS_CT_<>) in state accepted
    """

    log_prefix = 'SW_COMP INCOMPLETE - TESTING:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_comp' and need['status'] in ['accepted', 'verified']:
            is_valid = True

            has_linked_test_result = True
            has_failing_test = False

            for tests_back_id in need['tests_back']:
                if 'TS_COMPONENT' in tests_back_id or 'TS_SCT' in tests_back_id or 'TS_CT' in tests_back_id: 
                    if needs_dict[tests_back_id]['type'] == 'test_spec' and needs_dict[tests_back_id]['status'] == 'accepted':
                        if not needs_dict[tests_back_id]['result_of_back']:
                            has_linked_test_result = False
                        for test_result_id in needs_dict[tests_back_id]['result_of_back']:
                            if needs_dict[test_result_id]['result'] != 'passed':
                                has_failing_test = True
                                logging.warning('%s %s was added due result of test specification %s not status passed.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                                results.append(needs_dict[test_result_id])

            if not has_linked_test_result:
                logging.warning('%s %s was added due to missing tests-link from test specification '
                                '(TS_COMPONENT, TS_SCT, TS_CT).', log_prefix, need['id'])
                is_valid = False

            if has_failing_test:
                is_valid = False

            if not is_valid:
                results.append(need)

def incomplete_des_dec_traceability(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Design Decision in state accepted or verified
    |    - AND one of the following conditions is met
    |       - No 'Relates To' link(s) to SoftwareComponent(s)
    """

    log_prefix = 'DES_DEC INCOMPLETE - TRACEABILITY:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'des_dec' and need['status'] in ['accepted', 'verified']:
            relates_to_component = False

            for relates_to_id in need['relates_to']:
                if needs_dict[relates_to_id]['type'] == 'sw_comp':
                    relates_to_component = True

            if not relates_to_component:
                logging.warning('%s %s was added due to missing relates_to-link to software component(s).',
                                log_prefix, need['id'])
                results.append(need)

def incomplete_des_dec_testing(needs, results, **kwargs):
    """
    | Filter rule:
    |    - Design Decision in state accepted or verified (in future only verified)
    |    - AND one of the following conditions is met
    |       - No 'Tests Back' link(s) for linked TestSpecification(s) in state accepted
    |       - No passed 'Result' for linked TestSpecification(s) in state accepted
    """

    log_prefix = 'DES_DEC INCOMPLETE - TESTING:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'des_dec' and need['status'] in ['accepted', 'verified']:
            has_linked_test_result = True
            has_failing_test = False

            for tests_back_id in need['tests_back']:
                if needs_dict[tests_back_id]['type'] == 'test_spec' and needs_dict[tests_back_id]['status'] == 'accepted':
                    if not needs_dict[tests_back_id]['result_of_back']:
                        has_linked_test_result = False
                        logging.warning('%s %s was added due to missing result for test specification %s.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                for test_result_id in needs_dict[tests_back_id]['result_of_back']:
                    if needs_dict[test_result_id]['result'] != 'passed':
                        has_failing_test = True
                        logging.warning('%s %s was added due to result of test specification %s not status passed.',
                                            log_prefix, need['id'], needs_dict[tests_back_id]['id'])
                        results.append(needs_dict[test_result_id])

            if not has_linked_test_result or has_failing_test:
                results.append(need)
