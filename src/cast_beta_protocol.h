#ifndef NV_CAST_BETA_PROTOCOL_H
#define NV_CAST_BETA_PROTOCOL_H
#include <stdint.h>
#include <stddef.h>

#define NV_CAST_TOKEN_LEN 64
#define NV_CAST_ID_MAX 128
#define NV_CAST_FRAME_MAX 256

typedef enum {
  NV_CAST_LOAD, NV_CAST_PLAY, NV_CAST_PAUSE, NV_CAST_STOP, NV_CAST_SEEK
} NvCastAction;
typedef struct {
  uint64_t seq;
  uint64_t position_ms;
  NvCastAction action;
  char media_id[NV_CAST_ID_MAX + 1];
} NvCastCommand;

/* Validate one already-framed command. The caller must create a random,
 * short-lived pairing token and use a protected transport. Do not expose
 * this parser as an unauthenticated network endpoint. The caller authorizes
 * media_id against the active profile and updates last_seq only after the
 * command has been accepted. No URL, profile change or PIN bypass is allowed. */
int nv_cast_parse(const char *frame, size_t len,
                  const char token[NV_CAST_TOKEN_LEN], uint64_t last_seq,
                  NvCastCommand *out);
#endif
