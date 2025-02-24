#ifndef __DIAG_DRIVER_TEST_H__
#define __DIAG_DRIVER_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define J6_DIAGNOSE_IOC_MAGIC     0x80

#define ENV_PAYLOAD_SIZE 16

struct fchm_info {
    uint16_t fchm_id;            /**< fchm_id: l1_fchm errcode */
    uint16_t fchm_err_code;      /**< fchm_err_code: l2_fchm errcode */
    uint32_t fchm_fault_sequence;/**< fchm_fault_sequence: fchm error sequence */
};

struct test_diag_param{
    uint16_t module_id;
	uint16_t event_id;
    uint8_t event_level;
    uint8_t event_status;
    uint16_t fchm_id;
	uint16_t fchm_err_code;
	uint8_t *payload;
	uint16_t timeout;
};

struct test_diag_location_param{
    uint16_t module_id;
	int8_t location;
};

struct test_diag_vm_param{
	uint16_t fchm_id;
	uint16_t fchm_err_code;
    uint16_t vm_id;
};

struct test_diag_reg_param{
	uint32_t addr;
	uint32_t val;
    uint32_t mask;
    uint16_t module_id;
};


#define J6_DIAGNOSE_IOREG _IOW(J6_DIAGNOSE_IOC_MAGIC, 0, uint16_t)
#define J6_DIAGNOSE_IOUNREG _IOW(J6_DIAGNOSE_IOC_MAGIC, 1, uint16_t)
#define J6_DIAGNOSE_IOREG_UNREG_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 2, uint16_t)
#define J6_DIAGNOSE_IOHWEVENT _IOW(J6_DIAGNOSE_IOC_MAGIC, 3, struct test_diag_param *)
#define J6_DIAGNOSE_IOHWEVENT_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 4, struct test_diag_param *)
#define J6_DIAGNOSE_IOHWEVENTPAYLOAD _IOW(J6_DIAGNOSE_IOC_MAGIC, 5, struct test_diag_param *)
#define J6_DIAGNOSE_IOHWEVENTPAYLOAD_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 6, struct test_diag_param *)
#define J6_DIAGNOSE_IOSFEVENT _IOW(J6_DIAGNOSE_IOC_MAGIC, 7, struct test_diag_param *)
#define J6_DIAGNOSE_IOSFEVENT_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 8, struct test_diag_param *)
#define J6_DIAGNOSE_IOSFEVENTPAYLOAD _IOW(J6_DIAGNOSE_IOC_MAGIC, 9, struct test_diag_param *)
#define J6_DIAGNOSE_IOSFEVENTPAYLOAD_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 10, struct test_diag_param *)
#define J6_DIAGNOSE_IOREPORT_PROBESTA _IOW(J6_DIAGNOSE_IOC_MAGIC, 11, uint16_t)
#define J6_DIAGNOSE_IOREPORT_REMOVESTA _IOW(J6_DIAGNOSE_IOC_MAGIC, 12, uint16_t)
#define J6_DIAGNOSE_IOREPORT_SUSPENDSTA _IOW(J6_DIAGNOSE_IOC_MAGIC, 13, uint16_t)
#define J6_DIAGNOSE_IOREPORT_RESUMESTA _IOW(J6_DIAGNOSE_IOC_MAGIC, 14, uint16_t)
#define J6_DIAGNOSE_IODETECTSWITCH_OFF _IOW(J6_DIAGNOSE_IOC_MAGIC, 15, struct fchm_info *)
#define J6_DIAGNOSE_IODETECTSWITCH_ON _IOW(J6_DIAGNOSE_IOC_MAGIC, 16, struct fchm_info *)
#define J6_DIAGNOSE_IODETECTSWITCH_OFFON_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 17, struct fchm_info *)
#define J6_DIAGNOSE_IODETECTSWITCH_FCHMID_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 18, struct fchm_info *)
#define J6_DIAGNOSE_IOSETVM _IOW(J6_DIAGNOSE_IOC_MAGIC, 19, struct test_diag_vm_param *)
#define J6_DIAGNOSE_IOSETVM_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 20, uint16_t)
#define J6_DIAGNOSE_IORWREG_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 21, struct test_diag_reg_param *)
#define J6_DIAGNOSE_IOGETMODULEID _IOW(J6_DIAGNOSE_IOC_MAGIC, 22, struct fchm_info *)
#define J6_DIAGNOSE_IOGETMODULEID_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 23, uint16_t)
#define J6_DIAGNOSE_IOSETSTLLOCATION_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 24, uint16_t)

#define J6_DIAGNOSE_USR_IOREG _IOW(J6_DIAGNOSE_IOC_MAGIC, 25, uint16_t)
#define J6_DIAGNOSE_USR_IOUNREG _IOW(J6_DIAGNOSE_IOC_MAGIC, 26, uint16_t)
#define J6_DIAGNOSE_USR_IOREG_UNREG_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 27, uint16_t)
#define J6_DIAGNOSE_IOEVENT _IOW(J6_DIAGNOSE_IOC_MAGIC, 28, struct test_diag_param *)
#define J6_DIAGNOSE_IOEVENT_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 29, struct test_diag_param *)
#define J6_DIAGNOSE_IOEVENTPAYLOAD _IOW(J6_DIAGNOSE_IOC_MAGIC, 30, struct test_diag_param *)
#define J6_DIAGNOSE_IOEVENTPAYLOAD_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 31, struct test_diag_param *)
#define J6_DIAGNOSE_IOSETSTLLOCATION _IOW(J6_DIAGNOSE_IOC_MAGIC, 32, struct test_diag_location_param *)
#define J6_DIAGNOSE_IOSETCORE _IOW(J6_DIAGNOSE_IOC_MAGIC, 33, struct test_diag_vm_param *)
#define J6_DIAGNOSE_IOSETCORE_CYC _IOW(J6_DIAGNOSE_IOC_MAGIC, 34, uint16_t)
#define J6_DIAGNOSE_IOCLOSEIPC _IOW(J6_DIAGNOSE_IOC_MAGIC, 35, int32_t)
#define J6_DIAGNOSE_PERIOD_CHECK _IOW(J6_DIAGNOSE_IOC_MAGIC, 36, uint16_t)

#ifdef __cplusplus
}
#endif
#endif
