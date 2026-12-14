#include "http.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void malloc_check(void *ptr) {
  if (ptr == NULL) {
    fprintf(stderr, "OOM\n");
    exit(1);
  }
  return;
}

string_t *string_init(string_t *s) {
  s->cap = 64;
  s->len = 0;
  s->buf = malloc(s->cap * sizeof(char));
  malloc_check(s->buf);
  s->buf[0] = '\0';
  return s;
}

size_t write_cb(void *contents, size_t size, size_t nmemb, void *userdata) {
  size_t totalsize = size * nmemb;
  string_t *mem = userdata;
  while (mem->len + totalsize + 1 > mem->cap) {
    mem->cap *= 2;
  }
  mem->buf = realloc(mem->buf, mem->cap);
  malloc_check(mem->buf);
  memcpy(mem->buf + mem->len, contents, totalsize);
  mem->len += totalsize;
  mem->buf[mem->len] = '\0';
  return totalsize;
}

string_t *get_joke() {
  string_t *joke;
  joke = malloc(sizeof(string_t));
  malloc_check(joke);
  string_init(joke);
  struct curl_slist *headers = NULL;
  headers = curl_slist_append(headers, "Accept: text/plain");
  CURL *curl = curl_easy_init();
  if (curl == NULL) {
    fprintf(stderr, "sans didnt even agree to make a joke :(\n");
    exit(1);
  }
  curl_easy_setopt(curl, CURLOPT_URL, "https://icanhazdadjoke.com");
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)joke);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
  curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 30L);

  CURLcode res = curl_easy_perform(curl);
  if (res != CURLE_OK) {
    fprintf(stderr, "sans couldnt think of a joke :(\n");
    exit(1);
  }
  curl_easy_cleanup(curl);
  return joke;
}
void freeall() {
  // kernel will do the job since we're exiting immediately after.
  return;
}
