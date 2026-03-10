    .global ippc_DCacheInvByAddrPoC
ippc_DCacheInvByAddrPoC:
    CMP r1, #0
    BXEQ lr
    ADD r1, r0, r1   ; End address
    BIC r0, r0, #0x1F    ; align to cache line
loop1:
    MCR p15, #0, r0, c7, c6, #1
    ADD r0, r0, #32
    CMP r0, r1
    BCC loop1

    DMB ; DMB is enough, DSB not needed
    BX LR


    .global ippc_DCacheCleanByAddrPoC
ippc_DCacheCleanByAddrPoC:
    CMP r1, #0
    BXEQ lr
    ADD r1, r0, r1   ; End address
    BIC r0, r0, #0x1F    ; align to cache line
loop2:
    MCR p15, #0, r0, c7, c10, #1
    ADD r0, r0, #32
    CMP r0, r1
    BCC loop2

    DMB ; DMB is enough, DSB not needed
    BX LR

    .global ippc_DCacheCleanInvByAddrPoC
ippc_DCacheCleanInvByAddrPoC:
    CMP r1, #0
    BXEQ lr
    ADD r1, r0, r1   ; End address
    BIC r0, r0, #0x1F    ; align to cache line
loop3:
    MCR p15, #0, r0, c7, c14, #1
    ADD r0, r0, #32
    CMP r0, r1
    BCC loop3

    DMB
    BX LR
