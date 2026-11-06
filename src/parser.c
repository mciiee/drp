

#include <assert.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "parser.h"
#define DEBUG
#include "log.h"
#include "packet.h"
#include "dstring.h"

static inline uint16_t packet_value_offset(uint8_t *msg, size_t offset) {
  return ntohs(*(uint16_t *)(msg + offset));
}


static inline parsed_packet *ParsedPacket_alloc(void) {
  parsed_packet *packet = calloc(1, sizeof(*packet));
  return packet;
}

static inline void ParsedPacket_free(parsed_packet *packet) {
  free(packet);
}

static inline dns_question *DnsQuestion_alloc(size_t questionCount) {
  dns_question *questions = calloc(questionCount, sizeof(*questions));

  return questions;
}

static inline void DnsQuestion_free(dns_question *questions) {
  free(questions);
}

//static inline void printU8(uint8_t *msg, size_t num) {
//  for (size_t i = 0; i < num; i++) {
//    printf("%02x ", msg[i]);
//  }
//}

static inline size_t parse_single_dns_question(const packet * restrict packet, dns_question * restrict question, size_t offset) {
  // See RFC 1035
  constexpr uint8_t CHUNK_MAX_SIZE = 63;
  constexpr uint64_t DOMAIN_BUFFER_INIT_SIZE = 1024;
  dstring *domain = dstring_new(DOMAIN_BUFFER_INIT_SIZE);

  uint8_t chunkSize = packet->msg[offset];
  size_t i = 0;
  for (; packet->msg[i + offset] != 0; i += chunkSize + 1) {
    chunkSize = packet->msg[offset + i];
    assert(chunkSize <= CHUNK_MAX_SIZE);

    if (i != 0) {
      dstring_append_char(domain, '.');
    }
    dstring_append_char_chunk(domain, packet->msg + offset + i + 1, chunkSize);
  }
  
  question->name = dstring_buf_copy(domain);
  //LOG_PRINT("Question: \"%s\"\n", question->name);
  dstring_free(domain);

  return i + offset;
}

static inline dns_question *parse_dns_questions(const packet * packet, uint16_t questionCount) {
  size_t offset = DNS_HEADER_QUESTIONS_OFFSET;
  dns_question *questions = DnsQuestion_alloc(questionCount);
  for (uint16_t i = 0; i < questionCount; i++) {
    offset = parse_single_dns_question(packet, &questions[i], offset);
    questions[i].type = packet_value_offset(packet->msg, offset + 1);
    questions[i].class = packet_value_offset(packet->msg, offset + 3);
    offset += 3;
  }

  return questions;
}


void drp_parser_dns_question_free(dns_question *const question) {
  DnsQuestion_free(question);
}

void drp_parser_parsed_packet_free(parsed_packet *const packet) {
  ParsedPacket_free(packet);
}

parsed_packet *drp_parser_parse_packet(const packet * restrict packet) {
  parsed_packet *const pp = ParsedPacket_alloc();
  pp->transactionId = packet_value_offset(packet->msg, DNS_HEADER_TRANSACTION_ID_OFFSET);
  //LOG_PRINT("Transaction id: %u\n", pp->transactionId);
  pp->flags = packet_value_offset(packet->msg, DNS_HEADER_FLAGS_OFFSET);
  //LOG_PRINT("Flags: 0x%04x (%u)\n", pp->flags, pp->flags);
  pp->questionCount = packet_value_offset(packet->msg, DNS_HEADER_NUMBER_OF_QUESTIONS_OFFSET);
  //LOG_PRINT("Question count: 0x%04x (%u)\n", pp->questionCount, pp->questionCount);
  pp->answers = packet_value_offset(packet->msg, DNS_HEADER_NUMBER_OF_ANSWERS_OFFSET);
  //LOG_PRINT("Answers: 0x%04x (%u)\n", pp->answers, pp->answers);
  pp->authorityRRs = packet_value_offset(packet->msg, DNS_HEADER_NUMBER_OF_AUTHORITY_RRS_OFFSET);
  //LOG_PRINT("Authority RRs: 0x%04x\n", pp->authorityRRs);
  pp->additionalRRs = packet_value_offset(packet->msg, DNS_HEADER_NUMBER_OF_ADDITIONAL_RRS_OFFSET);
  //LOG_PRINT("Additional RRs: 0x%04x\n", pp->authorityRRs);

  pp->questions = parse_dns_questions(packet, pp->questionCount);
  //for (size_t i = 0; i < pp->questionCount; i++) {
  //  LOG_PRINT("Question: \"%s\", type: %u, class: %u\n", pp->questions->name, pp->questions->type, pp->questions->class);
  //}
  return pp;
}
