#include <value.h>
#include <alloc.h>
#include <unity.h>
#include <unity_internals.h>

void setUp(void) {}
void tearDown(void) {}

#define new_allocator(a)                   \
  do {                                     \
    uint8_t err = lisp_allocator_init(&a); \
    TEST_ASSERT_EQUAL_UINT8(0, err);       \
  } while (0);

#define free_allocator(a)                  \
  do {                                     \
    uint8_t err = lisp_allocator_free(&a); \
    TEST_ASSERT_EQUAL_UINT8(0, err);       \
  } while (0);

static void test_can_initialize_a_lisp_allocator(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);
  free_allocator(allocator);
}

static void test_can_allocate_a_lisp_value(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);
  {
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 0, 0));
  }
  free_allocator(allocator);
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_can_initialize_a_lisp_allocator);
  RUN_TEST(test_can_allocate_a_lisp_value);
  return UNITY_END();
}
