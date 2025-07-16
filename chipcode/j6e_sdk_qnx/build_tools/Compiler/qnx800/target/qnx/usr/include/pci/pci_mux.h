/*
 * Copyright (c) 2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#ifndef _PCI_MUX_H_
#define _PCI_MUX_H_

#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdbool.h>

#define PCIMUX_VERSION 1

#define PCIMUX_DBG_PRINT

/* Maximums */
#define PCIMUX_MAX_INTERRUPTS_PER_MSG 128

/*
 ===============================================================================
 pci basic types

 Mediated types based on base pci types.
*/

typedef uint8_t   pcimux_server_id_t;
typedef uint32_t  pcimux_devhdl_t;
typedef uint32_t  pcimux_caphdl_t;
typedef uint64_t  pcimux_bdf_t;
typedef uint16_t  pcimux_cs_t;
typedef uint16_t  pcimux_vid_t;
typedef uint16_t  pcimux_did_t;
typedef uint16_t  pcimux_ssvid_t;
typedef uint8_t   pcimux_revid_t;
typedef uint32_t  pcimux_ccode_t;
typedef uint8_t   pcimux_hdr_type_t;
typedef uint16_t  pcimux_cmd_t;
typedef uint16_t  pcimux_stat_t;
typedef uint8_t   pcimux_latency_t;
typedef uint8_t   pcimux_clsize_t;    /* cache line size */
typedef int       pcimux_irq_t;

typedef uint32_t  pcimux_err_t;

/*
 ===============================================================================
 API request types
*/
typedef enum {
    MUX_CMD_REPLY,
    MUX_CMD_CONNECT,
    MUX_CMD_CONNECT_DIRECT,
    MUX_CMD_DISCONNECT,
    MUX_CMD_PCI_PARTITION_NAME,
    MUX_CMD_SERVER_GET_PID,
    MUX_CMD_SERVER_EXISTS,
    MUX_CMD_SERVER_IS_RUNNING,
    MUX_CMD_PCI_DEVICE_ATTACH,
    MUX_CMD_PCI_DEVICE_DETACH,
    MUX_CMD_PCI_DEVICE_FIND,
    MUX_CMD_PCI_CFG_READ,
    MUX_CMD_PCI_CFG_WRITE,
    MUX_CMD_PCI_DEVICE_READ_VID,
    MUX_CMD_PCI_DEVICE_READ_DID,
    MUX_CMD_PCI_DEVICE_READ_SSID,
    MUX_CMD_PCI_DEVICE_READ_SSVID,
    MUX_CMD_PCI_DEVICE_READ_REVID,
    MUX_CMD_PCI_DEVICE_READ_CCODE,
    MUX_CMD_PCI_DEVICE_READ_HDRTYPE,
    MUX_CMD_PCI_DEVICE_READ_CMD,
    MUX_CMD_PCI_DEVICE_WRITE_CMD,
    MUX_CMD_PCI_DEVICE_READ_STAT,
    MUX_CMD_PCI_DEVICE_READ_LATENCY,
    MUX_CMD_PCI_DEVICE_READ_CLSIZE,
    MUX_CMD_PCI_DEVICE_IS_MULTI_FUNC,
    MUX_CMD_PCI_DEVICE_RESET,
    MUX_CMD_PCI_DEVICE_READ_BA,
    MUX_CMD_PCI_DEVICE_MAP_AS,
    MUX_CMD_PCI_DEVICE_READ_IRQ,
    MUX_CMD_PCI_DEVICE_FIND_CAPID,
    MUX_CMD_PCI_DEVICE_FIND_CAPID_NEXT,
    MUX_CMD_PCI_DEVICE_READ_CAPID,
    MUX_CMD_PCI_DEVICE_READ_CAP,
    MUX_CMD_PCI_DEVICE_CAP_ENABLE,
    MUX_CMD_PCI_DEVICE_CAP_ISENABLE,
    MUX_CMD_PCI_DEVICE_CAP_DISABLE,
    MUX_CMD_PCI_DEVICE_CAP_MSIX_GET_NIRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSIX_SET_NIRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSIX_SET_IRQ_ENTRY,
    MUX_CMD_PCI_DEVICE_CAP_MSIX_MASK_CTL,
    MUX_CMD_PCI_DEVICE_CAP_MSI_SET_NIRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSI_GET_NIRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSI_GET_IRQ_PEND,
    MUX_CMD_PCI_DEVICE_CAP_MSI_GET_IRQ_MASK,
    MUX_CMD_PCI_DEVICE_CAP_MSI_MASK_IRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSI_UNMASK_IRQ,
    MUX_CMD_PCI_DEVICE_CAP_MSI_MASK_IRQ_ENTRY,
    MUX_CMD_PCI_DEVICE_CAP_MSI_UNMASK_IRQ_ENTRY,
    MUX_CMD_QVM_ALLOC_IRQ,
    MUX_CMD_QVM_FREE_IRQ,
    MUX_CMD_LAST
} pci_mux_req_type_t;

/*
 ===============================================================================
 Data and flags
*/

typedef enum {
    pcimux_reqType_e_MANDATORY = 100,
    pcimux_reqType_e_ADVISORY,
    pcimux_reqType_e_UNSPECIFIED,

} pcimux_req_type_t;

typedef enum {
    PCI_MUX_DISCONNECTED,
    PCI_MUX_CONNECTED
} connection_state_t;

typedef enum {
    pcimux_capid_pmi = 0x1,
    pcimux_capid_slotid = 0x4,
    pcimux_capid_msi = 0x5,
    pcimux_capid_vend = 0x9,
    pcimux_capid_br_ssvid = 0xd,
    pcimux_capid_msix = 0x11,
    pcimux_capid_satacfg = 0x12,
    pcimux_capid_af = 0x13,
    pcimux_capid_pcie_aer = 0x1,
    pcimux_capid_pcie_sn = 0x3,
    pcimux_capid_pcie_rcec = 0x7,
    pcimux_capid_pcie = 0x10,
    pcimux_capid_pcie_vsec = 0x000B,
    pcimux_capid_pcie_ari = 0x000E,
    pcimux_capid_pcie_rbar = 0x0015

} pcimux_capid_t;

typedef struct pci_mux_irqmap_ {
    int             intr;
    union {
        uint32_t    pin;
        struct {
            uint64_t    addr;
            uint32_t    data;
        }           msg;
    };
} pci_mux_irqmap_t;

typedef enum {
    pcimux_irq_flags_e_NONE = 0,
    pcimux_irq_flags_e_CONTIG = ( 1u << 0 )
} pcimux_irq_flags_t;

#define PCIMUX_VID_ANY        (0xFFFFu)
#define PCIMUX_DID_ANY        (0xFFFFu)
#define PCIMUX_CCODE_ANY    (0xFFFFFFu)


/*
 ===============================================================================
 pci_mux_res_t

 Basic type for generic PCI API result
*/

typedef union pci_mux_res_ {
    pcimux_server_id_t id;
    pid_t              pid;
    bool               boolean;
    pcimux_devhdl_t    hdl;
    pcimux_caphdl_t    caphdl;
    pcimux_bdf_t       bdf;
    pcimux_cs_t        cs;
    pcimux_vid_t       vid;
    pcimux_did_t       did;
    pcimux_ssvid_t     ssvid;
    pcimux_revid_t     revid;
    pcimux_ccode_t     ccode;
    pcimux_hdr_type_t  hdr_type;
    pcimux_cmd_t       cmd;
    pcimux_stat_t      pci_stat;
    pcimux_latency_t   latency;
    pcimux_clsize_t    clsize;
    pcimux_irq_t       irq;
    uint32_t           irq_pend;
    uint32_t           irq_mask;
    int                cap_idx;
    pcimux_capid_t     capid;
    uint32_t           cap_msix_nirq;
    uint32_t           cap_msi_nirq;
    uint32_t           ret;
} pci_mux_res_t;


/*
 ===============================================================================
 pci_mux_connection_t

 Type which holds basic connection information
*/
typedef struct __attribute__( ( packed, aligned( 8 ) ) ) pci_mux_connection_ {
    int                 fd;
    int                 connectionID;   // Connection handle between client and mux
    uint8_t            *io_buffer;        // For incomming data
    char               *path;
    size_t              io_buffer_size;
    connection_state_t  state;
} pci_mux_connection_t;


/*
 ===============================================================================
 pci_mux_req_t

 Basic type representing a serialized PCI API request
*/
typedef struct __attribute__( ( packed, aligned( 8 ) ) ) pci_mux_req_ {
    size_t                len;             // request length
    size_t                xlen;             // extra length
    int                   connectionID;    // Connection ID identifies the client to the multiplexer, on regular commands this is to be patched in by pci_mux_command()
    pci_mux_req_type_t    type;
    pcimux_server_id_t    serverID;        // Destination server ID, to be supplied durring the build_mux_command_* phase
    bool                  global;          // Specific meaning of global in contingent on type
} pci_mux_req_t;

/* Generic reply structure */
typedef struct __attribute__( ( packed, aligned( 8 ) ) ) pci_mux_reply_ {
    pci_mux_req_t    hdr;
    pci_mux_res_t    result;
    pcimux_err_t     err;
} pci_mux_reply_t;


/*================== Basic API =====================*/

/* pci_mux_version
 *   Provides integer version number for the library and API
 *
 *   Returns:
 *     version number
 */
uint32_t pci_mux_version( void );


/* pci_mux_init
 *   Initializes and allocates connection context structure
 *
 * Arguments
 *   pathname - string indicating path to the pci connector resource manager
 *
 * Returns:
 *   Pointer to a new pci_mux_connection_t*
 *     or
 *   NULL
 */
pci_mux_connection_t * pci_mux_init( const char* const pathname );

/* Cleans up connection
 */
void pci_mux_fini( pci_mux_connection_t* hdl );

/* pci_mux_direct_connect
 *   Initializes direct connection to a pci connector instance.
 *   Opens a connection and sends a connection message.
 *
 * Arguments
 *   hdl - Connection handle from pci_mux_init()
 *
 * Returns:
 *     ENOENT invalid handle
 *     errno from open if open fails
 *     EALREADY if already open
 *     EINVAL unspecified failure
 *     EOK if successful
 */
int pci_mux_direct_connect( pci_mux_connection_t *hdl );

/* pci_mux_connect
 *   Initializes direct connection to a pci multiplexer  instance.
 *   Opens a connection and sends a connection message.
 *
 * Arguments
 *   hdl - Connection handle from pci_mux_init()
 *
 * Returns:
 *     ENOENT invalid handle
 *     errno from open if open fails
 *     EALREADY if already open
 *     EINVAL unspecified failure
 *     EOK if successful
 */
int pci_mux_connect( const pci_mux_connection_t *hdl );


/* pci_mux_disconnect
 *   Ends connection and frees up connector/multiplexer help PCI resources.
 *
 * Arguments
 *   hdl - Connection handle from pci_mux_init()
 * Returns:
 *   return value from disconnect message send
 *
 */
int pci_mux_disconnect( pci_mux_connection_t *hdl );

/* pci_mux_command
 *   Send command to the pci mux or connector and receives response
 *
 * Arguments
 *   hdl     - Connection handle from pci_mux_init()
 *   request - Request structure.  The request structure must begin with
 *             "pci_mux_req_t" as a header.  The real lenght of the request
 *             will be request.len + request.xlen.  Where request.len indicates
 *             the full lenght of the fixed sized structure with *request as a
 *             header and request.xlen is to be used for variable length data.
 *   result  - To receive pointer to the response data.  This is stored in memory
 *             owned by lib_mux.  Any data which needs to be retained should be
 *             copied out prior to any subsequent calls to pci_mux_command()
 *
 * Returns:
 *     errno if the MsgSend fails
 *       or
 *     api return value depending on the message type.
 *
 */
int pci_mux_command( pci_mux_connection_t *hdl, pci_mux_req_t *request, pci_mux_req_t **result );

/* device_find */
typedef struct req_device_find_ {
    pci_mux_req_t hdr;
    uint_t        idx;
    uint16_t      vid;
    uint16_t      did;
    uint32_t      classcode;
} req_device_find_t;
int build_mux_command_device_find( req_device_find_t *req, pcimux_server_id_t server_id, uint_t idx, uint16_t vid, uint16_t did, uint32_t classcode );

/* attach_flags_t mirrors pci_attachFlags_t from pci.h */
typedef enum {
    /*=== mutually exclusive flags ===*/
    ATTACH_SHARED = 0,
    ATTACH_EXCLUSIVE = 1,

    /*=== bitwise inclusive flags ===*/
    ATTACH_OWNER = ( 1u << 1 ),
    ATTACH_MULTI = ( 1u << 2 ),
    ATTACH_DETACH_DISCONNECT = ( 1u << 3 ),
    ATTACH_FULL_CONFIG_ACCESS = ( 1u << 4 ),
    ATTACH_SHARED_OWNER      = ( ATTACH_SHARED | ATTACH_OWNER ),
    ATTACH_MULTI_OWNER       = ( ATTACH_SHARED | ATTACH_OWNER | ATTACH_MULTI ),
    ATTACH_EXCLUSIVE_OWNER   = ATTACH_EXCLUSIVE | ATTACH_OWNER,
    ATTACH_DEFAULT           = ATTACH_OWNER,
} attach_flags_t;

/* attach */
typedef struct req_attach_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t   bdf;
    uint32_t      flags;
} req_attach_t;
typedef struct reply_attach_ {
    pci_mux_req_t    hdr;
    pcimux_err_t     err;
    pcimux_devhdl_t  hdl;
} reply_attach_t;
int build_mux_command_attach( req_attach_t *req, pcimux_bdf_t bdf, attach_flags_t flags );

/* detach */
typedef struct req_detach_ {
    pci_mux_req_t    hdr;
    pcimux_devhdl_t  hdl;
} req_detach_t;
int build_mux_command_detach( req_detach_t *req, pcimux_devhdl_t hdl );

/* read vid */
typedef struct req_read_vid_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t  bdf;
    uint32_t      flags;
} req_read_vid_t;

int build_mux_command_device_read_vid( req_read_vid_t *req, pcimux_bdf_t bdf );

/* read did */
typedef struct req_read_did_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_did_t;

int build_mux_command_device_read_did( req_read_did_t *req, pcimux_bdf_t bdf );

/* read ssvid */
typedef struct req_read_ssvid_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_ssvid_t;

int build_mux_command_device_read_ssvid( req_read_ssvid_t *req, pcimux_bdf_t bdf );

/* read revid */
typedef struct req_read_revid_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_revid_t;

int build_mux_command_device_read_revid( req_read_revid_t *req, pcimux_bdf_t bdf );

/* read ccode */
typedef struct req_read_ccode_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_ccode_t;
int build_mux_command_device_read_ccode( req_read_ccode_t *req, pcimux_bdf_t bdf );

/* read hdrType */
typedef struct req_read_hdrType_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_hdr_type_t;
int build_mux_command_device_read_hdrType( req_read_hdr_type_t *req, pcimux_bdf_t bdf );

/* read cmd */
typedef struct req_read_cmd_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_cmd_t;
int build_mux_command_device_read_cmd( req_read_cmd_t *req, pcimux_bdf_t bdf );

/* write cmd */
typedef struct req_write_cmd_ {
    pci_mux_req_t hdr;
    pcimux_devhdl_t  hdl;
    pcimux_cmd_t cmd;
} req_write_cmd_t;
int build_mux_command_device_write_cmd( req_write_cmd_t *req, pcimux_devhdl_t hdl, pcimux_cmd_t cmd );

/* read stat */
typedef struct req_read_stat_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_stat_t;
int build_mux_command_device_read_stat( req_read_stat_t *req, pcimux_bdf_t bdf );

/* read latency */
typedef struct req_read_latency_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_latency_t;
int build_mux_command_device_read_latency( req_read_latency_t *req, pcimux_bdf_t bdf );

/* read clsize */
typedef struct req_read_clsize_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_read_clsize_t;
int build_mux_command_device_read_clsize( req_read_clsize_t *req, pcimux_bdf_t bdf );

/* is multifunc */
typedef struct req_is_multi_func_ {
    pci_mux_req_t hdr;
    pcimux_bdf_t bdf;
} req_is_multi_func_t;
int build_mux_command_device_is_multi_func( req_is_multi_func_t *req, pcimux_bdf_t bdf );

/* device reset multifunc */
/* pcimux_resetType_e mirrors pci_resetType_e in pci.h */
typedef enum {
    pcimux_resetType_e_BUS = 1,    /* secondary bus reset */
    pcimux_resetType_e_FUNCTION = 2,    /* function level reset */
    pcimux_resetType_e_RST = 8,
    pcimux_resetType_e_PERST = pcimux_resetType_e_RST,
    pcimux_resetType_e_SEGMENT = 9,
    pcimux_resetType_e_hw_specific_first = 10
} pcimux_resetType_e;

/* reset */
typedef struct req_device_reset_ {
    pci_mux_req_t hdr;
    pcimux_devhdl_t  hdl;
    pcimux_resetType_e resetType;
} req_device_reset_t;

int build_mux_command_device_reset( req_device_reset_t *req, pcimux_devhdl_t hdl, pcimux_resetType_e resetType );

/* base address */

typedef uint64_t    pcimux_ba_val_t;
typedef int        int_t;

/* pcimux_asType_e mirrors pci_asType_e in pci.h */
typedef enum {
    /* pcimux_ba_t.type must be one of the following ... */
    pcimux_asType_e_NONE = 0,
    pcimux_asType_e_MEM,            /* memory */
    pcimux_asType_e_IO,            /* I/O */

} pcimux_asType_e;


/* pcimux_asAttr_e mirrors pci_asAttr_e in pci.h */
typedef enum {
    pcimux_asAttr_e_NONE = 0u,
    pcimux_asAttr_e_ALIGN_MEM_MIN = 4u,        /* memory has a minimum 16 byte alignment */
    pcimux_asAttr_e_ALIGN_IO_MIN = 2u,        /* I/O has a minimum 4 byte alignment */

    pcimux_asAttr_e_ALIGN = ( 0x3Fu << 0 ),
    /* The alignment value represents a 2^val shift. That is, a value of 5
     * represents an alignment requirement of 2^5 = 32 bytes. The maximum
     * alignment is 2^63 */

    /* a 2bit field occupying bits 15 and 14, encode the address space size as
     * 16, 32, or 64 bit. In general 16 << ((attr & pcimux_asAttr_e_BIT_MASK) >> 14) */
    pcimux_asAttr_e_BIT_MASK = ( 0x3u << 14 ),
    pcimux_asAttr_e_16BIT = ( ( 0u << 14 ) & pcimux_asAttr_e_BIT_MASK ),
    pcimux_asAttr_e_32BIT = ( ( 1u << 14 ) & pcimux_asAttr_e_BIT_MASK ),
    pcimux_asAttr_e_64BIT = ( ( 2u << 14 ) & pcimux_asAttr_e_BIT_MASK ),
    pcimux_asAttr_e_128BIT = ( ( 3u << 14 ) & pcimux_asAttr_e_BIT_MASK ),    /* not used */

    pcimux_asAttr_e_PREFETCH = ( 1u << 16 ),
    pcimux_asAttr_e_spare = ( 1u << 17 ),
    pcimux_asAttr_e_CONTIG = ( 1u << 18 ),
    pcimux_asAttr_e_EXPANSION_ROM = ( 1u << 19 ),
    pcimux_asAttr_e_ENABLED = ( 1u << 20 ),    /* applicable to expansion ROM */

    pcimux_asAttr_e_SHARED = ( 1u << 21 ),    /* otherwise reserved (applicable to slot aspace reservations) */

    /* the following attributes are used when calling pcimux_device_map_as() */
    pcimux_asAttr_e_INBOUND = ( 1u << 22 ),    /* transfers from PCI space to CPU space */
    pcimux_asAttr_e_OUTBOUND = ( 1u << 23 ),    /* transfers from CPU space to PCI space */

} pcimux_asAttr_e;

/* pci_ba_t mirrors pcimux_ba_t in pci.h */
typedef struct {
    pcimux_ba_val_t addr;
    uint64_t size;
    pcimux_asType_e type;
    pcimux_asAttr_e attr;
    int_t bar_num;
} pcimux_ba_t;

#ifndef NELEMENTS
#define NELEMENTS(x)    ((uint_t)(sizeof((x)) / sizeof((x)[0])))
#endif    /* NELEMENTS */

typedef struct req_read_ba_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    int_t             nba;
    pcimux_req_type_t reqType;
    int_t             bar_num[7];
} req_read_ba_t;

typedef struct __attribute__( ( packed, aligned( 8 ) ) ) reply_read_ba_ {
    pci_mux_req_t   hdr;
    pcimux_ba_t     ba[7];
    pcimux_err_t    err;
    int_t           nba;
} reply_read_ba_t;

int build_mux_command_device_read_ba( req_read_ba_t *req, pcimux_devhdl_t hdl, int nba, pcimux_req_type_t reqType );

/* map as */
typedef struct req_map_as_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    pcimux_ba_t       as;
} req_map_as_t;
typedef struct reply_map_as_ {
    pci_mux_req_t     hdr;
    pcimux_err_t      err;
    pcimux_ba_t       as_xlate;
} reply_map_as_t;
int build_mux_command_device_map_as( req_map_as_t *req, pcimux_devhdl_t hdl, pcimux_ba_t *as );

/* read irq */
typedef struct req_read_irq_ {
    pci_mux_req_t    hdr;
    pcimux_devhdl_t  hdl;
    int_t            nirq;
} req_read_irq_t;
typedef struct reply_read_irq_ {
    pci_mux_req_t     hdr;
    pcimux_err_t      err;
    int_t             nirq;
    pcimux_irq_t      irqs[];
} reply_read_irq_t;
int build_mux_command_device_read_irq( req_read_irq_t *req, pcimux_devhdl_t hdl, int_t nirq );

/* find capid next */
typedef struct req_find_capid_next_ {
    pci_mux_req_t     hdr;
    pcimux_bdf_t    bdf;
    pcimux_capid_t    capid;
    int                start_idx;
} req_find_capid_next_t;

int build_mux_command_device_find_capid_next( req_find_capid_next_t *req, pcimux_bdf_t bdf, pcimux_capid_t capid, int start_idx );

/* read capid */
typedef struct req_read_capid_ {
    pci_mux_req_t     hdr;
    pcimux_bdf_t    bdf;
    uint32_t        idx;
} req_read_capid_t;
int build_mux_command_device_read_capid( req_read_capid_t *req, pcimux_bdf_t bdf, uint32_t idx );

typedef struct req_find_capid_ {
    pci_mux_req_t   hdr;
    pcimux_bdf_t    bdf;
    pcimux_capid_t    capid;
} req_find_capid_t;
int build_mux_command_device_find_capid( req_find_capid_t *req, pcimux_bdf_t bdf, pcimux_capid_t capid );

typedef struct req_read_cap_ {
    pci_mux_req_t   hdr;
    pcimux_bdf_t    bdf;
    int             idx;
    pcimux_caphdl_t caphdl;
} req_read_cap_t;
int build_mux_command_device_read_cap( req_read_cap_t *req, pcimux_bdf_t bdf, pcimux_caphdl_t caphdl, int idx );

/* This command handled both pci_device_cfg_cap_enable and pci_device_cfg_cap_disable depending on the disable parameter */
typedef struct req_cap_enable_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    pcimux_req_type_t req_type;
    pcimux_caphdl_t   caphdl;
    bool              disable;
} req_cap_enable_t;
int build_mux_command_device_cap_enable( req_cap_enable_t *req, pcimux_devhdl_t hdl, pcimux_req_type_t req_type, pcimux_caphdl_t caphdl, bool disable );

typedef struct req_cap_isenable_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    pcimux_caphdl_t   caphdl;
} req_cap_isenable_t;
int build_mux_command_device_cap_isenable( req_cap_isenable_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl );


typedef struct req_cap_msix_get_nirq_ {
    pci_mux_req_t   hdr;
    pcimux_caphdl_t   caphdl;
} req_cap_msix_get_nirq_t;
int build_mux_command_device_cap_msix_get_nirq( req_cap_msix_get_nirq_t *req, pcimux_caphdl_t caphdl );

typedef struct req_cap_msix_set_nirq_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t          nirq_to_use;
} req_cap_msix_set_nirq_t;
int build_mux_command_device_cap_msix_set_nirq( req_cap_msix_set_nirq_t *req, pcimux_devhdl_t hdl,
    pcimux_caphdl_t caphdl, uint32_t nirq_to_use );

typedef struct req_cap_msix_set_irq_entry_ {
    pci_mux_req_t        hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t      caphdl;
    uint32_t             irq_entry;
    int_t                disposition;
} req_cap_msix_set_irq_entry_t;
int build_mux_command_device_cap_msix_set_irq_entry( req_cap_msix_set_irq_entry_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t irq_entry, int_t disposition );

/* This command handled cap_msix_mask_irq_entry, cap_msix_unmask_irq_entry, cap_msix_mask_irq_all, and cap_msix_unmask_irq_all */
typedef struct req_cap_msix_mask_control_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    pcimux_caphdl_t   caphdl;
    uint_t            irq_entry;
    bool              all;
    bool              mask;
} req_cap_msix_mask_control_t;
int build_mux_command_device_cap_msix_mask_control( req_cap_msix_mask_control_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t irq_entry, bool all, bool mask );

typedef struct req_cap_msi_set_nirq_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t          nirq_to_use;
} req_cap_msi_set_nirq_t;
int build_mux_command_device_cap_msi_set_nirq( req_cap_msi_set_nirq_t *req, pcimux_devhdl_t hdl,
    pcimux_caphdl_t caphdl, uint32_t nirq_to_use );

typedef struct req_cap_msi_get_nirq_ {
    pci_mux_req_t   hdr;
    pcimux_caphdl_t   caphdl;
} req_cap_msi_get_nirq_t;
int build_mux_command_device_cap_msi_get_nirq( req_cap_msi_get_nirq_t *req, pcimux_caphdl_t caphdl );

typedef struct req_cap_msi_get_irq_pend_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
} req_cap_msi_get_irq_pend_t;
typedef struct reply_get_irq_pend_ {
    pci_mux_req_t    hdr;
    pcimux_err_t    ret;
    uint32_t        irq_pend;
} reply_get_irq_pend_t;
int build_mux_command_device_cap_msi_get_irq_pend( req_cap_msi_get_irq_pend_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl );

typedef struct req_cap_msi_get_irq_mask_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
} req_cap_msi_get_irq_mask_t;
typedef struct reply_get_irq_mask_ {
    pci_mux_req_t    hdr;
    pcimux_err_t    ret;
    uint32_t        irq_mask;
} reply_get_irq_mask_t;
int build_mux_command_device_cap_msi_get_irq_mask( req_cap_msi_get_irq_mask_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl );

typedef struct req_cap_msi_mask_irq_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t        mask_irq;
} req_cap_msi_mask_irq_t;
int build_mux_command_device_cap_msi_mask_irq( req_cap_msi_mask_irq_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t mask_irq );

typedef struct req_cap_msi_unmask_irq_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t        mask_irq;
} req_cap_msi_unmask_irq_t;
int build_mux_command_device_cap_msi_unmask_irq( req_cap_msi_unmask_irq_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t mask_irq );

typedef struct req_cap_msi_mask_irq_entry_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t        irq_entry;
} req_cap_msi_mask_irq_entry_t;
int build_mux_command_device_cap_msi_mask_irq_entry( req_cap_msi_mask_irq_entry_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t irq_entry );

typedef struct req_cap_msi_unmask_irq_entry_ {
    pci_mux_req_t   hdr;
    pcimux_devhdl_t      hdl;
    pcimux_caphdl_t   caphdl;
    uint32_t        irq_entry;
} req_cap_msi_unmask_irq_entry_t;
int build_mux_command_device_cap_msi_unmask_irq_entry( req_cap_msi_unmask_irq_entry_t *req, pcimux_devhdl_t hdl, pcimux_caphdl_t caphdl, uint32_t irq_entry );


typedef struct req_cfg_read_ {
    pci_mux_req_t  hdr;
    pcimux_bdf_t   bdf;
    size_t         offset;
    uint8_t        width;
} req_cfg_read_t;
typedef struct reply_cfg_access_ {
    pci_mux_req_t     hdr;
    pcimux_err_t      err;
    uint64_t          val;
} reply_cfg_access_t;

int build_mux_command_device_cfg_rd( req_cfg_read_t *req, pcimux_bdf_t bdf, uint_t offset, int width );

typedef struct req_cfg_write_ {
    pci_mux_req_t    hdr;
    uint64_t         val;
    size_t           offset;
    pcimux_devhdl_t  hdl;
    uint8_t          width;
} req_cfg_write_t;
int build_mux_command_device_cfg_wr( req_cfg_write_t *req, pcimux_devhdl_t hdl, uint_t offset, int width, uint64_t val );

typedef struct req_qvm_irq_alloc_ {
    pci_mux_req_t       hdr;
    pcimux_devhdl_t     hdl;
    pcimux_irq_flags_t  flags;
    uint32_t            nirq;
} req_qvm_irq_alloc_t;
typedef struct reply_qvm_irq_alloc_ {
    pci_mux_req_t     hdr;
    pcimux_err_t      err;
    uint32_t          nirq;
    pci_mux_irqmap_t  irqmap[];
} reply_qvm_irq_alloc_t;
int build_mux_command_qvm_irq_alloc( req_qvm_irq_alloc_t *req, pcimux_devhdl_t hdl, pcimux_irq_flags_t flags, uint32_t nirq );


typedef struct req_qvm_irq_free_ {
    pci_mux_req_t     hdr;
    pcimux_devhdl_t   hdl;
    uint32_t          nirq;
    pci_mux_irqmap_t  irqmap[];
} req_qvm_irq_free_t;
int build_mux_command_qvm_irq_free( req_qvm_irq_free_t *req, pcimux_devhdl_t hdl, uint32_t nirq );


#endif    /* _PCI_MUX_H_ */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION( "$URL: http://svn.ott.qnx.com/product/pci/mainline/pci-multiplexer/lib_mux/public/pci/pci_mux.h $ $Rev: 1006974 $" )
#endif
