#ifndef PACKET_H
#define PACKET_H

#include <netinet/in.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/socket.h>

typedef struct packet {
  struct sockaddr_in clientAddr;
  uint8_t *msg;
  size_t size;
  socklen_t clientAddrSize;
  int fd;
} packet;

packet *drp_packet_copy_message(uint8_t *buffer, size_t bufferSize, int fd, struct sockaddr_in addr, socklen_t addrSize);
void drp_packet_free(packet *packet);
#endif
