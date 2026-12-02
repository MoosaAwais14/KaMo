#include <kernel/initcall.h>

#include <asm-generic/sections.h>

int do_initcalls(void)
{
  const initcall_t* call;
  int ret;

  for (call = (const initcall_t*)__initcall_start; call < (const initcall_t*)__initcall_end; call++) 
  {
    if (!call->func)
      continue;

    ret = call->func();

    if (ret != 0)
      return ret;
  }

  return 0;
}
