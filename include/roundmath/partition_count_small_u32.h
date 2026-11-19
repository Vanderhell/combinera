#ifndef RM_PARTITION_COUNT_SMALL_U32_H
#define RM_PARTITION_COUNT_SMALL_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return p(n), the number of unordered positive integer partitions, for n<=127. */
bool pc_partition_count_small_u32(uint32_t n, uint32_t *count);
#endif
