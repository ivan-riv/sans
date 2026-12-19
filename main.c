#include "http.h"
#include <stdio.h>
#include <stdlib.h>
// makes sans say a funny dad joke
/*
   \    _________
      ."         ".
     /             \
    |   __          |
    |  (_o) _ \__.  |
     \     /_\     /
     / -T-.___.-T- \
     \_ '-|_|_|-' _/
  .-' \'-_______-'/ '-.
 /   _ '-||---||-' _   \
|     \\ \\   // //     |
 -____// /|   |\ \\____-
   '-.--'-'---'-'--.-'
    /       .       \
    |       /\      |
    '______'  '_____'
    .-.  \     /   .-.
   (___\o'     'o_/___)


*/

size_t scuffedlen(char *str) {
  size_t len = 0;
  while (*str != '\0') {
    if ((*str & 0b11000000) != 0b10000000) {
      len++;
    }
    str++;
  }
  return len;
}

size_t splitstr(string_t *str) {
  char *start = str->buf;
  size_t index = 0;
  size_t lines = 1;
  while (*str->buf != '\0') {
    if (index > 40 && *str->buf == ' ') {
      *str->buf = '\n';
      lines++;
      index = 0;
    }
    str->buf++;
    index++;
  }
  str->buf = start;
  return lines;
}

void flatten(string_t *str) {
  char *start = str->buf;
  while (*str->buf != '\0') {
    if (*str->buf == '\n' || *str->buf == '\t' || *str->buf == '\r') {
      *str->buf = ' ';
    }
    str->buf++;
  }
  str->buf = start;
}

string_t **strtokenize(string_t *str, size_t lines) {
  string_t **strtoken;
  strtoken = malloc(lines * sizeof(string_t *));
  malloc_check(strtoken);
  char *start = str->buf;
  while (*str->buf != '\0') {
    if (*str->buf == '\n') {
      *str->buf = '\0';
    }
    str->buf++;
  }
  str->buf = start;
  // init strtokens
  for (size_t i = 0; i < lines; i++) {
    strtoken[i] = malloc(sizeof(string_t));
    malloc_check(strtoken[i]);
  }
  // should work, maybe.
  for (size_t i = 0; i < lines; i++) {
    strtoken[i]->buf = str->buf;
    while (*str->buf != '\0') {
      str->buf++;
    }
    str->buf++;
  }
  str->buf = start;
  return strtoken;
}
void lwrcase(string_t *str) {
  char *start = str->buf;
  while (*str->buf != '\0') {
    if (*str->buf >= 65 && *str->buf <= 90) {
      *str->buf += 32;
    }
    str->buf++;
  }
  str->buf = start;
}

int main() {
  string_t *joke = get_joke();
  lwrcase(joke);
  flatten(joke);
  size_t lines = splitstr(joke);
  string_t **tokens = strtokenize(joke, lines);
  size_t columns = scuffedlen(tokens[0]->buf);
  for (size_t i = 1; i < lines; i++) {
    if (scuffedlen(tokens[i]->buf) > columns) {
      columns = scuffedlen(tokens[i]->buf);
    }
  }
  printf(" ");
  for (size_t _ = 0; _ < columns + 2; _++) {
    printf("_");
  }
  printf("\n");
  // there's probably a better way to do this than if 1, else if 2 else
  if (lines == 1) {
    printf("< ");
    printf("%s", tokens[0]->buf);
    printf(" >\n");
  } else if (lines == 2) {
    size_t first_remaining = (columns + 2) - scuffedlen(tokens[0]->buf);
    size_t second_remaining = (columns + 2) - scuffedlen(tokens[1]->buf);
    printf("/ ");
    printf("%s", tokens[0]->buf);
    for (size_t i = 0; i < first_remaining; i++) {
      printf(" ");
    }
    printf("\\");
    printf("\n");

    printf("\\ ");
    printf("%s", tokens[1]->buf);
    for (size_t i = 0; i < second_remaining; i++) {
      printf(" ");
    }
    printf("/");
    printf("\n");
  } else {
    for (size_t i = 0; i < lines; i++) {
      size_t remaining = (columns + 2) - scuffedlen(tokens[i]->buf);

      if (i == 0) {
        printf("/ ");
        printf("%s", tokens[i]->buf);
        for (size_t i = 0; i < remaining; i++) {
          printf(" ");
        }
        printf("\\\n");
      } else if (i == lines - 1) {
        printf("\\ ");
        printf("%s", tokens[i]->buf);
        for (size_t i = 0; i < remaining; i++) {
          printf(" ");
        }
        printf("/\n");
      } else {
        printf("| ");
        printf("%s", tokens[i]->buf);
        for (size_t i = 0; i < remaining; i++) {
          printf(" ");
        }
        printf("|\n");
      }
    }
  }

  printf(" ");
  for (size_t _ = 0; _ < columns + 2; _++) {
    printf("-");
  }
  printf("\n");
  printf("   \\    _________\n      .\"         \".\n     /             \\\n   "
         " |   __          |\n    |  (_o) _ \\__.  |\n     \\     /_\\     /\n "
         "    / -T-.___.-T- \\\n     \\_ '-|_|_|-' _/\n  .-' \\'-_______-'/ "
         "'-.\n /   _ '-||---||-' _   \\\n|     \\\\ \\\\   // //     |\n "
         "-____// /|   |\\ \\\\____-\n   '-.--'-'---'-'--.-'\n    /       .    "
         "   \\\n    |       /\\      |\n    '______'  '_____'\n    .-.  \\    "
         " /   .-.\n   (___\\o'     'o_/___)\n");
  freeall(); // most important
  return 0;
}