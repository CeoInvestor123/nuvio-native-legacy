#include "../src/cast_beta_protocol.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const char token[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
static int check(const char *body, uint64_t seq, NvCastCommand *out) {
  char frame[512];
  int n = snprintf(frame, sizeof frame, "NVCAST1 %s %s", token, body);
  return nv_cast_parse(frame, (size_t)n, token, seq, out);
}
int main(void) {
  NvCastCommand cmd;
  assert(check("1 LOAD demo:1 1200",0,&cmd));
  assert(cmd.action == NV_CAST_LOAD && cmd.position_ms == 1200 && !strcmp(cmd.media_id,"demo:1"));
  assert(check("2 SEEK 5000",1,&cmd) && cmd.action == NV_CAST_SEEK);
  assert(check("3 PLAY",2,&cmd) && cmd.action == NV_CAST_PLAY);
  assert(check("4 PAUSE",3,&cmd) && cmd.action == NV_CAST_PAUSE);
  assert(check("5 STOP",4,&cmd) && cmd.action == NV_CAST_STOP);
  assert(!check("5 STOP",5,&cmd));
  assert(!check("6 LOAD https://example.org/sample.mp4 0",5,&cmd));
  assert(!check("6 LOAD demo:1 18446744073709551616",5,&cmd));
  assert(!check("6 SEEK 604800001",5,&cmd));
  assert(!check("6 PLAY extra",5,&cmd));
  assert(!check("6  PLAY",5,&cmd));
  assert(!check("6 CHANGE_PROFILE",5,&cmd));
  assert(!check("6 LOAD demo:1 0\n",5,&cmd));
  assert(!nv_cast_parse("NVCAST1 bad 1 PLAY",18,token,0,&cmd));
  puts("cast_beta_protocol: all tests passed");
  return 0;
}
