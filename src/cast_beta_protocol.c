#include "cast_beta_protocol.h"
#include <string.h>
#include <stdint.h>

#define MAX_POSITION_MS UINT64_C(604800000)

static int hexchar(unsigned char c) {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
}
static int parse_u64(const char *s, uint64_t *value) {
  uint64_t v = 0;
  if (!*s) return 0;
  for (; *s; s++) {
    unsigned char c = (unsigned char)*s;
    if (c < '0' || c > '9' || v > (UINT64_MAX - (c - '0')) / 10) return 0;
    v = v * 10 + (c - '0');
  }
  *value = v;
  return 1;
}
static int idchar(unsigned char c) {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
    (c >= 'A' && c <= 'Z') || c == '.' || c == '_' || c == '-' || c == ':';
}
int nv_cast_parse(const char *frame, size_t len,
                  const char token[NV_CAST_TOKEN_LEN], uint64_t last_seq,
                  NvCastCommand *out) {
  char buf[NV_CAST_FRAME_MAX+1], *part[6];
  NvCastCommand cmd = {0};
  size_t count = 1;
  unsigned diff = 0, valid = 1;
  if (!frame || !token || !out || !len || len > NV_CAST_FRAME_MAX) return 0;
  for (size_t i = 0; i < len; ++i)
    if ((unsigned char)frame[i] < 32 || (unsigned char)frame[i] > 126) return 0;
  memcpy(buf, frame, len); buf[len] = 0;
  part[0] = buf;
  for (size_t i = 0; i < len; ++i) {
    if (buf[i] != ' ') continue;
    if (!i || i + 1 == len || buf[i-1] == 0 || count == 6) return 0;
    buf[i] = 0;
    part[count++] = &buf[i+1];
  }
  if (count < 4 || strcmp(part[0], "NVCAST1") || strlen(part[1]) != NV_CAST_TOKEN_LEN) return 0;
  for (size_t i = 0; i < NV_CAST_TOKEN_LEN; ++i) {
    valid &= (unsigned)hexchar((unsigned char)token[i]);
    diff |= (unsigned char)part[1][i] ^ (unsigned char)token[i];
  }
  if (!valid || diff || !parse_u64(part[2], &cmd.seq) || cmd.seq <= last_seq) return 0;
  if (!strcmp(part[3], "LOAD")) {
    if (count != 6) return 0;
    size_t n = strlen(part[4]);
    if (!n || n > NV_CAST_ID_MAX) return 0;
    for (size_t i = 0; i < n; ++i) if (!idchar((unsigned char)part[4][i])) return 0;
    if (!parse_u64(part[5], &cmd.position_ms) || cmd.position_ms > MAX_POSITION_MS) return 0;
    memcpy(cmd.media_id, part[4], n+1);
    cmd.action = NV_CAST_LOAD;
  } else if (!strcmp(part[3], "SEEK")) {
    if (count != 5 || !parse_u64(part[4], &cmd.position_ms) || cmd.position_ms > MAX_POSITION_MS) return 0;
    cmd.action = NV_CAST_SEEK;
  } else {
    if (count != 4) return 0;
    if (!strcmp(part[3], "PLAY")) cmd.action = NV_CAST_PLAY;
    else if (!strcmp(part[3], "PAUSE")) cmd.action = NV_CAST_PAUSE;
    else if (!strcmp(part[3], "STOP")) cmd.action = NV_CAST_STOP;
    else return 0;
  }
  *out = cmd;
  return 1;
}
