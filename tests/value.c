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

static void lisp_nil__can_build_a_nil_value(void)
{
  struct lisp_value_t n = lisp_nil();

  TEST_ASSERT_EQUAL_UINT8(lisp_tag_nil, n.tag);
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(lisp_integer__can_build_an_integer_literal);
  RUN_TEST(lisp_real__can_build_a_double_literal);
  RUN_TEST(lisp_nil__can_build_a_nil_value);
  return UNITY_END();
}
