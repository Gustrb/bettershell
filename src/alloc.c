#include <stddef.h>
#include <stdint.h>
#include <vendor/cstdx/includes/slot_allocator.h>
#include <alloc.h>
#include <string.h>


uint8_t lisp_allocator_init(struct lisp_allocator_t *allocator)
{
  uint8_t err = cstdx_slotted_arena_init_with_slot_size(&allocator->small, LISP_ALLOCATOR_SMALL_SLOT_SIZE);
  if (err != 0)
  {
    return err;
  }

  err = cstdx_slotted_arena_init_with_slot_size(&allocator->medium, LISP_ALLOCATOR_MEDIUM_SLOT_SIZE);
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

  return cstdx_slotted_arena_free(&allocator->small);
}

#define lisp_offset_of(alignment) (((sizeof(struct lisp_allocation_header_t) + alignment - 1) / alignment) * alignment)

void *lisp_alloc(struct lisp_allocator_t *allocator, enum lisp_alloc_kind_t kind, size_t bytes, size_t alignment)
{
  if (bytes == 0 || alignment == 0 || alignment > 64 || (alignment & (alignment - 1)) != 0)
  {
    return NULL;
  }

  size_t offset = lisp_offset_of(alignment);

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
  memcpy(slot, &header, sizeof header); 

  return slot + offset;
}

void lisp_free_sized(struct lisp_allocator_t *allocator, void *payload, size_t bytes, size_t alignment)
{
  size_t offset = lisp_offset_of(alignment);
  size_t total = offset + bytes;
  struct cstdx_slotted_arena_t *arena = &allocator->small;
  if (total > 64)
  {
    arena = &allocator->medium;
  }

  uint8_t *slot = (uint8_t *)payload - offset;
  cstdx_slotted_arena_free_slot(arena, slot);
}
