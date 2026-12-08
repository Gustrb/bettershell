#ifndef LISP_ALLOC_H
#define LISP_ALLOC_H

#include <vendor/cstdx/includes/slot_allocator.h>
#include <stdint.h>
#include <stddef.h>

#define LISP_ALLOCATOR_SMALL_SLOT_SIZE  64
#define LISP_ALLOCATOR_MEDIUM_SLOT_SIZE 128

struct lisp_allocator_t {
  struct cstdx_slotted_arena_t small;
  struct cstdx_slotted_arena_t medium;
};

enum lisp_alloc_kind_t : uint8_t {
  LISP_ALLOC_PAIR,
};

struct lisp_allocation_header_t {
  enum lisp_alloc_kind_t kind;
  size_t                 payload_offset;
};

uint8_t lisp_allocator_init(struct lisp_allocator_t *allocator);
uint8_t lisp_allocator_free(struct lisp_allocator_t *allocator);

void *lisp_alloc(struct lisp_allocator_t *allocator, enum lisp_alloc_kind_t kind, size_t bytes, size_t alignment);

#endif
