============ ========== ======================================= ========= ==============================================================================================
Bank Number  Size(bit)  Description                             Owner     Burning method
============ ========== ======================================= ========= ==============================================================================================
0-64         2080       Horizon Region                          Horizon   Horizon production line burning during the ATE stage
65-111       1504       Customer Area                           Bosch     - burning on the Bosch production line.
                                                                          - host debug password and KTK is injected by Bosch Diag.
112-127      512        Lifecycle and anti rollback number area Bosch     - The evolution of the lifecycle from RKG to OHP is updated during the provisioning process.
                                                                          - The evolution of the lifecycle from OHP to IFD is updated by Bosch Diag.
============ ========== ======================================= ========= ==============================================================================================

- 4096-bit one-time programmable (OTP) fuses, consisting of 128 banks, where each bank contains 32 bits.
- The total size of the customer area is 1504 bits, with 768 bits available for actual user customization.
- 512 bits of runtime updatable area for lifecycle and anti rollback number area.

