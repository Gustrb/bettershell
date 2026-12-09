#include <value.h>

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
  if (!lisp_value_is_pair(v))
  {
    return LISP_ERROR_TYPE_MISMATCH;
  }

  *out = v.as.pair->car;
  return 0;
}

uint8_t lisp_cdr(struct lisp_value_t v, struct lisp_value_t *out)
{  
  if (!lisp_value_is_pair(v))
  {
    return LISP_ERROR_TYPE_MISMATCH;
  }

  *out = v.as.pair->cdr;
  return 0;
}

