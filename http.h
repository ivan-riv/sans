#include <unistd.h>
typedef struct String {
  size_t len;
  size_t cap;
  char *buf;
} string_t;

void malloc_check(void *ptr);
void freeall();
string_t *string_init(string_t *s);
string_t *get_joke();
