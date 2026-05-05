B-Tree library

Two flavors included for learning and practice:

- `b_tree_simple.c` — memorizable, easy-to-follow implementation with detailed comments.
- `b_tree_optimized.c` — more compact and performance-minded version using small optimizations like `memmove`.

Layout:

- `src/` — implementation and header
- `examples/` — small example usage
- `tests/` — simple tests

Build:

Run `make` in this directory to build example and tests.

API (see src/b_tree.h): create, insert, search, traverse, free
