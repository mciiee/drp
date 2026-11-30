#ifndef CLIOPTS_H
#define CLIOPTS_H

#include <stddef.h>
#include <stdint.h>
struct cli_options {
  char *ifname;
  char *configFilePath;
  size_t threadNum;
  char *ipv4;
  char *ipv6;
  uint16_t port;
  bool help;
};
#endif
