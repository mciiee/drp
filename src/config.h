#ifndef CONFIG_H
#define CONFIG_H

#include <net/if.h>
#include <lua.h>
#include <netinet/in.h>
#include <stdatomic.h>
#include <stdint.h>

#ifndef IP_ADDRESS_STR_LENGTH
#define IP_ADDRESS_STR_LENGTH INET6_ADDRSTRLEN
#endif

enum DnsTransportProtocol: uint8_t {
  DNS_PROTO_UDP = 0,
  DNS_PROTO_TCP = 1
};

enum DnsIPVersion: uint8_t {
  DNS_PROTO_IPv4 = 0,
  DNS_PROTO_IPv6 = 1,
};

enum ConfigReloadResult {
  CRR_RESULT_ERR = -1,
  CRR_RESULT_OK = 0,
  CRR_RESULT_LOCKED = 1
};

typedef struct drp_dns_handler {
  char ifname[IFNAMSIZ];
  char ip[IP_ADDRESS_STR_LENGTH + 1];
  uint16_t port;
  enum DnsTransportProtocol proto;
  enum DnsIPVersion ipv;
} drp_dns_handler;



typedef struct drp_config {
  lua_State *state;
  struct in6_addr_t *ipv6Addr;
  in_addr_t ipv4Addr;
  atomic_flag ipv4Enable;
  atomic_flag ipv6Enable;
  atomic_flag lock;
} drp_config;

_Atomic(drp_config *) drp_config_get(void);
int drp_config_load(const char *filename);
enum ConfigReloadResult drp_config_reload(const _Atomic(drp_config *) config, const char *configPath);

// Assumes [handler->ip] is allocated
// Return [nullptr] on error
const drp_dns_handler *drp_config_lua_get_handler(const _Atomic(drp_config *) config, drp_dns_handler *const handler, const char *domain);
#endif
