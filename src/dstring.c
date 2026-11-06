

#include "dstring.h"
#include <stdlib.h>
#include <string.h>



dstring *dstring_new(size_t initialSize) {
  dstring *dstr = malloc(sizeof(*dstr));

  dstr->buf = malloc(sizeof(*dstr->buf) * initialSize);
  dstr->size = initialSize;
  dstr->occupied = 0;

  return dstr;
}


void dstring_free(dstring *dstr) {
  free(dstr->buf);
  free(dstr);
}

dstring *dstring_append_resize(dstring *dstr, size_t newsize) {
  unsigned char *buf = realloc(dstr->buf, newsize);
  if (buf == nullptr) {
    return nullptr;
  }

  dstr->buf = buf;
  dstr->size = newsize;

  return dstr;
}

dstring *dstring_append_char(dstring *dstr, unsigned char ch){
  if (dstr->occupied >= dstr->size) {
    dstr = dstring_append_resize(dstr, dstr->size * 2);
  }
  if (dstr == nullptr) {
    return nullptr;
  }

  dstr->buf[dstr->occupied] = ch;
  dstr->occupied++;

  return dstr;
}


dstring *dstring_append_char_chunk(dstring *dstr, unsigned char *chunk, size_t size){
  memcpy(dstr->buf + dstr->occupied, chunk, size);
  dstr->occupied += size;
  return dstr;
}

char *dstring_buf_copy(dstring *dstr) {
  char *buf = malloc(sizeof(char) * (dstr->occupied + 1));
  for (size_t i = 0; i < dstr->occupied; i++) {
    buf[i] = (char)dstr->buf[i];
  } 
  buf[dstr->occupied] = '\0';

  return buf;
}
