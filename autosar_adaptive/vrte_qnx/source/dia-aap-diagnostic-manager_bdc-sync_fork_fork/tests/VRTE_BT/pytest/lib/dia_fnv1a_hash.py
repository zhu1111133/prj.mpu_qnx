########################################################################################################################
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################

"""
Calculate FNV-1a hash (32 bit) for a given string
"""

import string


def get_fnv_1a_hash(str:string):
    fnv_offset_basis = 2166136261
    fnv_prime        = 16777619

    hash = fnv_offset_basis
    for ch in str:
        hash = (hash ^ ord(ch)) * fnv_prime
        hash = hash & 0xFFFFFFFF

    # return hash as string after removing preceding '0x'
    return hex(hash)[2:]


if __name__ == "__main__":
    string_to_hash = "DTC_0x123456_Event"

    print(f'Hash =  {get_fnv_1a_hash(string_to_hash)}')
