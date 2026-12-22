#ifndef _KERNEL_ATOMIC_H
#define _KERNEL_ATOMIC_H

#include <stdatomic.h>
#include <kernel/types.h>
#include <compiler/attributes.h>

typedef struct atomic_s {
  _Atomic int counter;
} __aligned(__alignof(int)) atomic_t;

#define ATOMIC_INIT(i) { .counter = (i) }

static __always_inline void atomic_init_val(atomic_t *v, int i) 
{
  atomic_init(&v->counter, i);
}

static __always_inline int atomic_read(const atomic_t *v) 
{
  return atomic_load_explicit(&v->counter, memory_order_relaxed);
}

static __always_inline void atomic_set(atomic_t *v, int i) 
{
  atomic_store_explicit(&v->counter, i, memory_order_relaxed);
}

static __always_inline int atomic_read_acquire(const atomic_t *v) 
{
  return atomic_load_explicit(&v->counter, memory_order_acquire);
}

static __always_inline void atomic_set_release(atomic_t *v, int i) 
{
  atomic_store_explicit(&v->counter, i, memory_order_release);
}

static __always_inline void atomic_inc(atomic_t *v) 
{
  atomic_fetch_add_explicit(&v->counter, 1, memory_order_relaxed);
}

static __always_inline void atomic_dec(atomic_t *v) 
{
  atomic_fetch_sub_explicit(&v->counter, 1, memory_order_relaxed);
}

static __always_inline int atomic_inc_return(atomic_t *v) 
{
  return atomic_fetch_add_explicit(&v->counter, 1, memory_order_seq_cst) + 1;
}

static __always_inline int atomic_dec_return(atomic_t *v) 
{
  return atomic_fetch_sub_explicit(&v->counter, 1, memory_order_seq_cst) - 1;
}

static __always_inline u8 atomic_dec_and_test(atomic_t *v) 
{
  return atomic_dec_return(v) == 0;
}

static __always_inline int atomic_add_return(int i, atomic_t *v) 
{
  return atomic_fetch_add_explicit(&v->counter, i, memory_order_seq_cst) + i;
}

static __always_inline int atomic_xchg(atomic_t *v, int new_val) 
{
  return atomic_exchange_explicit(&v->counter, new_val, memory_order_seq_cst);
}

static __always_inline int atomic_cmpxchg(atomic_t *v, int expected, int desired) 
{
  atomic_compare_exchange_strong_explicit(
    &v->counter,
    &expected,
    desired,
    memory_order_seq_cst,
    memory_order_acquire
  );
  return expected;
}

static __always_inline u8 atomic_try_cmpxchg(atomic_t *v, int *expected, int desired) 
{
  return atomic_compare_exchange_strong_explicit(
    &v->counter,
    expected,
    desired,
    memory_order_seq_cst,
    memory_order_acquire
  );
}

#endif
