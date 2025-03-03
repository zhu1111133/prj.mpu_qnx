"""
Explanation of the differentiated categories of test specifications wrt. test method usage:

1. No Test method is used

`test_spec` element was not tagged with `test_<Test Method>` or  `no_test_<Test Method>` for any test method that is required for the test level.
See :func:`reports_filter.is_test_methods_none`

2. Not all required test methods used, but some

`test_spec` element was tagged with some `test_<Test Method>` or  `no_test_<Test Method>` tags, but not for all required test methods that are required for the test level.
See :func:`reports_filter.is_test_methods_incomplete`

3. All required test methods used

`test_spec` element was tagged with `test_<Test Method>` or  `no_test_<Test Method>` tags for all required test methods for the test level.
See :func:`reports_filter.is_test_methods_complete`

"""
def filter_missing_ut_requirements(needs, results, **kwargs):
    """
    List all requirements that are tagged to be tested in UT with req-based test method, 
    but UT test_spec element was not tagged with this requirement and does not formerly verify this requirement.

    Params:
        :param needs: All need elements
        :param results: The result list (containing the list of filtered requirements)
        :param kwargs: Unused
    """
    requirements = filter(is_req, needs)
    requirements_for_ut = list(filter(req_tagged_for_ut, requirements))

    test_specs = filter(is_test_spec, needs)
    ut_test_specs = list(filter(test_level_filter["ut"], test_specs))

    for req in requirements_for_ut:
        ut_tags = get_req_ut_tags(req)
        ut_specs = [spec for spec in ut_test_specs if test_spec_considered_req(spec, req)]
        # Requirement was not considered in all tagged unit tests
        if len(ut_specs) < len(ut_tags):
            results.append(req)
            continue
        # Check if the right UT test specs considered the req, by matching the req tag name to the test spec id
        for tag in ut_tags:
            ut_spec_ids_matching_tag=[spec["id"] for spec in ut_specs if tag in spec["id"]]
            if len(ut_spec_ids_matching_tag) == 0:
                results.append(req)

def filter_missing_sct_requirements(needs, results, **kwargs):
    """
    List all requirements that are not tagged to be tested in UT with req-based test method and have not been qualified on UT level, 
    but have **not** been considered in the SCT test spec of each linked component

    Params:
        :param needs: All need elements
        :param results: The result list (containing the list of filtered requirements)
        :param kwargs: Unused
    """
    test_specs = list(filter(is_test_spec, needs))
    sct_test_specs = list(filter(test_level_filter["sct"], test_specs))
    ut_test_specs = list(filter(test_level_filter["ut"], test_specs))
    requirements = list(filter(is_req, needs))
    # Filter out any requirements that are qualified on UT level (req tagged or not), we do not need to consider them again
    requirements_for_sct = filter(lambda req: not req_ut_qualified(req, ut_test_specs) and not req_tagged_for_ut(req) and is_req_valid_state(req), requirements)

    # Iterate every req not tagged for ut
    for req in requirements_for_sct:
        # Find linked components of each requirement
        linked_components = [compId for compId in req["satisfied_by"] if "SC_" in compId]
        for comp in linked_components:
            # For every linked component, find sct test specs
            sct_specs = [spec for spec in sct_test_specs if comp in str(spec["tests"])]
            # Check if any SCT of the linked component has considered the req
            sct_specs_linked_req = [spec for spec in sct_specs if test_spec_considered_req(spec, req)]
            if len(sct_specs_linked_req) == 0:
                results.append(req)
                break

def pie_test_method_filter(needs, results, **kwargs):
    """
    Categorizes all test specs of a given test level into one of three categories:

        - No method was used
        - Not all required test methods used
        - All required test methods used

    Params:
        :param needs: All need elements
        :param results: The result list (containing three lists, one for each category)
        :param kwargs: {"arg1": "<test_level>"}, where valid test levels are ["ut", "sct", "bt"]
    """
    test_level=kwargs["arg1"]
    test_specs = filter(is_test_spec, needs)
    test_specs_with_test_level = list(filter(test_level_filter[test_level], test_specs))
    no_test_methods=filter(is_test_methods_none, test_specs_with_test_level)
    incomplete_test_methods=filter(lambda n : is_test_methods_incomplete(n, test_level), test_specs_with_test_level)
    complete_test_methods=filter(lambda n : is_test_methods_complete(n, test_level), test_specs_with_test_level)

    results.append(len(list(no_test_methods)))
    results.append(len(list(incomplete_test_methods)))
    results.append(len(list(complete_test_methods)))

def filter_by_test_methods(needs, results, **kwargs):
    """
    Filter test specs for a certain test level and test method completeness.
    Valid test levels are: ["ut", "sct", "bt"].
    Valid test method completeness values are: ["none", "incomplete", "complete"].

    Params:
        :param needs: All need elements
        :param results: The result list (containing test spec needs matching the test level and test method completeness)
        :param kwargs: {"arg1": "<test_level>", "arg2": <test_method_completeness>}
    """
    test_level=kwargs["arg1"]
    test_method_completeness=kwargs["arg2"]
    test_specs = filter(is_test_spec, needs)
    test_specs_with_test_level = filter(test_level_filter[test_level], test_specs)
    completeness_check = lambda n : test_method_filter[test_method_completeness](n, test_level)
    test_specs_with_test_level_and_methods=filter(completeness_check, test_specs_with_test_level)
    results.extend(test_specs_with_test_level_and_methods)

def is_test_methods_complete(need, test_level):
    """
    Checks whether test methods are completely applied to a test spec.
    Methods are considered completely applied, if the test_spec need element is tagged with:

        - UT: \*test_equi_class, \*test_boundary, \*test_req_based, \*test_interface
        - SCT: \*test_equi_class, \*test_boundary, \*test_req_based, \*test_interface, \*test_fault_inj
        - BT: \*test_equi_class, \*test_boundary, \*test_req_based, \*test_interface, \*test_fault_inj

    or alternatively (no\_)test_\* is tagged (wildcard for all test methods) in case test technique do not apply for a test_spec element (e.g. in case of central test design).

    Params:
        :param need: The test_spec need element
        :param test_level: The test level ("ut", "sct", "bt")
        :return: True if all test methods applied, else false
    """
    tags = str(need["tags"])
    if 'test_*' in tags:
        return True

    if test_level == "ut":
        return 'test_equi_class' in tags and 'test_boundary' in tags and 'test_req_based' in tags and 'test_interface' in tags
    elif test_level == "sct":
        return 'test_equi_class' in tags and 'test_boundary' in tags and 'test_req_based' in tags and 'test_interface' in tags and 'test_fault_inj' in tags
    elif test_level == "bt":
        return 'test_equi_class' in tags and 'test_boundary' in tags and 'test_req_based' in tags and 'test_interface' in tags and 'test_fault_inj' in tags
    else:
        raise Exception("Invalid test level")

def is_test_methods_incomplete(need, test_level):
    """
    Checks whether test methods are incompletely applied to a test spec.
    Methods are considered incompletely applied, if the test_spec need element is tagged with
    "\*test_\*", but not all requirements of `is_test_methods_complete()` are met.

    Params:
        :param need: The test_spec need element
        :param test_level: The test level ("ut", "sct", "bt")
        :return: True if test methods are incompletely applied, else false
    """
    tags =  str(need["tags"])
    return "test_" in tags and not is_test_methods_complete(need, test_level)

def is_test_methods_none(need, test_level=None):
    """
    Checks whether any test method is applied to the test spec element.
    Methods are considered not applied at all, if no tag in the form \"*test_*\" is present.

    Params:
        :param need: The test_spec need element
        :param test_level: The test level ("ut", "sct", "bt")
        :return: True if no test method was applied, else false
    """
    tags =  str(need["tags"])
    return "test_" not in tags

test_method_filter={
    "complete":is_test_methods_complete,
    "incomplete": is_test_methods_incomplete,
    "none": is_test_methods_none
}

def req_ut_qualified(req, ut_test_specs):
    qualified_test_spec_ids = req["tests_back"]
    for spec in ut_test_specs:
        for target_spec_id in qualified_test_spec_ids:
            if spec["id"] == target_spec_id:
                return True
    return False

def get_req_ut_tags(need):
    tags = []
    for tag in need["tags"]:
        if "UT_" in tag:
            tags.append(tag)
    return tags

def req_tagged_for_ut(need):
    return len(get_req_ut_tags(need)) > 0

def test_spec_considered_req(testspec_need, req_need):
    req_id = req_need["id"]
    tag = "test_" + req_id
    return tag in str(testspec_need["tags"]) or req_id in (testspec_need["tests"])

def is_req_valid_state(need):
    return need["status"] == "accepted" or need["status"] == "verified"

def has_req_linked_component(need):
    return "SC_" in need["satisfied_by"]

def is_ut(need):
    return ('TS_UT' in need["id"])

def is_sct(need):
    return ('TS_CT' in need["id"])

def is_bt(need):
    return ('TS_BINARY' in need["id"] or 'TS_BT' in need["id"])

test_level_filter={
    "ut":is_ut,
    "sct":is_sct,
    "bt":is_bt
}

def is_test_spec(need):
    return need["type"] == 'test_spec'

def is_sw_bin(need):
    return need["type"] == 'sw_bin'

def is_req(need):
    return need["type"] == 'sw_req'
