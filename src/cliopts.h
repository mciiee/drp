#ifndef CLIOPTS_H
#define CLIOPTS_H

#include <netinet/in.h>
#include <stddef.h>
#include <stdint.h>
struct cli_options {
  char *ifname;
  char *configFilePath;
  size_t threadNum;
  char *ipv4;
  in_addr_t ipv4Addr;
  char *ipv6;
  struct in6_addr ipv6Addr;
  uint16_t port;
  bool help;
};
#endif
