"""
Generic filter
Generic filter can be utilized by e.g. needtable, needflow

Example:
>> .. needflow:: My need flow title
>>    :filter-func: filter_generic.filter_id_links('MY_ID', includes, links)
>>    :show_link_names:

All filter functions must be conform to the sphinx-needs filter function API
https://sphinx-needs.readthedocs.io/en/latest/filter.html#filter-function

© 2023 ETAS GmbH. All rights reserved.
"""

def filter_id_links(needs, results, **kwargs):
    """
    :param needs: All needs
    :param results: Found needs based upon filter
    :param kwargs: {'arg1': '<id>', 'arg2': '<link_type>', ... }
       - <id>: Id of need, entry point for filter.
       - <link_type>: Link type of directly linked elements that shall be added to results.
    """
    if len(kwargs) < 2:
        raise SyntaxError("filter_id_links expected the following arguments (kwargs): \
                          {'arg1': '<id>', 'arg2': '<link_type>', ... } \
                          got instead: " + f"{kwargs}")
    
    need_id = kwargs["arg1"].strip()

    link_types = []
    for i in range(2, len(kwargs)+1):
        link_types.append(kwargs[f"arg{i}"].strip())
    
    # Create id dictionary
    needs_dict = {x['id']: x for x in needs}

    results.append(needs_dict[need_id])
    for link_type in link_types:
        for linked_id in needs_dict[need_id][link_type]:
            results.append(needs_dict[linked_id])

def filter_ids_links(needs, results, **kwargs):
    """
    :param needs: All needs
    :param results: Found needs based upon filter
    :param kwargs: {'arg1': '<id>', 'arg2': '<link_type>', ... }
       - <id>: Id of need, entry point for filter.
       - <link_type>: Link type of directly linked elements that shall be added to results.
    """
    if len(kwargs) < 2:
        raise SyntaxError("filter_id_links expected the following arguments (kwargs): \
                          {'arg1': '<id> ...', 'arg2': '<link_type>', ... } \
                          got instead: " + f"{kwargs}")
    
    need_ids = kwargs["arg1"].split()

    link_types = []
    for i in range(2, len(kwargs)+1):
        link_types.append(kwargs[f"arg{i}"].strip())
    
    # Create id dictionary
    needs_dict = {x['id']: x for x in needs}

    
    for need_id in need_ids:
        results.append(needs_dict[need_id])
        for link_type in link_types:
            for linked_id in needs_dict[need_id][link_type]:
                results.append(needs_dict[linked_id])

def filter_id_links_lvl2links(needs, results, **kwargs):
    """
    :param needs: All needs
    :param results: Found needs based upon filter
    :param kwargs: :param kwargs: {'arg1': '<id>', 'arg2': '<link_type>' ..., 'arg3': '<level 2 link_type>' ...}
       - <id>: Id of need, entry point for filter.
       - <link_type>: Link type of directly linked elements that shall be added to results.
    """

    if len(kwargs) < 3:
        raise SyntaxError("filter_id_2links_indirect_links expected the following arguments (kwargs): \
                          {'arg1': '<id>', 'arg2': '<link_type>' ..., 'arg3': '<level 2 link_type>' ...} \
                          got instead: " + f"{kwargs}")
    
    need_id = kwargs["arg1"].strip()
    link_types = kwargs["arg2"].split()
    lvl2_link_types = kwargs["arg3"].split()

    # Create id dictionary
    needs_dict = {x['id']: x for x in needs}

    results.append(needs_dict[need_id])
    for direct_link_type in link_types:
        for linked_id in needs_dict[need_id][direct_link_type]:
            results.append(needs_dict[linked_id])
            for lvl2_link_type in lvl2_link_types:
                for lvl2_linked_id in needs_dict[linked_id][lvl2_link_type]:
                    results.append(needs_dict[lvl2_linked_id])

def filter_id_links_lvl2links_lvl3links(needs, results, **kwargs):
    """
    :param needs: All needs
    :param results: Found needs based upon filter
    :param kwargs: {'arg1': '<id>', 'arg2': '<link_type>' ..., 'arg3': '<level 2 link_type>' ..., 'arg4': '<level 3 link_type>' ...}
       - <id>: Id of need, entry point for filter.
       - <link_type>: Link type of directly linked elements that shall be added to results.
    """

    if len(kwargs) < 4:
        raise SyntaxError("filter_id_2links_indirect_links expected the following arguments (kwargs): \
                          {'arg1': '<id>', 'arg2': '<link_type>' ..., 'arg3': '<level 2 link_type>' ..., 'arg4': '<level 3 link_type>' ...} \
                          got instead: " + f"{kwargs}")
    
    need_id = kwargs["arg1"].strip()
    link_types = kwargs["arg2"].split()
    lvl2_link_types = kwargs["arg3"].split()
    lvl3_link_types = kwargs["arg4"].split()

    # Create id dictionary
    needs_dict = {x['id']: x for x in needs}

    results.append(needs_dict[need_id])
    for direct_link_type in link_types:
        for linked_id in needs_dict[need_id][direct_link_type]:
            results.append(needs_dict[linked_id])
            for lvl2_link_type in lvl2_link_types:
                for lvl2_linked_id in needs_dict[linked_id][lvl2_link_type]:
                    results.append(needs_dict[lvl2_linked_id])
                    for lvl3_link_type in lvl3_link_types:
                        for lvl3_linked_id in needs_dict[lvl2_linked_id][lvl3_link_type]:
                            results.append(needs_dict[lvl3_linked_id])
