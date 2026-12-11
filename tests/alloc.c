#include <value.h>
#include <alloc.h>
#include <unity.h>
#include <unity_internals.h>
#include <string.h>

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
    TEST_ASSERT_NULL(a.medium.base);       \
    TEST_ASSERT_NULL(a.small.base);        \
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
    // Failure conditions
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 0, 0));
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 0, 32));
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 32, 5));
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 32, 0));
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 32, 5));

    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 32, 256));
    TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 256, 4));

    struct lisp_value_t *v = lisp_alloc(&allocator, LISP_ALLOC_PAIR, sizeof(struct lisp_pair_t), alignof(struct lisp_value_t));
    TEST_ASSERT_NOT_NULL(v);
  }
  free_allocator(allocator);
}

static void test_medium_allocations_are_aligned_and_spaced(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);

  void *first = lisp_alloc(&allocator, LISP_ALLOC_PAIR, 64, 64);
  void *second = lisp_alloc(&allocator, LISP_ALLOC_PAIR, 64, 64);
  TEST_ASSERT_NOT_NULL(first);
  TEST_ASSERT_NOT_NULL(second);

  TEST_ASSERT_TRUE((uintptr_t)first  % 64 == 0);
  TEST_ASSERT_TRUE((uintptr_t)second % 64 == 0);
  TEST_ASSERT_TRUE((uintptr_t)second == (uintptr_t)first + LISP_ALLOCATOR_MEDIUM_SLOT_SIZE);
  
  free_allocator(allocator);
}

static void test_allocation_capacity_boundaries(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);

  TEST_ASSERT_NOT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 64, 64));
  TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, 65, 64));
  TEST_ASSERT_NULL(lisp_alloc(&allocator, LISP_ALLOC_PAIR, SIZE_MAX, 8));
  
  free_allocator(allocator);
}

static void test_allocated_pairs_keep_independent_values(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);

  struct lisp_pair_t *first = lisp_alloc(&allocator, LISP_ALLOC_PAIR, sizeof *first, alignof(struct lisp_pair_t));
  TEST_ASSERT_NOT_NULL(first);

  first->car = lisp_integer_new(42);
  first->cdr = lisp_nil();

  struct lisp_pair_t *second = lisp_alloc(&allocator, LISP_ALLOC_PAIR, sizeof *first, alignof(struct lisp_pair_t));
  TEST_ASSERT_NOT_NULL(second);
  TEST_ASSERT_TRUE(first != second);

  second->car = lisp_integer_new(99);
  second->cdr = lisp_integer_new(7);

  TEST_ASSERT_TRUE(lisp_value_is_integer(first->car));
  TEST_ASSERT_EQUAL_INT64(42, first->car.as.integer);
  TEST_ASSERT_TRUE(lisp_value_is_nil(first->cdr));

  TEST_ASSERT_TRUE(lisp_value_is_integer(second->car));
  TEST_ASSERT_EQUAL_INT64(99, second->car.as.integer);
  TEST_ASSERT_TRUE(lisp_value_is_integer(second->cdr));
  TEST_ASSERT_EQUAL_INT64(7, second->cdr.as.integer);

  free_allocator(allocator);
}

static void test_allocation_stores_header_in_slot(void)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);

  // A fresh medium arena gives out its first slot at base.
  uint8_t *slot = allocator.medium.base;

  // Fill the header bytes so a missing write also fails the kind check.
  memset(slot, 0xA5, sizeof(struct lisp_allocation_header_t));

  void *payload = lisp_alloc(&allocator, LISP_ALLOC_PAIR, 64, 64);
  TEST_ASSERT_NOT_NULL(payload);

  struct lisp_allocation_header_t header;
  memcpy(&header, slot, sizeof header);

  TEST_ASSERT_EQUAL_UINT8(LISP_ALLOC_PAIR, header.kind);
  TEST_ASSERT_EQUAL_UINT(64, header.payload_offset);
  TEST_ASSERT_EQUAL_PTR(slot + header.payload_offset, payload);

  free_allocator(allocator);
}

static void assert_free_sized_reuses_only_the_released_slot(size_t bytes,
                                                              size_t alignment)
{
  struct lisp_allocator_t allocator = {0};
  new_allocator(allocator);

  uint8_t *first = lisp_alloc(&allocator, LISP_ALLOC_BYTES, bytes, alignment);
  uint8_t *neighbor = lisp_alloc(&allocator, LISP_ALLOC_BYTES, bytes, alignment);
  TEST_ASSERT_NOT_NULL(first);
  TEST_ASSERT_NOT_NULL(neighbor);
  TEST_ASSERT_TRUE(first != neighbor);
  neighbor[0] = 0x5A;

  uintptr_t released_address = (uintptr_t)first;
  lisp_free_sized(&allocator, first, bytes, alignment);

  void *reused = lisp_alloc(&allocator, LISP_ALLOC_BYTES, bytes, alignment);
  TEST_ASSERT_EQUAL_PTR((void *)released_address, reused);

  uint8_t *next = lisp_alloc(&allocator, LISP_ALLOC_BYTES, bytes, alignment);
  TEST_ASSERT_NOT_NULL(next);
  TEST_ASSERT_TRUE(next != reused);
  TEST_ASSERT_TRUE(next != neighbor);
  next[0] = 0xA5;
  TEST_ASSERT_EQUAL_UINT8(0x5A, neighbor[0]);

  free_allocator(allocator);
}

static void test_free_sized_reuses_a_small_slot(void)
{
  assert_free_sized_reuses_only_the_released_slot(1, 32);
}

static void test_free_sized_reuses_a_medium_slot(void)
{
  assert_free_sized_reuses_only_the_released_slot(64, 64);
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_can_initialize_a_lisp_allocator);
  RUN_TEST(test_can_allocate_a_lisp_value);

  RUN_TEST(test_medium_allocations_are_aligned_and_spaced);
  RUN_TEST(test_allocation_capacity_boundaries);
  RUN_TEST(test_allocated_pairs_keep_independent_values);

  RUN_TEST(test_allocation_stores_header_in_slot);
  RUN_TEST(test_free_sized_reuses_a_small_slot);
  RUN_TEST(test_free_sized_reuses_a_medium_slot);
  return UNITY_END();
}
