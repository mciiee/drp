#ifndef DSTRING_H
#define DSTRING_H

#include <stddef.h>
typedef struct dstring {
  unsigned char *buf;
  size_t occupied;
  size_t size;
} dstring;



dstring *dstring_new(size_t initialSize);
void dstring_free(dstring *dstr);
dstring *dstring_append_resize(dstring *dstr, size_t newsize);
dstring *dstring_append_char(dstring *dstr, unsigned char ch);
dstring *dstring_append_char_chunk(dstring *dstr, unsigned char *chunk, size_t size);
char *dstring_buf_copy(dstring *dstr);
#endif
