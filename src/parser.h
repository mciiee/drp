#ifndef PARSER_H
#define PARSER_H

#include <netinet/in.h>
#include <stdatomic.h>
#include <stdint.h>

#include "packet.h"


#define ETHERNET_ETHERTYPE_OFFSET 12
#define VLAN_HEADER_SIZE 4
#define ETHERNET_HEADER_SIZE 14

#define UDP_HEADER_SIZE 8
#define UDP_SRC_PORT_OFFSET 0
#define UDP_DST_PORT_OFFSET 2


#define TCP_SRC_PORT_OFFSET 0
#define TCP_DST_PORT_OFFSET 2



constexpr uint8_t IPv4_PROTOCOL_OFFSET = 9;
constexpr uint8_t IPv4_SRC_ADDRESS_OFFSET = 12;
constexpr uint8_t IPv4_DST_ADDRESS_OFFSET = 16;


constexpr uint32_t IPv6_HEADER_SIZE = 40;
constexpr uint16_t IPv6_NEXT_HEADER_OFFSET = 6;
constexpr uint8_t IPv6_SRC_ADDRESS_OFFSET = 8;
constexpr uint8_t IPv6_DST_ADDRESS_OFFSET = 24;


constexpr uint8_t DNS_HEADER_TRANSACTION_ID_OFFSET = 0;
constexpr uint8_t DNS_HEADER_FLAGS_OFFSET = 2;
constexpr uint8_t DNS_HEADER_NUMBER_OF_QUESTIONS_OFFSET = 4;
constexpr uint8_t DNS_HEADER_NUMBER_OF_ANSWERS_OFFSET = 6;
constexpr uint8_t DNS_HEADER_NUMBER_OF_AUTHORITY_RRS_OFFSET = 8;
constexpr uint8_t DNS_HEADER_NUMBER_OF_ADDITIONAL_RRS_OFFSET = 10;

constexpr uint8_t DNS_HEADER_QUESTIONS_OFFSET = 12;

enum L3Protocol: uint8_t {
  PROCOTOL_UNKNOWN = 0x0,
  PROTOCOL_ICMP = 0x1,
  PROTOCOL_IGMP = 0x2,
  PROTOCOL_TCP = 0x6,
  PROTOCOL_UDP = 0x11,
  PROTOCOL_OSPF = 0x59,
  PROTOCOL_SCTP = 0x84,
  PROTOCOL_ICMPv6 = 0x3a,
};

enum L2Protocol: uint16_t {
  PROTOCOL_UNKNOWN = 0x0,
  PROTOCOL_IPV4 = 0x0800,
  PROTOCOL_IPV6 = 0x86dd,
  PROTOCOL_ARP = 0x0806,
  VLAN_TAG = 0x8100, 
  DOUBLE_VLAN_TAG = 0x88a8
};

// struct IPv4Addresses {
//   uint32_t src_ip;
//   uint32_t dst_ip;
// };
//
//
// struct IPv6Addresses {
//   struct in6_addr src_ip;
//   struct in6_addr dst_ip;
// };
//
// union Addresses {
//   struct IPv4Addresses ipv4;
//   struct IPv6Addresses ipv6;
// };

enum DnsQType: uint16_t {
  QTYPE_A = 1,
  QTYPE_NS= 2,
  QTYPE_CNAME = 5,
  QTYPE_SOA = 6,
  QTYPE_PTR = 12,
  QTYPE_MX = 15,
  QTYPE_AAAA = 28,
  QTYPE_SRV = 33,
  QTYPE_ANY = 255,
};

enum DnsQClass: uint16_t {
  IN = 0x0001,
};

typedef struct dns_question {
  char *name;
  enum DnsQType type;
  uint16_t class;
} dns_question ;

typedef struct parsed_packet {
  uint16_t transactionId;
  uint16_t flags; 
  uint16_t questionCount;
  uint16_t answers;
  uint16_t authorityRRs;
  uint16_t additionalRRs;
  dns_question *questions;
} parsed_packet;

void drp_parser_dns_question_free(dns_question *question);
void drp_parser_parsed_packet_free(parsed_packet *const packet);
parsed_packet *drp_parser_parse_packet(const packet *packet);
#endif
