#include "alloc.h"
#include "includes/hashmap.h"
#include "includes/page_allocator.h"
#include "includes/string_view.h"
#include <string.h>
#include <assert.h>
#include <value.h>

#define lisp_pair_get_field(target, field, o) \
  do {                                        \
    if (!lisp_value_is_pair(target))          \
      return LISP_ERROR_TYPE_MISMATCH;        \
    *(o) = (target).as.pair->field;           \
  } while (0);

#define lisp_pair_set_field(target, field, value) \
  do {                                            \
    if (!lisp_value_is_pair(pair))                \
      return LISP_ERROR_TYPE_MISMATCH;            \
    (target).as.pair->field = (value);            \
  } while (0);

uint8_t lisp_cons(struct lisp_allocator_t *allocator, struct lisp_value_t car, struct lisp_value_t cdr, struct lisp_value_t *out)
{
  struct lisp_pair_t *pair = lisp_alloc(allocator, LISP_ALLOC_PAIR, sizeof *pair, alignof(struct lisp_pair_t));
  if (pair == NULL)
  {
    return 1;
  }

  *pair = (struct lisp_pair_t){ .car = car, .cdr = cdr };
  *out  = (struct lisp_value_t){ .tag = lisp_tag_pair, .as.pair = pair };
  return 0;
}

uint8_t lisp_car(struct lisp_value_t v, struct lisp_value_t *out)
{
  lisp_pair_get_field(v, car, out)
  return 0;
}

uint8_t lisp_cdr(struct lisp_value_t v, struct lisp_value_t *out)
{
  lisp_pair_get_field(v, cdr, out)
  return 0;
}

uint8_t lisp_set_car(struct lisp_value_t pair, struct lisp_value_t car_value)
{
  lisp_pair_set_field(pair, car, car_value);
  return 0;
}

uint8_t lisp_set_cdr(struct lisp_value_t pair, struct lisp_value_t cdr_value)
{
  lisp_pair_set_field(pair, cdr, cdr_value);
  return 0;
}

uint8_t lisp_string(struct lisp_allocator_t *allocator, cstdx_string_view_t view, struct lisp_value_t *out)
{
  struct lisp_string_t *string = lisp_alloc(allocator, LISP_ALLOC_STRING, sizeof(*string), alignof(struct lisp_string_t));
  if (string == NULL)
  {
    return 1;
  }

  const char *base = "";
  if (view.len != 0)
  {
    char *bytes = lisp_alloc(allocator, LISP_ALLOC_BYTES, view.len, alignof(char));
    if (bytes == NULL)
    {
      lisp_free_sized(allocator, string, sizeof(*string), alignof(struct lisp_string_t));
      return 1;
    }

    memcpy(bytes, view.base, view.len);
    base = bytes;
  }

  *string = (struct lisp_string_t){ .sv.base = base, .sv.len = view.len };
  *out  = (struct lisp_value_t){ .tag = lisp_tag_string, .as.string = string };

  return 0;
}

#define SYMBOL_TABLE_SIZE 1024

static uint8_t lisp_symbol_new(struct lisp_allocator_t *allocator, cstdx_string_view_t name, struct lisp_value_t *out)
{
  struct lisp_symbol_t *symbol = lisp_alloc(allocator, LISP_ALLOC_SYMBOL, sizeof *symbol, alignof(struct lisp_symbol_t));
  if (symbol == NULL)
  {
    return 1;
  }

  struct lisp_value_t name_value;
  uint8_t err = lisp_string(allocator, name, &name_value);
  if (err != 0)
  {
    lisp_free_sized(allocator, symbol, sizeof *symbol, alignof(struct lisp_symbol_t));
    return err;
  }

  symbol->name = name_value.as.string;
  *out = (struct lisp_value_t){
    .tag = lisp_tag_symbol,
    .as.symbol = symbol,
  };
  
  return 0;
}

uint8_t lisp_symbol_table_init(struct lisp_symbol_table_t *table)
{
  size_t size = sizeof(struct cstdx_hash_bucket_t) * SYMBOL_TABLE_SIZE;
  uint8_t err = cstdx_page_alloc(&table->page_block, size);
  if (err != 0) return err;

  struct cstdx_hash_bucket_t *buckets = (struct cstdx_hash_bucket_t *) table->page_block.base;

  err = cstdx_hash_map_init(&table->map, buckets, SYMBOL_TABLE_SIZE);
  if (err != 0) return err;

  return 0;
}

uint8_t lisp_symbol_table_free(struct lisp_symbol_table_t *table)
{
  if (table->page_block.base != NULL)
  {
    return cstdx_page_free(&table->page_block);
  }

  return 0;
}

uint8_t lisp_intern(struct lisp_allocator_t *allocator, struct lisp_symbol_table_t *table, cstdx_string_view_t name, struct lisp_value_t *out)
{
  void *existing;
  if (cstdx_hash_map_get(&table->map, name, &existing))
  {
    *out = (struct lisp_value_t){
      .tag = lisp_tag_symbol,
      .as.symbol = existing,
    };
    return 0;
  }

  if (table->map.count >= table->map.capacity)
  {
    // TODO: Report this issue properly
    //       this just means the table is full. For now the size is going to be fixed, but in the future we need to ask for a new
    //       page and re-hash everything, maybe incrementally (as go does)
    return 1;
  }

  struct lisp_value_t symbol = {0};
  uint8_t err = lisp_symbol_new(allocator, name, &symbol);
  if (err != 0)
  {
    return err;
  }

  enum cstdx_hashmap_put_result_t result = cstdx_hash_map_put(
      &table->map, symbol.as.symbol->name->sv, symbol.as.symbol);

  assert(result == CSTDX_HASH_INSERTED);

  *out = symbol;
  return 0;
}
