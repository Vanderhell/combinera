#ifndef COMBINERA_API_PARTITION_COUNT_SMALL_U32_H
#define COMBINERA_API_PARTITION_COUNT_SMALL_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return p(n), the number of unordered positive integer partitions, for n<=127. */
bool combinera_partition_count_small_u32(uint32_t n, uint32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* COMBINERA_API_PARTITION_COUNT_SMALL_U32_H */
