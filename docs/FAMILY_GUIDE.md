# Functional guide

Combinera provides deterministic utilities for discrete mathematical and sequence operations.

- **Pairing functions:** map pairs of nonnegative integers to a single integer and recover pair coordinates within the documented domain.
- **Combinatorial ranking and counting:** count, rank, unrank, advance combinations, partitions, and derangements.
- **Permutations and cycles:** apply, compose, invert, and decompose small permutations; traverse a cycle representation.
- **Deterministic permutations:** affine and Feistel-based mappings for fixed-width domains.
- **Sequence generators:** LCG and LFSR steps, jumps, and reverse-step operations.
- **Polygonal numbers:** hexagonal and pentagonal number calculations.

Each operation has a dedicated public header and source file. Read [API Reference](API_REFERENCE.md) for actual declarations; input limits and error behavior must be taken from the individual header, implementation, and tests rather than inferred from the category name.
