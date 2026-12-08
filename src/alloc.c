#include <vendor/cstdx/includes/slot_allocator.h>
#include <alloc.h>

struct lisp_allocation_header_t {
  enum lisp_alloc_kind_t kind;
  size_t                 payload_offset;
};

uint8_t lisp_allocator_init(struct lisp_allocator_t *allocator)
{
  uint8_t err = cstdx_slotted_arena_init(&allocator->small);
  if (err != 0)
  {
    return err;
  }

  err = cstdx_slotted_arena_init(&allocator->medium);
  if (err != 0)
  {
    // TODO: what to do with the error?
    cstdx_slotted_arena_free(&allocator->small);
    return err;
  }

  return 0;
}

uint8_t lisp_allocator_free(struct lisp_allocator_t *allocator)
{
  uint8_t err = cstdx_slotted_arena_free(&allocator->medium);
  if (err != 0)
  {
    return err;
  }

  return cstdx_slotted_arena_free(&allocator->medium);
}

void *lisp_alloc(struct lisp_allocator_t *allocator, enum lisp_alloc_kind_t kind, size_t bytes, size_t alignment)
{
  if (bytes == 0 || alignment == 0 || alignment > 64 || (alignment & (alignment - 1)) != 0)
  {
    return NULL;
  }

  size_t offset = ((sizeof(struct lisp_allocation_header_t) + alignment - 1) / alignment) * alignment;

  if (offset > 128 || bytes > 128 - offset)
  {
    return NULL;
  }

  size_t total = offset + bytes;
  struct cstdx_slotted_arena_t *arena = &allocator->small;
  if (total > 64)
  {
    arena = &allocator->medium;
  }

  uint8_t *slot = cstdx_slotted_arena_alloc(arena);
  if (slot == NULL)
  {
    return NULL;
  }

  struct lisp_allocation_header_t header = {0};

  header.kind = kind;
  header.payload_offset = offset;

  return slot + offset;
}
