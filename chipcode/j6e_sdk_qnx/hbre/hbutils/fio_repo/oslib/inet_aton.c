#include "inet_aton.h"
#include <sys/socket.h>

int inet_aton(const char *cp, struct in_addr *inp)
{
	return inet_pton(AF_INET, cp, inp);
}
