#include "packet.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>


packet *drp_packet_copy_message(uint8_t *buffer, size_t bufferSize, int fd, struct sockaddr_in addr, socklen_t addrSize) {
  packet *packet = malloc(sizeof(*packet));
  packet->msg = malloc(sizeof(*buffer) * bufferSize);
  memcpy(packet->msg, buffer, bufferSize);
  packet->size = bufferSize;

  packet->fd = fd;

  packet->clientAddr = addr;
  packet->clientAddrSize = addrSize;

  return packet;
}

void drp_packet_free(packet *packet) {
  free(packet->msg);
  free(packet);
}

