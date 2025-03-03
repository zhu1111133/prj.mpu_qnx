import update
from dataclass_keyslot import KeySlotMapping

def update_uid(m, uid):
    if m.uid == uid:
        return None
    n = KeySlotMapping()
    n.instance_specifier = m.instance_specifier
    n.uid = uid
    return n


def run(crypto_providers, keyslots):
    update.update_all(keyslots)

    # add mappings with uid=0 and uid=1000 for pipeline and local tests
    for ks in keyslots.values():
        new_mappings = []

        for mapping in ks.mappings:
            new_m = update_uid(mapping, 0)
            if new_m is not None:
                new_mappings.append(new_m)
            new_m = update_uid(mapping, 1000)
            if new_m is not None:
                new_mappings.append(new_m)

        ks.mappings.extend(new_mappings)
