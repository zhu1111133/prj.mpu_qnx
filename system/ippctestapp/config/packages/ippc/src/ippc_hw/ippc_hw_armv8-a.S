    .global ippc_DCacheInvByAddrPoC
    .type ippc_DCacheInvByAddrPoC,%function
ippc_DCacheInvByAddrPoC:
    CBZ X1, finish
    ADD X1, X0, X1   // End address
    BFI X0, XZR, #0, #6  // align to cache line
loop1:
    DC IVAC, X0
    ADD X0, X0, #64
    CMP X0, X1
    B.CC loop1
    DSB SY
    RET

    .global ippc_DCacheCleanByAddrPoC
    .type ippc_DCacheCleanByAddrPoC,%function
ippc_DCacheCleanByAddrPoC:
    CBZ X1, finish
    ADD X1, X0, X1   // End address
    BFI X0, XZR, #0, #6  // align to cache line
loop2:
    DC CVAC, X0
    ADD X0, X0, #64
    CMP X0, X1
    B.CC loop2
    DSB SY
    RET

    .global ippc_DCacheCleanInvByAddrPoC
    .type ippc_DCacheCleanInvByAddrPoC,%function
ippc_DCacheCleanInvByAddrPoC:
    CBZ X1, finish
    ADD X1, X0, X1   // End address
    BFI X0, XZR, #0, #6  // align to cache line
loop3:
    DC CIVAC, X0
    ADD X0, X0, #64
    CMP X0, X1
    B.CC loop3
    DSB SY
    RET

finish:
    RET
