#include <stddef.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Characterize the OpenOrbis headers that prompted the workaround.
static_assert(offsetof(sockaddr_storage, ss_family) == 0, "unexpected storage layout");
static_assert(offsetof(sockaddr_in, sin_family) == 1, "unexpected IPv4 layout");
static_assert(offsetof(sockaddr_in6, sin6_family) == 1, "unexpected IPv6 layout");

#include "ps4_sockaddr_compat.h"

// Moonlight reads sockaddr_storage::ss_family after writing sockaddr_in[6].
static_assert(offsetof(sockaddr_storage, ss_family) == offsetof(sockaddr_in, sin_family),
              "IPv4 family must be read at its actual offset");
static_assert(offsetof(sockaddr_storage, ss_family) == offsetof(sockaddr_in6, sin6_family),
              "IPv6 family must be read at its actual offset");
