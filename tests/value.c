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
  return UNITY_END();
}
