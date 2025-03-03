#!/bin/sh
# **********************************************************************************************************************
# *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# * All rights reserved in the event of the grant of a patent, utility model or design.
# *
# **********************************************************************************************************************"
set -o errexit
set -o nounset
set -o xtrace

python3 -u $(pwd)/tools/do_generate_documentation.py \
    dev-aap-ara-log docs/user_docs _bin_qnx_aarch64/share/doc
python3 -u $(pwd)/tools/do_generate_documentation.py \
    dev-aap-ara-log docs/user_docs _bin_qnx_x86_64/share/doc
