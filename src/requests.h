#ifndef REQUESTS_H
#define REQUESTS_H

#include <netinet/in.h>

#include "config.h"
// TODO:
union SockIPAddress {
  struct sockaddr_in ipv4;
  struct sockaddr_in6 ipv6;
};

struct ip_address_wrapper {
  union SockIPAddress addr;
  int af;
};

int drp_requests_send_dns_request(int af, int socktype, const char ip[static IP_ADDRESS_STR_LENGTH + 1], uint16_t port, const uint8_t *msg, size_t length, uint8_t *buf, size_t bufsize);
#endif
