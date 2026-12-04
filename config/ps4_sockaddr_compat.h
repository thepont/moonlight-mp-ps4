// The OpenOrbis sockaddr_storage header places ss_family at byte zero,
// while its BSD sockaddr_in and sockaddr_in6 place the family at byte one
// after the length byte. Moonlight stores those addresses in sockaddr_storage.
// Include the system definitions before applying this alias so it only affects
// member accesses in the affected networking targets.
#ifndef MOONLIGHT_PS4_SOCKADDR_COMPAT_H
#define MOONLIGHT_PS4_SOCKADDR_COMPAT_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <stddef.h>

#ifdef __ORBIS__
#define ss_family __ss_padding[0]
#ifdef __cplusplus
static_assert(offsetof(struct sockaddr_storage, ss_family) == offsetof(struct sockaddr_in, sin_family),
              "OpenOrbis IPv4 socket family layout changed");
static_assert(offsetof(struct sockaddr_storage, ss_family) == offsetof(struct sockaddr_in6, sin6_family),
              "OpenOrbis IPv6 socket family layout changed");
#else
_Static_assert(offsetof(struct sockaddr_storage, ss_family) == offsetof(struct sockaddr_in, sin_family),
               "OpenOrbis IPv4 socket family layout changed");
_Static_assert(offsetof(struct sockaddr_storage, ss_family) == offsetof(struct sockaddr_in6, sin6_family),
               "OpenOrbis IPv6 socket family layout changed");
#endif
#endif

#endif
