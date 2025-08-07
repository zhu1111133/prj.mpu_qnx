Key injection is implemented via diag service, keys will be stored in RPMB, efuse or keystore area.

- RPMB stands for "Replay Protected Memory Block," which is a security feature used in UFS (Universal Flash Storage) storage devices.

- Efuse, short for "electrically programmable fuse," is a type of non-volatile memory that is used to store small amounts of data that need to be preserved even when power is removed.

- Keystore is a partition in NOR flash used for securely storing key materials.

The overall diagram as below pic:

.. image:: ../img/key_injection/key_injection_high_level_design.png
