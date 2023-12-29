#include "cur_time.h"


//#ifdef __cplusplus
//extern "C" {
//#endif

u32 cur_millisecond = 0;

//#ifdef __cplusplus
//} // extern "C"
//#endif

extern "C" void incCurMillisecondOnInterrupt()
{
  ++cur_millisecond;
}
