#ifndef __PHYTOOL_H__
#define __PHYTOOL_H__

#include <sys/cdefs.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/bus.h>

#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/malloc.h>
#include <sys/mbuf.h>
#include <sys/module.h>
#include <sys/mutex.h>
#include <sys/rman.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <sys/taskqueue.h>
#include <net/bpf.h>
#include <net/if.h>
#include <net/ethernet.h>
#include <net/if_dl.h>
#include <net/if_media.h>
#include <net/if_types.h>
#include <net/if_var.h>

#include <machine/bus.h>
#include <if_dwceqosvar.h>
#include <dev/mii/mii.h>
#include <dev/mii/miivar.h>

#include <qnx/qnx_modload.h>

#include "dwceqos.h"
#include "dwceqos_if.h"
#include "dwceqos_ptp.h"
#include "dwceqos_pinctrl.h"

#include "miibus_if.h"

#include <netinet/udp.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <netinet/tcp.h>

#include <assert.h>
#define static_assert _Static_assert

#include <sys/sysctl.h>
int phytool_ioctl(struct ifnet *ifp, caddr_t data);

#endif
