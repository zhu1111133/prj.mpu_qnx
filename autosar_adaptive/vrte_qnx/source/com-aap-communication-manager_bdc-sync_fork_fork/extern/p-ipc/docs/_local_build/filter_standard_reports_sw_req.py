"""
Filter for Standard Reports - Software Requirements

All filter functions must be conform to the sphinx-needs filter function API
https://sphinx-needs.readthedocs.io/en/latest/filter.html#filter-function

© 2023 ETAS GmbH. All rights reserved.
"""

import logging

valid_states = ['new/changed', 'in clarification', 'accepted', 'decomposed', 'implemented', 'verified', 'obsolete', 'rejected']
valid_safety_levels = ['QM', 'ASIL-A', 'ASIL-B', 'ASIL-C', 'ASIL-D']
valid_security_levels = ['True', 'true', 'False', 'false']

def invalid_state(needs, results, **kwargs):
    """
    | Filter rule:
    |    - SoftwareRequirement not in any of the following states:
    |       - new/changed
    |       - in clarification
    |       - accepted
    |       - implemented
    |       - verified
    |       - obsolete
    |       - rejected
    """

    log_prefix = 'SW_REQ INCORRECT STATE:'

    for need in needs:
        if need['type'] == 'sw_req':          
            if need['status'] not in valid_states:
                results.append(need)
                logging.warning('%s %s was added due to incorrect state.', log_prefix, need['id'])

def incorrect_accepted_state(needs, results, **kwargs):
    """
    | Filter rule:
    |    - SoftwareRequirement in state accepted
    |    - AND one of the following conditions is met
    |       - No Child Verification Criteria (Parent Needs Back)
    |       - No Safety Level setting
    |       - No Securityrelevant setting
    """
    # TODO Remove code duplication of incorrect_accepted_state() and incorrect_verified_state_traceability()

    log_prefix = 'SW_REQ INCORRECT ACCEPTED STATE:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_req' and need['status'] == 'accepted':
            is_valid = True

            has_verification_criteria = False
            has_safety_level = False
            has_security_level = False

            for child in need['parent_needs_back']:
                if needs_dict[child]['type'] == 'verify':
                    has_verification_criteria = True

            has_safety_level = any([x == need['safety_level'] for x in valid_safety_levels])
            has_security_level = any([x == need['securityrelevant'] for x in valid_security_levels])
            
            if not has_verification_criteria:
                logging.warning('%s %s was added due to missing verification criteria.', log_prefix, need['id'])
                is_valid = False
            
            if not has_safety_level:
                logging.warning('%s %s was added due to missing/incorrect safety level.', log_prefix, need['id'])
                is_valid = False

            if not has_security_level:
                logging.warning('%s %s was added due to missing/incorrect security level.', log_prefix, need['id'])
                is_valid = False

            if not is_valid:
                results.append(need)

def incorrect_verified_state_traceability(needs, results, **kwargs):
    """
    | Filter rule:
    |    - SoftwareRequirement in state verified
    |    - AND one of the following conditions is met
    |    - No Child Verification Criteria (Parent Needs Back)
    |    - No Safety Level setting
    |    - No Securityrelevant setting
    |    - 'Satisfied By' link(s) to SoftwareComponent(s) or PublicInterface(s):
    |        - missing OR
    |        - linked SoftwareComponent or PublicInterface NOT in state accepted
    |    - 'Tests Back' link(s) to TestSpecification(s):
    |        - missing OR
    |        - linked TestSpecification NOT in state accepted
    """

    log_prefix = 'SW_REQ INCORRECT VERIFIED STATE - TRACEABILITY:'

    needs_dict = {x['id']: x for x in needs}
 
    for need in needs:
        if need['type'] == 'sw_req' and need['status'] == 'verified':
            is_valid = True

            has_verification_criteria = False
            has_safety_level = False
            has_security_level = False
            linked_to_component = False
            has_unfinished_component = False
            linked_to_public_interface = False
            has_unfinished_public_interface = False
            linked_to_test_spec = False
            has_unfinished_test_spec = False
   
            for child in need['parent_needs_back']:
                if needs_dict[child]['type'] == 'verify':
                   has_verification_criteria = True

            has_safety_level = any([x == need['safety_level'] for x in valid_safety_levels])
            has_security_level = any([x == need['securityrelevant'] for x in valid_security_levels])

            for satisfied_by_id in need['satisfied_by']:         
                if needs_dict[satisfied_by_id]['type'] == 'sw_comp':
                    linked_to_component = True
                    if needs_dict[satisfied_by_id]['status'] != 'accepted':
                        has_unfinished_component = True
                        logging.warning('%s %s was added due to software component %s not in state accepted.',
                                        log_prefix, need['id'], needs_dict[satisfied_by_id]['id'])

                if needs_dict[satisfied_by_id]['type'] == 'pub_if':
                    linked_to_public_interface = True
                    if needs_dict[satisfied_by_id]['status'] != 'accepted':
                        has_unfinished_public_interface = True
                        logging.warning('%s %s was added due to public interface %s not in state accepted.',
                                        log_prefix, need['id'], needs_dict[satisfied_by_id]['id'])
                        
            for test_spec_id in need['tests_back']:
                if needs_dict[test_spec_id]['type'] == 'test_spec':
                    linked_to_test_spec = True
                    if needs_dict[test_spec_id]['status'] != 'accepted':
                        has_unfinished_test_spec = True
                        logging.warning('%s %s was added due to test specification %s not in state accepted.',
                                        log_prefix, need['id'], needs_dict[satisfied_by_id]['id'])

            if not has_verification_criteria:
                logging.warning('%s %s was added due to missing verification criteria.', log_prefix, need['id'])
                is_valid = False
            
            if not has_safety_level:
                logging.warning('%s %s was added due to missing/incorrect safety level.', log_prefix, need['id'])
                is_valid = False

            if not has_security_level:
                logging.warning('%s %s was added due to missing/incorrect security level.', log_prefix, need['id'])
                is_valid = False

            if not (linked_to_component or linked_to_public_interface):
                logging.warning('%s %s was added due to missing satisfied_by-link to either software component(s) or public '
                                'interface(s).', log_prefix, need['id'])
                is_valid = False
            
            if not linked_to_test_spec:
                logging.warning('%s %s was added due to missing tests-link from test specification(s).', log_prefix, need['id'])
                is_valid = False

            if has_unfinished_component or has_unfinished_public_interface or has_unfinished_test_spec:
                is_valid = False

            if not is_valid:
                results.append(need)

def incorrect_verified_state_testing(needs, results, **kwargs):
    """
    | Filter rule:
    |    - SoftwareRequirement in state verified
    |    - AND one of the following conditions is met
    |       - No 'Result Of Back' link(s) for linked TestSpecification(s) in state accepted
    |       - No passed 'Result' for linked TestSpecification(s) in state accepted
    """

    log_prefix = 'SW_REQ INCORRECT VERIFIED STATE - TESTING:'

    needs_dict = {x['id']: x for x in needs}

    for need in needs:
        if need['type'] == 'sw_req' and need['status'] == 'verified':

            linked_test_result = True
            has_failing_test = False

            for test_spec_id in need['tests_back']:
                if needs_dict[test_spec_id]['type'] == 'test_spec' and needs_dict[test_spec_id]['status'] == 'accepted':
                    if not needs_dict[test_spec_id]['result_of_back']:
                        linked_test_result = False
                        logging.warning('%s %s was added due to missing test result for test specification %s.', 
                                        log_prefix, need['id'], needs_dict[test_spec_id]['id'])

                    for test_result_id in needs_dict[test_spec_id]['result_of_back']:
                        if needs_dict[test_result_id]['result'] != 'passed':
                            has_failing_test = True
                            logging.warning('%s %s was added due to test result of test specification %s not status passed.', 
                                        log_prefix, need['id'], needs_dict[test_result_id]['id'])
                            results.append(needs_dict[test_result_id])
            
            if not linked_test_result or has_failing_test:
                results.append(need)

def incorrect_rejected_obsolete_state(needs, results, **kwargs):
    """
    | Filter rule:
    |    - SoftwareRequirement in state rejected or obsolete
    |    - No Reject Reason
    """

    log_prefix = 'SW_REQ INCORRECT REJECTED OBSOLETE STATE:'

    for need in needs:
        if need['type'] == 'sw_req' and (need['status'] == 'rejected' or need['status'] == 'obsolete'):
            if need['reject_reason'] == '':
                logging.warning('%s %s was added due to missing reject_reason.', log_prefix, need['id'])
                results.append(need)
