#include <value.h>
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
  return UNITY_END();
}
