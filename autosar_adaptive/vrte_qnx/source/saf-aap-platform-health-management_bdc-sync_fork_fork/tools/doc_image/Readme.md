# Overview

This custom docker image is based on the sphinxneeds image and patches docutils parser to include further output in error messages.

## How to build

`cd tools/doc_image`
`docker build . -t mysphinximage`

From now on you can use `mysphinximage` as a replacement for the official sphinxneeds image.

## Benefits

### Example error with the original sphinxneed image:

> /sphinxneeds/tests/VRTE_BT/pytest/RecoveryNotification/test_recovery_notification.py:docstring of test_recovery_notification:13: WARNING: Enumerated list ends without a blank line; unexpected unindent.
> /sphinxneeds/tests/VRTE_SCT/docs/component-tests.rst:7: WARNING: Inline substitution_reference start-string without end-string.

Note that test_recovery_notification:13 and component-tests.rst:7 are **not** pointing to the location of the error.
Finding the true location of the error can be a time-consuming trial and error process.

### Same Example error with with the patched image:

> /sphinxneeds/tests/VRTE_BT/pytest/RecoveryNotification/test_recovery_notification.py:docstring of test_recovery_notification:13: WARNING: Enumerated list ends without a blank line; unexpected unindent: ['- Error injection is via incorrect state for Deadline Supervision dsv_prc0_prt0_301_302.                     (Failing MaxDeadline)']
> /sphinxneeds/tests/VRTE_SCT/docs/component-tests.rst:7: WARNING: Inline substitution_reference start-string without end-string for |Notification Config: empty
> | SupervisionErrorInfo: `SupervisionErrorInfoConfig_mid_values`_
> | Initialize recovery successfully. Offer Proxy service.

The additional output will make it easy to search for the text and find the origin of the error.

### How to create the patch file

1. Start the official sphinxneed docker image
2. Copy the file from the docker image to your local machine: `docker cp <container name>:/usr/local/lib/python3.10/site-packages/docutils/parsers/rst/states.py states.py.original`
3. Create a copy of `states.py.original` named `states.py` and make any changes to `states.py` to include more error output
   You can also first apply the existing patch to `states.py` by running: `patch states.py < <SAF-REPO>/tools/doc_image/states.py.patch`
4. Create the patch file by running: `diff -u states.py.original states.py > states.py.patch`
