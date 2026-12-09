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

