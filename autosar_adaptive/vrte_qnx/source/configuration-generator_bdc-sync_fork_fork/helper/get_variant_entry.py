# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************
""" get channel from branch name. """
import argparse
import yaml
import sys

def parse_arguments():
    """ Parse available arguments """
    parser = argparse.ArgumentParser()
    parser.add_argument("-c", "--config", required=True)
    parser.add_argument("-v", "--variant", required=True)
    parser.add_argument("-d", "--domain", required=True)
    parser.add_argument("-p", "--print", required=True)
    args = parser.parse_args()

    return args

def eprint(*args, **kwargs):
    print(*args, file=sys.stderr, **kwargs)

def get_elem_value(config, variant: str, domain:str, print_elem) -> str:
    elems = [i for i, v in enumerate(config) if v['variant'] == variant and v['domain'] == domain]
    if len(elems) == 0:
        eprint("WARNING: variant/domain combination not found!")
        return None
    if len(elems) > 1:
        eprint("ERROR: multiple variant/domain combinations in configuration file!")
        return None

    elem = elems.pop(0)
    if print_elem in config[elem]:
        return config[elem][print_elem]
    else:
        eprint(f"WARNING: element {print_elem} not found in list entry for variant {variant}/domain {domain}.")
        eprint(f"Available Elements: {config[elem].keys()}")
        return None

def main():
    """ main method """
    arguments = parse_arguments()

    configfile = arguments.config.strip()

    with open(configfile, "r") as cfgfile:
        config=yaml.safe_load(cfgfile)

    elem_value = get_elem_value(config,
                                arguments.variant.strip(),
                                arguments.domain.strip(),
                                arguments.print.strip())

    if elem_value:
        print(elem_value)


if __name__ == "__main__":
    main()
