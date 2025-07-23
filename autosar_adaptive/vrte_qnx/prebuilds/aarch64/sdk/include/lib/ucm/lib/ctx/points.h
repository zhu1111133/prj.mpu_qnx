// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/ctx/points.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_PLATFORM__UCM_LIB_CTX__POINTS_H_
#define UCM_PLATFORM__UCM_LIB_CTX__POINTS_H_

// clang-format off

#ifdef __cplusplus
extern "C" {
#define restrict __restrict
#endif

// Update context
#define UCM_UC__API_TS          0U
#define UCM_UC__API_TD          1U
#define UCM_UC__API_TE          2U
#define UCM_UC__API_PROCESS     3U
#define UCM_UC__API_DELETE      4U
#define UCM_UC__API_CANCEL      5U
#define UCM_UC__API_REVERT      6U
#define UCM_UC__API_ACTIVATE    7U
#define UCM_UC__API_ROLLBACK    8U
#define UCM_UC__API_FINISH      9U
#define UCM_UC__API_HISTORY     10U
#define UCM_UC__API_SWCINFO     11U
#define UCM_UC__API_SWCDESC     12U
#define UCM_UC__API_CHANGEINFO  13U
#define UCM_UC__API_SWPACKAGES  14U
#define UCM_UC__API_SWPROGRESS  15U
#define UCM_UC__API_STATUS      16U
#define UCM_UC__API_GETID       17U
#define UCM_UC__UCM_CONFIG      18U
#define UCM_UC__UCM_SETUP       19U
#define UCM_UC__UCM_STARTOFF    20U
#define UCM_UC__UCM_SHUTDOWN    21U
#define UCM_UC__UCM_KRUNNING    22U
#define UCM_UC__NELEMS          32U

// Update facility
#define UCM_UF__FIO_WR          0U
#define UCM_UF__FIO_RD          1U
#define UCM_UF__COM             2U
#define UCM_UF__FSM             3U
#define UCM_UF__SEC             4U
#define UCM_UF__STM             5U
#define UCM_UF__CFG             6U
#define UCM_UF__DBS             7U
#define UCM_UF__UPD             8U
#define UCM_UF__API             9U
#define UCM_UF__TMAN            10U
#define UCM_UF__TFAC            11U
#define UCM_UF__SWCDB           12U
#define UCM_UF__NELEMS          16U

#define PROF__UCM_LIB_UTL_POSIX_FD__FSYNC                   0U
#define PROF__UCM_LIB_UTL_POSIX_FD__FDATASYNC               1U
#define PROF__UCM_LIB_UTL_POSIX_FD__CLOSE                   2U
#define PROF__UCM_LIB_UTL_POSIX_FD__LOCKF                   3U
#define PROF__UCM_LIB_UTL_POSIX_FD__UNLINK                  4U
#define PROF__UCM_LIB_UTL_POSIX_FD__WRITE                   5U
#define PROF__UCM_LIB_UTL_POSIX_FD__PWRITE                  6U
#define PROF__UCM_LIB_UTL_POSIX_FD__TRUNCATE                7U
#define PROF__UCM_LIB_UTL_POSIX_FD__FTRUNCATE               8U
#define PROF__UCM_LIB_UTL_POSIX_FD__FALLOCATE               9U
#define PROF__UCM_LIB_UTL_POSIX_FD__REMOVE                  10U
#define PROF__UCM_LIB_UTL_POSIX_FD__CHOWN                   11U
#define PROF__UCM_LIB_UTL_POSIX_FD__CHMOD                   12U
#define PROF__UCM_LIB_UTL_POSIX_DIR__MKDIR                  13U
#define PROF__UCM_LIB_UPD_TRANSACTION__CANCEL               14U
#define PROF__UCM_LIB_UPD_TRANSACTION__INSTALL_PERFORM      15U
#define PROF__UCM_LIB_UPD_TRANSACTION__INSTALL              16U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__TS                17U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__TD                18U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__TE                19U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__DELETE            20U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__PROCESS           21U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__PROCESS1          22U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__REVERT            23U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__FINISH            24U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__CANCEL            25U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__ACTIVATE          26U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__ROLLBACK          27U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__HISTORY           28U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__SWCINFO           29U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__SWCDESC           30U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__CHANGEINFO        31U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__SWPACKAGES        32U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__SWPROGRESS        33U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__STATUS            34U
#define PROF__UCM_ARA_API_PKGMANAGER_ARA__GETID             35U
#define PROF__BOUNDARY_1                                    35U

#define PROF__UCM_MEM_INIT              (PROF__BOUNDARY_1 + 1U)
#define PROF__UCM_MON_CTOR              (PROF__BOUNDARY_1 + 2U)
#define PROF__UCM_MON_STARTOFF          (PROF__BOUNDARY_1 + 3U)
#define PROF__UCM_MOD_CONFIG            (PROF__BOUNDARY_1 + 4U)
#define PROF__UCM_MOD_PARSE             (PROF__BOUNDARY_1 + 5U)
#define PROF__UCM_MOD_SETUP             (PROF__BOUNDARY_1 + 6U)
#define PROF__UCM_MOD_STARTOFF          (PROF__BOUNDARY_1 + 7U)
#define PROF__BOUNDARY_2                PROF__UCM_MOD_STARTOFF

#define PROF__UCM_CFG_SERVICE_1         (PROF__BOUNDARY_2 + 1U)
#define PROF__UCM_SYS_SERVICE_1         (PROF__BOUNDARY_2 + 2U)
#define PROF__UCM_COM_SERVICE_1         (PROF__BOUNDARY_2 + 3U)
#define PROF__UCM_STM_SERVICE_1         (PROF__BOUNDARY_2 + 4U)
#define PROF__UCM_EXM_SERVICE_1         (PROF__BOUNDARY_2 + 5U)
#define PROF__UCM_SEC_SERVICE_1         (PROF__BOUNDARY_2 + 6U)
#define PROF__UCM_DBS_SERVICE_1         (PROF__BOUNDARY_2 + 7U)
#define PROF__UCM_FSM_SERVICE_1         (PROF__BOUNDARY_2 + 8U)
#define PROF__UCM_PPL_SERVICE_1         (PROF__BOUNDARY_2 + 9U)
#define PROF__UCM_ARC_SERVICE_1         (PROF__BOUNDARY_2 + 10U)
#define PROF__UCM_SDB_SERVICE_1         (PROF__BOUNDARY_2 + 11U)
#define PROF__UCM_MNF_SERVICE_1         (PROF__BOUNDARY_2 + 12U)
#define PROF__UCM_SWC_SERVICE_1         (PROF__BOUNDARY_2 + 13U)
#define PROF__UCM_SWP_SERVICE_1         (PROF__BOUNDARY_2 + 14U)
#define PROF__UCM_UPD_SERVICE_1         (PROF__BOUNDARY_2 + 15U)
#define PROC__UCM_TMAN_SERVICE_1        (PROF__BOUNDARY_2 + 16U)
#define PROF__BOUNDARY_3                PROC__UCM_TMAN_SERVICE_1

#define PROF__UCM_CFG_SERVICE_2         (PROF__BOUNDARY_3 + 1U)
#define PROF__UCM_SYS_SERVICE_2         (PROF__BOUNDARY_3 + 2U)
#define PROF__UCM_COM_SERVICE_2         (PROF__BOUNDARY_3 + 3U)
#define PROF__UCM_STM_SERVICE_2         (PROF__BOUNDARY_3 + 4U)
#define PROF__UCM_EXM_SERVICE_2         (PROF__BOUNDARY_3 + 5U)
#define PROF__UCM_SEC_SERVICE_2         (PROF__BOUNDARY_3 + 6U)
#define PROF__UCM_DBS_SERVICE_2         (PROF__BOUNDARY_3 + 7U)
#define PROF__UCM_FSM_SERVICE_2         (PROF__BOUNDARY_3 + 8U)
#define PROF__UCM_PPL_SERVICE_2         (PROF__BOUNDARY_3 + 9U)
#define PROF__UCM_ARC_SERVICE_2         (PROF__BOUNDARY_3 + 10U)
#define PROF__UCM_SDB_SERVICE_2         (PROF__BOUNDARY_3 + 11U)
#define PROF__UCM_MNF_SERVICE_2         (PROF__BOUNDARY_3 + 12U)
#define PROF__UCM_SWC_SERVICE_2         (PROF__BOUNDARY_3 + 13U)
#define PROF__UCM_SWP_SERVICE_2         (PROF__BOUNDARY_3 + 14U)
#define PROF__UCM_UPD_SERVICE_2         (PROF__BOUNDARY_3 + 15U)
#define PROC__UCM_TMAN_SERVICE_2        (PROF__BOUNDARY_3 + 16U)
#define PROF__BOUNDARY_4                PROC__UCM_TMAN_SERVICE_2

#define PROF__UCM_CFG_SERVICE_3         (PROF__BOUNDARY_4 + 1U)
#define PROF__UCM_SYS_SERVICE_3         (PROF__BOUNDARY_4 + 2U)
#define PROF__UCM_COM_SERVICE_3         (PROF__BOUNDARY_4 + 3U)
#define PROF__UCM_STM_SERVICE_3         (PROF__BOUNDARY_4 + 4U)
#define PROF__UCM_EXM_SERVICE_3         (PROF__BOUNDARY_4 + 5U)
#define PROF__UCM_SEC_SERVICE_3         (PROF__BOUNDARY_4 + 6U)
#define PROF__UCM_DBS_SERVICE_3         (PROF__BOUNDARY_4 + 7U)
#define PROF__UCM_FSM_SERVICE_3         (PROF__BOUNDARY_4 + 8U)
#define PROF__UCM_PPL_SERVICE_3         (PROF__BOUNDARY_4 + 9U)
#define PROF__UCM_ARC_SERVICE_3         (PROF__BOUNDARY_4 + 10U)
#define PROF__UCM_SDB_SERVICE_3         (PROF__BOUNDARY_4 + 11U)
#define PROF__UCM_MNF_SERVICE_3         (PROF__BOUNDARY_4 + 12U)
#define PROF__UCM_SWC_SERVICE_3         (PROF__BOUNDARY_4 + 13U)
#define PROF__UCM_SWP_SERVICE_3         (PROF__BOUNDARY_4 + 14U)
#define PROF__UCM_UPD_SERVICE_3         (PROF__BOUNDARY_4 + 15U)
#define PROC__UCM_TMAN_SERVICE_3        (PROF__BOUNDARY_4 + 16U)
#define PROF__BOUNDARY_5                PROC__UCM_TMAN_SERVICE_3

#define PROF__BOUNDARY_42               PROF__BOUNDARY_5

#define PROF__UCM_NELEM                 PROF__BOUNDARY_42


#ifdef __cplusplus
}  // extern "C"
#endif

// clang-format on

#endif  // UCM_PLATFORM__UCM_LIB_CTX__POINTS_H_
