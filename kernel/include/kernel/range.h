#ifndef _KERNEL_RANGE_H
#define _KERNEL_RANGE_H

#include <kernel/address.h>
#include <compiler/attributes.h>

typedef struct range_s {
  addr_t start;
  addr_t end;
} range_t;

static __always_inline u64 range_len(const range_t* r1)
{
  if(r1->end < r1->start)
    return 0ULL;
  return (r1->end - r1->start) + 1;
}

static __always_inline u8 range_contains(const range_t* r1, const range_t* r2)
{
	return (r1->start <= r2->start) && (r1->end >= r2->end);
}

static __always_inline u8 range_overlaps(const range_t* r1, const range_t* r2)
{
	return (r1->start <= r2->end) && (r1->end >= r2->start);
}

#endif
