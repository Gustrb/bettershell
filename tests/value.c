#include "vendor/cstdx/includes/string_view.h"
#include <string.h>
#include <stdio.h>
#include <value.h>
#include <alloc.h>
#include <unity.h>
#include <unity_internals.h>

#include <limits.h>

#define epsilon 0.000001

void setUp(void) {}
void tearDown(void) {}

static void lisp_integer__can_build_an_integer_literal(void)
{
  struct lisp_value_t i = lisp_integer_new(10);

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_integer, i.tag);
  TEST_ASSERT_EQUAL_INT64(10, i.as.integer);

  i = lisp_integer_new(INT64_MAX);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_integer, i.tag);
  TEST_ASSERT_EQUAL_INT64(INT64_MAX, i.as.integer);

  i = lisp_integer_new(INT64_MIN);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_integer, i.tag);
  TEST_ASSERT_EQUAL_INT64(INT64_MIN, i.as.integer);
}

static void lisp_unsigned_integer__can_build_an_uint_literal(void)
{
  struct lisp_value_t i = lisp_uint_new(10);

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_uinteger, i.tag);
  TEST_ASSERT_EQUAL_UINT32(10, i.as.integer);

  i = lisp_uint_new(UINT32_MAX);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_uinteger, i.tag);
  TEST_ASSERT_EQUAL_UINT32(UINT32_MAX, i.as.unsigned_integer);

  i = lisp_uint_new(0);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_uinteger, i.tag);
  TEST_ASSERT_EQUAL_UINT32(0, i.as.unsigned_integer);

  i = lisp_uint_new(0x03BBu);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_uinteger, i.tag);
  TEST_ASSERT_EQUAL_UINT32(0x03BBu, i.as.unsigned_integer);
}

static void lisp_real__can_build_a_double_literal(void)
{
  struct lisp_value_t d = lisp_real_new(10.5);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_real, d.tag);
  TEST_ASSERT_DOUBLE_WITHIN(epsilon, 10.5, d.as.real);

  d = lisp_real_new(NAN);

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_real, d.tag);
  TEST_ASSERT_DOUBLE_IS_NAN(d.as.real);

  d = lisp_real_new(INFINITY);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_real, d.tag);
  TEST_ASSERT_DOUBLE_IS_INF(d.as.real);

  d = lisp_real_new(-INFINITY);
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_real, d.tag);
  TEST_ASSERT_DOUBLE_IS_NEG_INF(d.as.real);
}

static void lisp_bool__can_build_boolean_values(void)
{
  struct lisp_value_t b = lisp_true();
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_boolean, b.tag);
  TEST_ASSERT_EQUAL_UINT8(1, b.as.boolean);

  b = lisp_false();
  TEST_ASSERT_EQUAL_UINT8(lisp_tag_boolean, b.tag);
  TEST_ASSERT_EQUAL_UINT8(0, b.as.boolean);
}

static void lisp_nil__can_build_a_nil_value(void)
{
  struct lisp_value_t n = lisp_nil();

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_nil, n.tag);
}

static void lisp_unit__can_build_a_unit_value(void)
{
  struct lisp_value_t n = lisp_unit();

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_unit, n.tag);
}

static void lisp_value__can_be_checked(void)
{
  struct lisp_value_t a = lisp_integer_new(10);

  TEST_ASSERT_TRUE(lisp_value_is_integer(a));
  TEST_ASSERT_FALSE(lisp_value_is_real(a));
  TEST_ASSERT_FALSE(lisp_value_is_boolean(a));
  TEST_ASSERT_FALSE(lisp_value_is_uinteger(a));
  TEST_ASSERT_FALSE(lisp_value_is_nil(a));
  TEST_ASSERT_FALSE(lisp_value_is_unit(a));
}

static void lisp_value__can_build_a_pair(void)
{
  struct lisp_allocator_t a = {0};
  uint8_t err = lisp_allocator_init(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t tail = {0};
  err = lisp_cons(&a, lisp_integer_new(10), lisp_nil(), &tail);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t head = {0};
  err = lisp_cons(&a, lisp_real_new(10.5), tail, &head);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  TEST_ASSERT_TRUE(lisp_value_is_pair(tail));
  TEST_ASSERT_TRUE(lisp_value_is_pair(head));

  TEST_ASSERT_TRUE(lisp_value_is_integer(tail.as.pair->car));
  TEST_ASSERT_TRUE(lisp_value_is_nil(tail.as.pair->cdr));

  TEST_ASSERT_TRUE(lisp_value_is_real(head.as.pair->car));
  TEST_ASSERT_TRUE(lisp_value_is_pair(head.as.pair->cdr));

  TEST_ASSERT_EQUAL_INT64(10, tail.as.pair->car.as.integer);
  TEST_ASSERT_DOUBLE_WITHIN(0.000001, 10.5, head.as.pair->car.as.real);
  TEST_ASSERT_EQUAL_PTR(tail.as.pair, head.as.pair->cdr.as.pair);

  err = lisp_allocator_free(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);
}

static void lisp_pair__can_call_car_and_cadr(void)
{
  struct lisp_allocator_t a = {0};
  uint8_t err = lisp_allocator_init(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t tail = {0};
  err = lisp_cons(&a, lisp_integer_new(10), lisp_nil(), &tail);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t head = {0};
  err = lisp_cons(&a, lisp_real_new(10.5), tail, &head);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t car = {0};
  err = lisp_car(head, &car);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t cdr = {0};
  err = lisp_cdr(head, &cdr);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  TEST_ASSERT_TRUE(lisp_value_is_real(car));
  TEST_ASSERT_TRUE(lisp_value_is_pair(cdr));

  err = lisp_car(tail, &car);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  err = lisp_cdr(tail, &cdr);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  TEST_ASSERT_TRUE(lisp_value_is_integer(car));
  TEST_ASSERT_TRUE(lisp_value_is_nil(cdr));
  
  err = lisp_allocator_free(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);
}

static void lisp_pair__car_and_cdr_fail_on_non_pair_values(void)
{
  struct lisp_allocator_t a = {0};
  uint8_t err = lisp_allocator_init(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t aux = {0};
  err = lisp_car(lisp_integer_new(10), &aux);
  TEST_ASSERT_EQUAL_UINT8(LISP_ERROR_TYPE_MISMATCH, err);

  err = lisp_cdr(lisp_integer_new(10), &aux);
  TEST_ASSERT_EQUAL_UINT8(LISP_ERROR_TYPE_MISMATCH, err);

  err = lisp_allocator_free(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);
}

static void lisp_pair__mutating_a_pair_is_visible_through_its_copy(void)
{
  struct lisp_allocator_t a = {0};
  uint8_t err = lisp_allocator_init(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  struct lisp_value_t original = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_cons(&a, lisp_integer_new(42), lisp_nil(), &original));

  struct lisp_value_t copy = original;
  TEST_ASSERT_EQUAL_UINT8(0, lisp_set_car(copy, lisp_integer_new(99)));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_set_cdr(copy, lisp_integer_new(7)));

  struct lisp_value_t aux = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_car(original, &aux));
  TEST_ASSERT_TRUE(lisp_value_is_integer(aux));
  TEST_ASSERT_EQUAL_INT64(99, aux.as.integer);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_cdr(original, &aux));
  TEST_ASSERT_TRUE(lisp_value_is_integer(aux));
  TEST_ASSERT_EQUAL_INT64(7, aux.as.integer);
  
  err = lisp_allocator_free(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);
}

static void lisp_string__string_copies_source_bytes(void)
{  
  struct lisp_allocator_t a = {0};
  uint8_t err = lisp_allocator_init(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);

  char source[] = { 'a',  '\0', 'i' };
  const char expected[] = { 'a',  '\0', 'i' };
  cstdx_string_view_t sv = {
    .base = source,
    .len = sizeof(source),
  };

  struct lisp_value_t v = lisp_nil();
  TEST_ASSERT_EQUAL_UINT8(0, lisp_string(&a, sv, &v));
  TEST_ASSERT_TRUE(lisp_value_is_string(v));
  TEST_ASSERT_NOT_NULL(v.as.string);

  memset(source, 'x', sizeof(source));

  cstdx_string_view_t actual = v.as.string->sv;
  TEST_ASSERT_EQUAL_UINT64(sizeof(expected), actual.len);
  TEST_ASSERT_NOT_NULL(actual.base);
  TEST_ASSERT_EQUAL_MEMORY(expected, actual.base, sizeof expected);

  err = lisp_allocator_free(&a);
  TEST_ASSERT_EQUAL_UINT8(0, err);
}

static void lisp_string__accepts_empty_input(void)
{
  struct lisp_allocator_t a = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_init(&a));

  cstdx_string_view_t input = { .base = "", .len = 0 };
  struct lisp_value_t out = lisp_nil();

  TEST_ASSERT_EQUAL_UINT8(0, lisp_string(&a, input, &out));
  TEST_ASSERT_TRUE(lisp_value_is_string(out));
  TEST_ASSERT_NOT_NULL(out.as.string);
  TEST_ASSERT_EQUAL_UINT64(0, out.as.string->sv.len);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_free(&a));
}

static void lisp_string__oversized_input_releases_descriptor(void)
{
  struct lisp_allocator_t a = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_init(&a));

  uint8_t small_before[sizeof a.small.occupied_bitmap];
  uint8_t medium_before[sizeof a.medium.occupied_bitmap];
  memcpy(small_before, a.small.occupied_bitmap, sizeof small_before);
  memcpy(medium_before, a.medium.occupied_bitmap, sizeof medium_before);

  char source[LISP_ALLOCATOR_MEDIUM_SLOT_SIZE + 1] = {0};
  cstdx_string_view_t input = { .base = source, .len = sizeof source };
  struct lisp_value_t out = lisp_integer_new(42);

  TEST_ASSERT_TRUE(lisp_string(&a, input, &out) != 0);
  TEST_ASSERT_TRUE(lisp_value_is_integer(out));
  TEST_ASSERT_EQUAL_INT64(42, out.as.integer);

  TEST_ASSERT_EQUAL_MEMORY(small_before, a.small.occupied_bitmap,
                           sizeof small_before);
  TEST_ASSERT_EQUAL_MEMORY(medium_before, a.medium.occupied_bitmap,
                           sizeof medium_before);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_free(&a));
}
static void lisp_symbol__interns_equal_names_once(void)
{
  struct lisp_allocator_t allocator = {0};
  struct lisp_symbol_table_t table = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_init(&allocator));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_init(&table));

  char source[] = "foo";
  char duplicate[] = "foo";
  struct lisp_value_t first = lisp_nil();
  struct lisp_value_t second = lisp_nil();
  struct lisp_value_t different = lisp_nil();

  TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr(source), &first));
  TEST_ASSERT_TRUE(lisp_value_is_symbol(first));
  TEST_ASSERT_NOT_NULL(first.as.symbol);
  TEST_ASSERT_NOT_NULL(first.as.symbol->name);
  memset(source, 'x', sizeof source - 1);

  uint8_t before[sizeof allocator.small.occupied_bitmap];
  memcpy(before, allocator.small.occupied_bitmap, sizeof before);
  TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr(duplicate), &second));
  TEST_ASSERT_TRUE(lisp_value_is_symbol(second));
  TEST_ASSERT_EQUAL_PTR(first.as.symbol, second.as.symbol);
  TEST_ASSERT_EQUAL_size_t(1, table.map.count);
  TEST_ASSERT_EQUAL_MEMORY(before, allocator.small.occupied_bitmap, sizeof before);

  cstdx_string_view_t actual = first.as.symbol->name->sv;
  TEST_ASSERT_EQUAL_UINT64(3, actual.len);
  TEST_ASSERT_EQUAL_MEMORY("foo", actual.base, 3);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr("bar"), &different));
  TEST_ASSERT_TRUE(lisp_value_is_symbol(different));
  TEST_ASSERT_TRUE(first.as.symbol != different.as.symbol);
  TEST_ASSERT_EQUAL_size_t(2, table.map.count);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_free(&table));
  TEST_ASSERT_NULL(table.page_block.base);
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_free(&allocator));
}

static void lisp_symbol__failed_intern_preserves_allocator_and_table(void)
{
  struct lisp_allocator_t allocator = {0};
  struct lisp_symbol_table_t table = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_init(&allocator));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_init(&table));

  uint8_t small_before[sizeof allocator.small.occupied_bitmap];
  uint8_t medium_before[sizeof allocator.medium.occupied_bitmap];
  memcpy(small_before, allocator.small.occupied_bitmap, sizeof small_before);
  memcpy(medium_before, allocator.medium.occupied_bitmap, sizeof medium_before);

  char source[LISP_ALLOCATOR_MEDIUM_SLOT_SIZE + 1] = {0};
  cstdx_string_view_t name = { .base = source, .len = sizeof source };
  struct lisp_value_t out = lisp_integer_new(42);

  TEST_ASSERT_TRUE(lisp_intern(&allocator, &table, name, &out) != 0);
  TEST_ASSERT_TRUE(lisp_value_is_integer(out));
  TEST_ASSERT_EQUAL_INT64(42, out.as.integer);
  TEST_ASSERT_EQUAL_size_t(0, table.map.count);
  TEST_ASSERT_EQUAL_MEMORY(small_before, allocator.small.occupied_bitmap,
                           sizeof small_before);
  TEST_ASSERT_EQUAL_MEMORY(medium_before, allocator.medium.occupied_bitmap,
                           sizeof medium_before);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_free(&table));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_free(&allocator));
}

static void lisp_symbol__full_table_still_resolves_existing_symbols(void)
{
  struct lisp_allocator_t allocator = {0};
  struct lisp_symbol_table_t table = {0};
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_init(&allocator));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_init(&table));

  struct lisp_value_t first;
  TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr("foo"), &first));
  TEST_ASSERT_TRUE(lisp_value_is_symbol(first));

  for (size_t i = 1; i < table.map.capacity; ++i)
  {
    char name[32];
    snprintf(name, sizeof name, "%zu", i);
    struct lisp_value_t out;
    TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
        cstdx_string_view_from_cstr(name), &out));
  }
  TEST_ASSERT_EQUAL_size_t(table.map.capacity, table.map.count);

  uint8_t small_before[sizeof allocator.small.occupied_bitmap];
  uint8_t medium_before[sizeof allocator.medium.occupied_bitmap];
  memcpy(small_before, allocator.small.occupied_bitmap, sizeof small_before);
  memcpy(medium_before, allocator.medium.occupied_bitmap, sizeof medium_before);

  struct lisp_value_t out = lisp_nil();
  TEST_ASSERT_TRUE(lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr("missing"), &out) != 0);
  TEST_ASSERT_TRUE(lisp_value_is_nil(out));

  TEST_ASSERT_EQUAL_UINT8(0, lisp_intern(&allocator, &table,
      cstdx_string_view_from_cstr("foo"), &out));
  TEST_ASSERT_TRUE(lisp_value_is_symbol(out));
  TEST_ASSERT_EQUAL_PTR(first.as.symbol, out.as.symbol);
  TEST_ASSERT_EQUAL_size_t(table.map.capacity, table.map.count);
  TEST_ASSERT_EQUAL_MEMORY(small_before, allocator.small.occupied_bitmap,
                           sizeof small_before);
  TEST_ASSERT_EQUAL_MEMORY(medium_before, allocator.medium.occupied_bitmap,
                           sizeof medium_before);

  TEST_ASSERT_EQUAL_UINT8(0, lisp_symbol_table_free(&table));
  TEST_ASSERT_EQUAL_UINT8(0, lisp_allocator_free(&allocator));
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(lisp_integer__can_build_an_integer_literal);
  RUN_TEST(lisp_unsigned_integer__can_build_an_uint_literal);

  RUN_TEST(lisp_real__can_build_a_double_literal);
  RUN_TEST(lisp_bool__can_build_boolean_values);

  RUN_TEST(lisp_nil__can_build_a_nil_value);
  RUN_TEST(lisp_unit__can_build_a_unit_value);

  RUN_TEST(lisp_value__can_be_checked);
  RUN_TEST(lisp_value__can_build_a_pair);

  RUN_TEST(lisp_pair__can_call_car_and_cadr);
  RUN_TEST(lisp_pair__car_and_cdr_fail_on_non_pair_values);
  RUN_TEST(lisp_pair__mutating_a_pair_is_visible_through_its_copy);
  RUN_TEST(lisp_string__string_copies_source_bytes);
  RUN_TEST(lisp_string__accepts_empty_input);
  RUN_TEST(lisp_string__oversized_input_releases_descriptor);
  RUN_TEST(lisp_symbol__interns_equal_names_once);
  RUN_TEST(lisp_symbol__failed_intern_preserves_allocator_and_table);
  RUN_TEST(lisp_symbol__full_table_still_resolves_existing_symbols);
  return UNITY_END();
}
