/* *************************************************************************
 * *                                                                       *
 * *                      ROBERT BOSCH GMBH                                *
 * *                          STUTTGART                                    *
 * *                                                                       *
 * *          Alle Rechte vorbehalten - All rights reserved                *
 * *                                                                       *
 * *************************************************************************/

/*
 * doip_broker
 * -----------
 * GWM-specific sidecar daemon that handles DoIP UDP discovery packets
 * delivered to the limited broadcast address 255.255.255.255.
 *
 * Why this exists
 *   The Bosch ARA::DM DoIP server (Exe_Diag_App) opens its UDP discovery
 *   socket bound to a unicast address (172.16.2.60) and a subnet
 *   broadcast address (172.16.2.255), driven by the ARXML
 *   ethernetName=vlan2 setting. The kernel UDP demux therefore cannot
 *   deliver datagrams whose destination address is the limited
 *   broadcast (255.255.255.255) to the DM socket. Some test benches
 *   (notably "TC_Test_Tools_DoIP" used by GWM) only ever send Vehicle
 *   Identification Requests to 255.255.255.255, so without this
 *   broker the ECU is invisible to those testers.
 *
 * What it does
 *   1. Opens a UDP socket bound to 0.0.0.0:13400 with SO_REUSEADDR
 *      and SO_BROADCAST. Thanks to BSD strongest-match UDP demux,
 *      packets whose original destination is 172.16.2.60 or
 *      172.16.2.255 still go to DM (specific-bind), while packets
 *      whose destination is 255.255.255.255 are delivered to this
 *      INADDR_ANY socket (only match).
 *   2. Uses IP_RECVDSTADDR to read the ORIGINAL destination IP of
 *      each incoming datagram from the ancillary control message.
 *   3. If original_dst == 255.255.255.255 AND the DoIP payload type
 *      is one of the Vehicle Identification Request variants
 *      (0x0001 plain, 0x0002 with EID, 0x0003 with VIN), the broker
 *      verifies that the EID/VIN selector (if any) matches its own
 *      identity, then constructs a Vehicle Announcement / Vehicle
 *      Identification Response (payload type 0x0004) and sends it
 *      back from a separate reply socket bound to 172.16.2.60 so
 *      the response source IP is locked to the unicast address.
 *   4. Replies are passed through a continuous-fill token bucket
 *      (RATE_LIMIT_BURST / RATE_LIMIT_REFILL) to bound how much an
 *      attacker on the diag VLAN can amplify by flooding requests.
 *   5. The reply (tx) socket is opened lazily and re-opened on
 *      interface bounces. The main loop polls rx with a
 *      IFACE_POLL_MS timeout and uses getifaddrs() to detect
 *      whether reply_src_ip is currently bound to a local IPv4
 *      interface. When it is not (e.g. init_cpj_gwm.sh GAP_VAL=2
 *      destroys vlan2 during an OTA window) the tx socket is torn
 *      down and the broker silently drops incoming requests until
 *      the address comes back; sendto() failures with EADDRNOTAVAIL
 *      / ENETUNREACH / ENETDOWN / EHOSTUNREACH also force the same
 *      tear-down so we recover even if the interface bounces
 *      between two arrivals.
 *   6. Anything else (subnet broadcast, unicast, unrelated traffic)
 *      is silently ignored - DM handles it.
 *
 * What it deliberately does NOT do
 *   - It never modifies pf rules. The previous workaround in
 *     pf_doip_bcast.conf using rdr produced a bidirectional NAT that
 *     rewrote the response source back to 255.255.255.255, which
 *     testers reject. This daemon replaces that workaround entirely.
 *   - It does not handle TCP routing activation (port 13400/TCP).
 *     DM continues to own that.
 *
 * Configuration
 *   Reads /opt/app/diag_app/etc/doip_broker.conf if present.
 *   Falls back to compile-time defaults that match the ARXML
 *   prp_type1_MachineManifest.arxml SDG GID="DIA" block.
 *   File format (one key=value per line, '#' starts a comment):
 *       reply_src_ip   = 172.16.2.60
 *       eid_interface  = vlan2          # MAC of this iface used as EID
 *       logical_addr   = 0x113A         # 4410, ECU diag address
 *       vin            = 00000000000000000
 *       eid            =                # empty -> derive from eid_interface
 *       gid            = 00:00:00:00:00:00
 *       further_action = 0x00
 *   The defaults intentionally mirror the values that ARA::DM
 *   (Exe_Diag_App) would put into its own Vehicle Announcement,
 *   so a tester cannot distinguish broker / DM responses by content.
 */

#define _XOPEN_SOURCE 600

#include <arpa/inet.h>
#include <ctype.h>
#include <errno.h>
#include <net/if.h>
#include <net/if_dl.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <syslog.h>
#include <time.h>
#include <unistd.h>

#define DOIP_PORT                  13400
#define DOIP_PROTO_VER             0x02
#define DOIP_PROTO_VER_INV         0xFD
/* ISO 13400-2 Vehicle Identification request/response payload types. */
#define DOIP_PT_VEH_ID_REQ         0x0001  /* plain (no params)         */
#define DOIP_PT_VEH_ID_REQ_EID     0x0002  /* request with EID (6 B)    */
#define DOIP_PT_VEH_ID_REQ_VIN     0x0003  /* request with VIN (17 B)   */
#define DOIP_PT_VEH_ID_RESP        0x0004  /* Vehicle Announcement      */
#define DOIP_HEADER_LEN            8u
#define DOIP_VIN_LEN               17u
#define DOIP_EID_LEN               6u
#define DOIP_GID_LEN               6u
#define DOIP_VEH_ANN_PAYLOAD_LEN   (DOIP_VIN_LEN + 2 + DOIP_EID_LEN + DOIP_GID_LEN + 1)
#define DOIP_VEH_ANN_TOTAL_LEN     (DOIP_HEADER_LEN + DOIP_VEH_ANN_PAYLOAD_LEN)

#define DEFAULT_REPLY_SRC          "172.16.2.60"
#define DEFAULT_EID_IFACE          "vlan2"
#define DEFAULT_LOGICAL_ADDR       0x113Au   /* 4410, ARXML LOGICAL-ADDRESS */
#define DEFAULT_VIN                "00000000000000000"
#define DEFAULT_FURTHER            0x00u
#define DEFAULT_CONF_PATH          "/opt/app/diag_app/etc/doip_broker.conf"
#define IFACE_NAME_MAX             32

/* Token-bucket rate limit on broker replies. The broker is the only
 * responder for the limited broadcast path, so an attacker on
 * 172.16.2.0/24 (or a misconfigured device) flooding 0x0001 requests
 * could otherwise turn us into an amplifier. We refill at
 * RATE_LIMIT_REFILL replies per second with a burst depth of
 * RATE_LIMIT_BURST. Real testers send at most a handful of Vehicle
 * Identification Requests per session, so these defaults leave
 * comfortable headroom while bounding worst-case syslog/network load. */
#define RATE_LIMIT_BURST           10
#define RATE_LIMIT_REFILL          5

/* Poll interval (ms) for the reply-source-IP presence check. The
 * broker re-evaluates whether `reply_src_ip` is still bound to a
 * local interface every IFACE_POLL_MS while idle; if it disappears
 * (e.g. init_cpj_gwm.sh GAP_VAL=2 destroys vlan2 during an OTA
 * window) the tx socket is torn down and the broker silently drops
 * incoming requests until the address comes back. 2 s gives quick
 * recovery on vlan2 re-creation while keeping getifaddrs() overhead
 * negligible. */
#define IFACE_POLL_MS              2000

/* IP_RECVDSTADDR is BSD/QNX specific (option 7). */
#ifndef IP_RECVDSTADDR
#define IP_RECVDSTADDR 7
#endif

typedef struct {
    char     reply_src_ip[INET_ADDRSTRLEN];
    char     eid_interface[IFACE_NAME_MAX];
    int      eid_explicit;   /* non-zero if conf set "eid=..." explicitly */
    uint16_t logical_addr;
    uint8_t  vin[DOIP_VIN_LEN];
    uint8_t  eid[DOIP_EID_LEN];
    uint8_t  gid[DOIP_GID_LEN];
    uint8_t  further_action;
} broker_cfg_t;

static volatile sig_atomic_t g_stop = 0;

static void on_signal(int sig)
{
    (void)sig;
    g_stop = 1;
}

static void cfg_set_defaults(broker_cfg_t *cfg)
{
    memset(cfg, 0, sizeof(*cfg));
    snprintf(cfg->reply_src_ip,  sizeof(cfg->reply_src_ip),  "%s", DEFAULT_REPLY_SRC);
    snprintf(cfg->eid_interface, sizeof(cfg->eid_interface), "%s", DEFAULT_EID_IFACE);
    cfg->eid_explicit = 0;
    cfg->logical_addr = DEFAULT_LOGICAL_ADDR;
    memcpy(cfg->vin, DEFAULT_VIN, DOIP_VIN_LEN);
    /* EID will be filled at startup from MAC of cfg->eid_interface. The zero
     * default here is only used if both interface lookup fails and the
     * conf file does not provide an explicit eid override. */
    memset(cfg->eid, 0x00, DOIP_EID_LEN);
    memset(cfg->gid, 0x00, DOIP_GID_LEN);
    cfg->further_action = DEFAULT_FURTHER;
}

static int parse_hex_bytes(const char *in, uint8_t *out, size_t outlen)
{
    size_t got = 0;
    const char *p = in;
    while (*p && got < outlen) {
        while (*p && !isxdigit((unsigned char)*p)) ++p;
        if (!*p) break;
        if (!isxdigit((unsigned char)p[0]) || !isxdigit((unsigned char)p[1])) return -1;
        char buf[3] = { p[0], p[1], 0 };
        out[got++] = (uint8_t)strtoul(buf, NULL, 16);
        p += 2;
    }
    return (got == outlen) ? 0 : -1;
}

static void cfg_load_file(broker_cfg_t *cfg, const char *path)
{
    FILE *fp = fopen(path, "re");
    if (!fp) return;

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        char *hash = strchr(line, '#');
        if (hash) *hash = '\0';
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = line;
        char *val = eq + 1;
        while (*key && isspace((unsigned char)*key)) ++key;
        char *kend = key + strlen(key);
        while (kend > key && isspace((unsigned char)kend[-1])) *--kend = '\0';
        while (*val && isspace((unsigned char)*val)) ++val;
        char *vend = val + strlen(val);
        while (vend > val && isspace((unsigned char)vend[-1])) *--vend = '\0';
        if (!*key || !*val) continue;

        if (strcmp(key, "reply_src_ip") == 0) {
            snprintf(cfg->reply_src_ip, sizeof(cfg->reply_src_ip), "%s", val);
        } else if (strcmp(key, "eid_interface") == 0) {
            snprintf(cfg->eid_interface, sizeof(cfg->eid_interface), "%s", val);
        } else if (strcmp(key, "logical_addr") == 0) {
            cfg->logical_addr = (uint16_t)strtoul(val, NULL, 0);
        } else if (strcmp(key, "vin") == 0) {
            size_t n = strlen(val);
            if (n > DOIP_VIN_LEN) n = DOIP_VIN_LEN;
            memset(cfg->vin, '0', DOIP_VIN_LEN);
            memcpy(cfg->vin, val, n);
        } else if (strcmp(key, "eid") == 0) {
            if (parse_hex_bytes(val, cfg->eid, DOIP_EID_LEN) == 0) {
                cfg->eid_explicit = 1;
            }
        } else if (strcmp(key, "gid") == 0) {
            (void)parse_hex_bytes(val, cfg->gid, DOIP_GID_LEN);
        } else if (strcmp(key, "further_action") == 0) {
            cfg->further_action = (uint8_t)strtoul(val, NULL, 0);
        }
    }
    fclose(fp);
}

/* Look up the 6-byte MAC of the named interface via getifaddrs(). On
 * QNX/BSD a link-layer address is exposed as AF_LINK / sockaddr_dl.
 * Returns 0 on success and writes 6 bytes to mac_out, -1 otherwise. */
static int read_iface_mac(const char *ifname, uint8_t mac_out[DOIP_EID_LEN])
{
    if (!ifname || !*ifname) return -1;

    struct ifaddrs *list = NULL;
    if (getifaddrs(&list) != 0) return -1;

    int rc = -1;
    for (struct ifaddrs *ifa = list; ifa != NULL; ifa = ifa->ifa_next) {
        if (!ifa->ifa_addr || !ifa->ifa_name) continue;
        if (ifa->ifa_addr->sa_family != AF_LINK) continue;
        if (strcmp(ifa->ifa_name, ifname) != 0) continue;

        const struct sockaddr_dl *sdl = (const struct sockaddr_dl *)ifa->ifa_addr;
        if (sdl->sdl_alen < DOIP_EID_LEN) continue;

        memcpy(mac_out, LLADDR((struct sockaddr_dl *)sdl), DOIP_EID_LEN);
        rc = 0;
        break;
    }
    freeifaddrs(list);
    return rc;
}

static size_t build_vehicle_announcement(const broker_cfg_t *cfg, uint8_t *out)
{
    out[0] = DOIP_PROTO_VER;
    out[1] = DOIP_PROTO_VER_INV;
    out[2] = (uint8_t)((DOIP_PT_VEH_ID_RESP >> 8) & 0xFF);
    out[3] = (uint8_t)( DOIP_PT_VEH_ID_RESP       & 0xFF);
    uint32_t plen = DOIP_VEH_ANN_PAYLOAD_LEN;
    out[4] = (uint8_t)((plen >> 24) & 0xFF);
    out[5] = (uint8_t)((plen >> 16) & 0xFF);
    out[6] = (uint8_t)((plen >>  8) & 0xFF);
    out[7] = (uint8_t)( plen        & 0xFF);

    size_t off = DOIP_HEADER_LEN;
    memcpy(out + off, cfg->vin, DOIP_VIN_LEN);
    off += DOIP_VIN_LEN;
    out[off++] = (uint8_t)((cfg->logical_addr >> 8) & 0xFF);
    out[off++] = (uint8_t)( cfg->logical_addr       & 0xFF);
    memcpy(out + off, cfg->eid, DOIP_EID_LEN);
    off += DOIP_EID_LEN;
    memcpy(out + off, cfg->gid, DOIP_GID_LEN);
    off += DOIP_GID_LEN;
    out[off++] = cfg->further_action;
    return off;
}

static int open_rx_socket(void)
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        syslog(LOG_ERR, "doip_broker: rx socket() failed: %s", strerror(errno));
        return -1;
    }
    int on = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) != 0) {
        syslog(LOG_ERR, "doip_broker: SO_REUSEADDR failed: %s", strerror(errno));
        close(fd); return -1;
    }
    if (setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on)) != 0) {
        syslog(LOG_ERR, "doip_broker: SO_BROADCAST failed: %s", strerror(errno));
        close(fd); return -1;
    }
    if (setsockopt(fd, IPPROTO_IP, IP_RECVDSTADDR, &on, sizeof(on)) != 0) {
        /* Fatal: without the original dst we cannot distinguish 255.255.255.255
         * from the subnet broadcast that DM also receives, and we would risk
         * double responses. */
        syslog(LOG_ERR, "doip_broker: IP_RECVDSTADDR not supported: %s",
               strerror(errno));
        close(fd); return -1;
    }
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port        = htons(DOIP_PORT);
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        syslog(LOG_ERR, "doip_broker: bind 0.0.0.0:%d failed: %s",
               DOIP_PORT, strerror(errno));
        close(fd); return -1;
    }
    return fd;
}

static int open_tx_socket(const char *src_ip)
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        syslog(LOG_ERR, "doip_broker: tx socket() failed: %s", strerror(errno));
        return -1;
    }
    int on = 1;
    (void)setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port   = 0;
    if (inet_pton(AF_INET, src_ip, &addr.sin_addr) != 1) {
        syslog(LOG_ERR, "doip_broker: bad reply_src_ip '%s'", src_ip);
        close(fd); return -1;
    }
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        syslog(LOG_ERR, "doip_broker: tx bind %s failed: %s",
               src_ip, strerror(errno));
        close(fd); return -1;
    }
    return fd;
}

/* Continuous-fill token bucket: at any moment we hold at most
 * RATE_LIMIT_BURST tokens, refilled at RATE_LIMIT_REFILL per second.
 * Returns 1 if a token was consumed (caller may proceed), 0 on starve. */
static int rate_limit_ok(void)
{
    static struct timespec last = {0, 0};
    static double tokens = (double)RATE_LIMIT_BURST;

    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        /* Clock unavailable - fail open rather than blackholing legit
         * testers. The bucket simply does not enforce in this case. */
        return 1;
    }

    if (last.tv_sec != 0 || last.tv_nsec != 0) {
        double elapsed = (double)(now.tv_sec  - last.tv_sec)
                       + (double)(now.tv_nsec - last.tv_nsec) / 1.0e9;
        tokens += elapsed * (double)RATE_LIMIT_REFILL;
        if (tokens > (double)RATE_LIMIT_BURST) {
            tokens = (double)RATE_LIMIT_BURST;
        }
    }
    last = now;

    if (tokens >= 1.0) {
        tokens -= 1.0;
        return 1;
    }
    return 0;
}

/* Send the Vehicle Announcement.
 * Returns 0 on success, the errno value on failure so the caller can
 * distinguish "address gone" (EADDRNOTAVAIL / ENETUNREACH / ENETDOWN)
 * from generic transient errors and tear the tx socket down accordingly. */
static int send_response(int tx,
                         const struct sockaddr_in *src,
                         const uint8_t *resp, size_t resp_len,
                         uint16_t pt)
{
    ssize_t s = sendto(tx, resp, resp_len, 0,
                       (const struct sockaddr *)src, sizeof(*src));
    if (s < 0) {
        int e = errno;
        syslog(LOG_WARNING,
               "doip_broker: sendto %s:%u failed: %s",
               inet_ntoa(src->sin_addr), ntohs(src->sin_port),
               strerror(e));
        return e;
    }
    syslog(LOG_INFO,
           "doip_broker: replied %zd B to %s:%u "
           "(pt=0x%04X, orig_dst=255.255.255.255)",
           s, inet_ntoa(src->sin_addr), ntohs(src->sin_port), pt);
    return 0;
}

/* Check whether `ip_str` is currently assigned to any local IPv4
 * interface. Returns 1 if present, 0 if not, -1 on failure (treat
 * "failure" as "not present" - the caller will simply skip arming
 * the tx socket this round and try again next IFACE_POLL_MS). */
static int reply_src_ip_present(const char *ip_str)
{
    struct in_addr want;
    if (inet_pton(AF_INET, ip_str, &want) != 1) return -1;

    struct ifaddrs *ifap = NULL;
    if (getifaddrs(&ifap) != 0) return -1;

    int found = 0;
    for (struct ifaddrs *ia = ifap; ia != NULL; ia = ia->ifa_next) {
        if (ia->ifa_addr == NULL) continue;
        if (ia->ifa_addr->sa_family != AF_INET) continue;
        const struct sockaddr_in *sin =
            (const struct sockaddr_in *)ia->ifa_addr;
        if (sin->sin_addr.s_addr == want.s_addr) { found = 1; break; }
    }
    freeifaddrs(ifap);
    return found;
}

/* Centralises the `errno` -> "address has gone away" decision used
 * by the main loop to tear down the tx socket. Anything in this set
 * means another sendto() will keep failing the same way until we
 * close and re-bind the socket on a re-armed interface. */
static int tx_addr_gone(int e)
{
    return (e == EADDRNOTAVAIL || e == ENETUNREACH ||
            e == ENETDOWN      || e == EHOSTUNREACH);
}

/* Decide whether the request is one that we (the broker) should answer.
 * Implements the limited-broadcast subset of ISO 13400-2 §7.1.2:
 *   0x0001  Vehicle Identification Request               -> always reply
 *   0x0002  Vehicle Identification Request with EID      -> reply on EID match
 *   0x0003  Vehicle Identification Request with VIN      -> reply on VIN match
 * The buf/n pair is the raw datagram. Returns 1 if caller should reply,
 * 0 if the request must be silently ignored. */
static int should_reply(const broker_cfg_t *cfg,
                        const uint8_t *buf, size_t n,
                        uint16_t pt)
{
    if (n < DOIP_HEADER_LEN) return 0;
    if (buf[0] != DOIP_PROTO_VER || buf[1] != DOIP_PROTO_VER_INV) return 0;

    switch (pt) {
    case DOIP_PT_VEH_ID_REQ:
        return 1;

    case DOIP_PT_VEH_ID_REQ_EID:
        if (n < DOIP_HEADER_LEN + DOIP_EID_LEN) return 0;
        return memcmp(buf + DOIP_HEADER_LEN, cfg->eid, DOIP_EID_LEN) == 0;

    case DOIP_PT_VEH_ID_REQ_VIN:
        if (n < DOIP_HEADER_LEN + DOIP_VIN_LEN) return 0;
        return memcmp(buf + DOIP_HEADER_LEN, cfg->vin, DOIP_VIN_LEN) == 0;

    default:
        return 0;
    }
}

static int extract_orig_dst(const struct msghdr *msg, struct in_addr *dst)
{
    for (struct cmsghdr *cm = CMSG_FIRSTHDR(msg);
         cm != NULL;
         cm = CMSG_NXTHDR((struct msghdr *)msg, cm))
    {
        if (cm->cmsg_level == IPPROTO_IP && cm->cmsg_type == IP_RECVDSTADDR) {
            memcpy(dst, CMSG_DATA(cm), sizeof(*dst));
            return 0;
        }
    }
    return -1;
}

int main(int argc, char **argv)
{
    const char *cfg_path = (argc > 1) ? argv[1] : DEFAULT_CONF_PATH;

    openlog("doip_broker", LOG_PID | LOG_CONS, LOG_DAEMON);

    broker_cfg_t cfg;
    cfg_set_defaults(&cfg);
    cfg_load_file(&cfg, cfg_path);

    /* If the conf did not pin EID explicitly, derive it from the MAC of
     * the configured interface. This mirrors what ARA::DM does so the
     * Vehicle Announcement payloads from broker and DM are byte-identical. */
    if (!cfg.eid_explicit) {
        if (read_iface_mac(cfg.eid_interface, cfg.eid) == 0) {
            syslog(LOG_INFO,
                   "doip_broker: EID derived from %s MAC = "
                   "%02X:%02X:%02X:%02X:%02X:%02X",
                   cfg.eid_interface,
                   cfg.eid[0], cfg.eid[1], cfg.eid[2],
                   cfg.eid[3], cfg.eid[4], cfg.eid[5]);
        } else {
            syslog(LOG_WARNING,
                   "doip_broker: cannot read MAC of %s, EID stays zero",
                   cfg.eid_interface);
        }
    }

    syslog(LOG_INFO,
           "doip_broker starting: reply_src=%s eid_iface=%s logical=0x%04X conf=%s",
           cfg.reply_src_ip, cfg.eid_interface, cfg.logical_addr, cfg_path);

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_signal;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT,  &sa, NULL);

    /* Validate the reply source IP at startup so a typo in the conf
     * fails loud (and lands in init_cpj_gwm.sh's exponential backoff)
     * rather than silently sitting in the dormant branch forever. */
    {
        struct in_addr __probe;
        if (inet_pton(AF_INET, cfg.reply_src_ip, &__probe) != 1) {
            syslog(LOG_ERR,
                   "doip_broker: bad reply_src_ip '%s' in %s, exiting",
                   cfg.reply_src_ip, cfg_path);
            closelog();
            return EXIT_FAILURE;
        }
    }

    int rx = open_rx_socket();
    if (rx < 0) { closelog(); return EXIT_FAILURE; }

    /* tx is opened lazily, and re-opened whenever vlan2 (or whichever
     * interface owns reply_src_ip) bounces. -1 means dormant. */
    int tx = -1;

    uint8_t resp[DOIP_VEH_ANN_TOTAL_LEN];
    size_t  resp_len = build_vehicle_announcement(&cfg, resp);

    syslog(LOG_INFO,
           "doip_broker ready on 0.0.0.0:%d, response %zu bytes",
           DOIP_PORT, resp_len);

    /* One-shot startup hint if the reply source is not yet present;
     * subsequent transitions are logged inside the loop on each edge. */
    if (reply_src_ip_present(cfg.reply_src_ip) != 1) {
        syslog(LOG_NOTICE,
               "doip_broker: %s not present at startup, tx dormant "
               "until interface comes up",
               cfg.reply_src_ip);
    }

    while (!g_stop) {
        /* Top-of-loop: re-arm tx if the address has come back. We do
         * this both for the periodic-idle case (poll timed out) and
         * for the steady-traffic case (where poll never times out
         * but the interface might still bounce). getifaddrs() is
         * cheap enough on QNX that paying it once per loop iteration
         * - even on every received datagram - is fine. */
        if (tx < 0 && reply_src_ip_present(cfg.reply_src_ip) == 1) {
            tx = open_tx_socket(cfg.reply_src_ip);
            if (tx >= 0) {
                syslog(LOG_NOTICE,
                       "doip_broker: tx armed on %s",
                       cfg.reply_src_ip);
            }
        }

        struct pollfd pfd = { .fd = rx, .events = POLLIN, .revents = 0 };
        int pr = poll(&pfd, 1, IFACE_POLL_MS);
        if (pr < 0) {
            if (errno == EINTR) continue;
            syslog(LOG_ERR, "doip_broker: poll failed: %s",
                   strerror(errno));
            break;
        }
        if (pr == 0) {
            /* Idle: re-evaluate whether reply source is still present.
             * If it has gone away, tear tx down so we are dormant
             * during the OTA / GAP_VAL=2 window without crash-looping. */
            if (tx >= 0 && reply_src_ip_present(cfg.reply_src_ip) != 1) {
                syslog(LOG_NOTICE,
                       "doip_broker: %s no longer present, tx suspended",
                       cfg.reply_src_ip);
                close(tx);
                tx = -1;
            }
            continue;
        }
        if (!(pfd.revents & POLLIN)) continue;

        uint8_t buf[2048];
        struct sockaddr_in src;
        struct iovec  iov = { .iov_base = buf, .iov_len = sizeof(buf) };
        char          ctlbuf[CMSG_SPACE(sizeof(struct in_addr)) * 4];
        struct msghdr msg;
        memset(&msg, 0, sizeof(msg));
        msg.msg_name       = &src;
        msg.msg_namelen    = sizeof(src);
        msg.msg_iov        = &iov;
        msg.msg_iovlen     = 1;
        msg.msg_control    = ctlbuf;
        msg.msg_controllen = sizeof(ctlbuf);

        ssize_t n = recvmsg(rx, &msg, 0);
        if (n < 0) {
            if (errno == EINTR) continue;
            syslog(LOG_ERR, "doip_broker: recvmsg failed: %s", strerror(errno));
            break;
        }
        if (n < (ssize_t)DOIP_HEADER_LEN) continue;

        struct in_addr orig_dst;
        if (extract_orig_dst(&msg, &orig_dst) != 0) continue;

        /* Only act on the limited broadcast. The subnet broadcast and
         * unicast cases are still received by this socket only when
         * DM is absent; when DM is running the kernel delivers them
         * to DM's specific-bind sockets and we never see them here. */
        if (orig_dst.s_addr != htonl(INADDR_BROADCAST)) continue;

        uint16_t pt = (uint16_t)((buf[2] << 8) | buf[3]);
        if (!should_reply(&cfg, buf, (size_t)n, pt)) continue;

        /* tx still dormant (vlan2 down) - silently drop. The tester
         * will normally retry; by then the interface may be back. */
        if (tx < 0) continue;

        if (!rate_limit_ok()) {
            syslog(LOG_NOTICE,
                   "doip_broker: rate-limited reply to %s:%u (pt=0x%04X)",
                   inet_ntoa(src.sin_addr), ntohs(src.sin_port), pt);
            continue;
        }

        int sndrc = send_response(tx, &src, resp, resp_len, pt);
        if (sndrc != 0 && tx_addr_gone(sndrc)) {
            /* Interface went away mid-flow; tear tx down so the
             * top-of-loop re-arm logic owns recovery. */
            syslog(LOG_NOTICE,
                   "doip_broker: tx torn down (%s), waiting for re-arm",
                   strerror(sndrc));
            close(tx);
            tx = -1;
        }
    }

    syslog(LOG_INFO, "doip_broker stopping");
    close(rx);
    if (tx >= 0) close(tx);
    closelog();
    return EXIT_SUCCESS;
}
