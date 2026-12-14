#ifndef _LIB_MEMORY_H
#define _LIB_MEMORY_H

#define ALIGN_UP(num, alignment)    (((num) + (alignment - 1)) & ~(alignment - 1))
#define ALIGN_DOWN(num, alignment)  ((num) & ~(alignment - 1))
#define IS_ALIGNED(num, alignment)  (((num) % (alignment) == 0) ? 1 : 0)

#endif
