
#include <arpa/inet.h>
#include <assert.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "requests.h"
#include "config.h"
#include "log.h"

#define AF_TO_STR(af) (af == AF_INET? "AF_INET": af == AF_INET6? "AF_INET6": "UNKNOWN")

static inline size_t drp_min(size_t a, size_t b) {
  if (a < b) {
    return a;
  }
  return b;
}
  
constexpr static size_t DNS_PACKET_MAX_SIZE = 65535;

static inline void * ip_address_wrapper_to_inaddr(struct ip_address_wrapper *addr) {
  assert(addr->af == AF_INET || addr->af == AF_INET6);
  return addr->af == AF_INET? (void*)&addr->addr.ipv4.sin_addr: (void*)&addr->addr.ipv6.sin6_addr;
}

static inline struct sockaddr * ip_address_wrapper_to_sockaddr(struct ip_address_wrapper *addr) {
  assert(addr->af == AF_INET || addr->af == AF_INET6);
  return addr->af == AF_INET? (struct sockaddr *)&addr->addr.ipv4: (struct sockaddr *)&addr->addr.ipv6;
}

static inline size_t ip_address_wrapper_sockaddr_size(struct ip_address_wrapper *addr) {
  assert(addr->af == AF_INET || addr->af == AF_INET6);
  return addr->af == AF_INET? sizeof(addr->addr.ipv4): sizeof(addr->addr.ipv6);
}

static inline void ip_address_init(struct ip_address_wrapper *addr, int af, uint16_t port) {
  assert(af == AF_INET || af == AF_INET6);
  switch (af) {
    case AF_INET:
      addr->af = AF_INET;
      addr->addr.ipv4.sin_family = AF_INET;
      addr->addr.ipv4.sin_port = htons(port);
      break;
    case AF_INET6:
      addr->af = AF_INET6;
      addr->addr.ipv6.sin6_family = AF_INET6;
      addr->addr.ipv6.sin6_port = htons(port);
      break;
    default:
      LOG_ERROR("Address family (af) is neither AF_INET, nor AF_INET6.\n");
      return;
  }
  return;
}

static inline int socket_connect(int af, int socktype, const char ip[static IP_ADDRESS_STR_LENGTH+1], uint16_t port, struct ip_address_wrapper *outAddr) {
  assert(af == AF_INET || af == AF_INET6);
  int sockfd = socket(af, socktype, 0);

  if (sockfd < 0) {
    LOG_ERROR("Failed to open a socket: \"%s\"\n", strerror(errno));
    return -1;
  }
  
  struct ip_address_wrapper addr;
  ip_address_init(&addr, af, port);
  
  int err = inet_pton(af, ip, ip_address_wrapper_to_inaddr(&addr));
  if (err == 0) {
    LOG_ERROR("Invalid ip address family (%s:%i) for the given address: \"%s\"\n", AF_TO_STR(af), af, ip);
    close(sockfd);
    return -2;
  }
  else if (err < 0) {
    LOG_ERROR("Failed to convert ip address from text to binary: %s\n", strerror(errno));
    close(sockfd);
    return -3;
  }
  
  err = connect(sockfd, ip_address_wrapper_to_sockaddr(&addr), ip_address_wrapper_sockaddr_size(&addr));

  if (err < 0) {
    LOG_ERROR("Failed to connect to a socket (%s:%u) : %s\n", ip, port, strerror(errno));
    close(sockfd);
    return -4;
  }

  *outAddr = addr;

  return sockfd;
}

int drp_requests_send_dns_request(int af, int socktype, const char ip[static IP_ADDRESS_STR_LENGTH + 1], uint16_t port, const uint8_t *msg, size_t length, uint8_t *buf, size_t bufsize) {
  assert(af == AF_INET || af == AF_INET6);
  assert(socktype == SOCK_DGRAM || socktype == SOCK_STREAM);
  
  struct ip_address_wrapper addr;
  int sockfd = socket_connect(af, socktype, ip, port, &addr);
  if (sockfd < 0) {
    return -1;
  }


  int sent = sendto(sockfd, msg, sizeof(msg[0]) * length, 0, ip_address_wrapper_to_sockaddr(&addr), ip_address_wrapper_sockaddr_size(&addr));
  if (sent < 0) {
    LOG_ERROR("Failed to send a DNS request: \"%s\"\n", strerror(errno));
    close(sockfd);
    return -1;
  }
  LOG_PRINT("Sent a DNS request to %s:%u\n", ip, port);


  socklen_t socklen = ip_address_wrapper_sockaddr_size(&addr);
  int recieved = recvfrom(sockfd, buf, drp_min(DNS_PACKET_MAX_SIZE, bufsize), 0, ip_address_wrapper_to_inaddr(&addr), &socklen);
  return recieved;
}

