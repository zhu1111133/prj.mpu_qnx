.. _pipeline-tools:

##############
Pipeline Tools
##############

.. toctree::
 :maxdepth: 2

Code coverage and SCA metrics
=============================

This tool checks code coverage metrics and SCA metrics.  Results are posted as comments in pull request. Currently this analysis is done only for QNX. 

Code Coverage Metrics
---------------------
Code coverage for current branch is compared with develop-vrte branch.  If code coverage is reduced in current branch, this is reported as a comment with "active" state in pull request. 
If code coverage for current branch is same or higher than the code coverage of develop-vrte branch, comment with "closed" state is posted in pull request.

SCA metrics
-----------
SCA for current branch is done by scanning published SCA extended report for current build id.  If unassessed warning is detected, 
this is reported as a comment with "active" state in pull request. If there is no unassessed warning, comment with "closed" state is posted in pull request.

*************
Python Module
*************

**saf_process_compliance_check**

.. automodule:: saf_process_compliance_check
    :members:
    :undoc-members:
    :show-inheritance:
