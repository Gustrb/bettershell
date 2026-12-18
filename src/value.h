#ifndef LISP_VALUE_H
#define LISP_VALUE_H

#include <stdint.h>
#include <alloc.h>
#include <vendor/cstdx/includes/string_view.h>
#include <vendor/cstdx/includes/hashmap.h>
#include <vendor/cstdx/includes/page_allocator.h>

#define lisp_tag_integer  0x00
#define lisp_tag_real     0x01
#define lisp_tag_boolean  0x02
#define lisp_tag_uinteger 0x03
#define lisp_tag_nil      0x04
#define lisp_tag_unit     0x05
#define lisp_tag_pair     0x06
#define lisp_tag_string   0x07
#define lisp_tag_symbol   0x08

struct lisp_pair_t;

struct lisp_string_t {
  cstdx_string_view_t sv;
};

struct lisp_symbol_t {
  struct lisp_string_t *name;
};

struct lisp_value_t {
  uint8_t tag;

  union {
    int64_t            integer;
    double             real;
    uint8_t            boolean;
    uint32_t           unsigned_integer;

    struct lisp_pair_t   *pair;
    struct lisp_string_t *string;
    struct lisp_symbol_t *symbol;
  } as;
};

struct lisp_pair_t {
  struct lisp_value_t cdr;
  struct lisp_value_t car;
};

struct lisp_symbol_table_t {
  struct cstdx_page_block_t page_block;
  struct cstdx_hashmap_t map;
};

static struct lisp_value_t global_nil   = (struct lisp_value_t) {.tag=lisp_tag_nil};
static struct lisp_value_t global_unit  = (struct lisp_value_t) {.tag=lisp_tag_unit};
static struct lisp_value_t global_true  = (struct lisp_value_t) {.tag=lisp_tag_boolean, .as.boolean = 1};
static struct lisp_value_t global_false = (struct lisp_value_t) {.tag=lisp_tag_boolean, .as.boolean = 0};

#define lisp_integer_new(i) ((struct lisp_value_t){.tag=lisp_tag_integer, .as.integer=i})
#define lisp_real_new(r)    ((struct lisp_value_t){.tag=lisp_tag_real, .as.real=r})
#define lisp_uint_new(u)    ((struct lisp_value_t){.tag=lisp_tag_uinteger, .as.unsigned_integer=u})

#define LISP_ERROR_TYPE_MISMATCH 1

uint8_t lisp_cons(struct lisp_allocator_t *allocator, struct lisp_value_t car, struct lisp_value_t cdr, struct lisp_value_t *out);

uint8_t lisp_car(struct lisp_value_t v, struct lisp_value_t *out);
uint8_t lisp_cdr(struct lisp_value_t v, struct lisp_value_t *out);

uint8_t lisp_set_car(struct lisp_value_t pair, struct lisp_value_t car);
uint8_t lisp_set_cdr(struct lisp_value_t pair, struct lisp_value_t cdr);

uint8_t lisp_string(struct lisp_allocator_t *allocator, cstdx_string_view_t view, struct lisp_value_t *out);

uint8_t lisp_symbol_table_init(struct lisp_symbol_table_t *table);
uint8_t lisp_symbol_table_free(struct lisp_symbol_table_t *table);

uint8_t lisp_intern(struct lisp_allocator_t *allocator, struct lisp_symbol_table_t *table, cstdx_string_view_t name, struct lisp_value_t *out);

#define lisp_nil()   (global_nil)
#define lisp_true()  (global_true)
#define lisp_false() (global_false)
#define lisp_unit()  (global_unit)

#define __lisp_value_is(v, t) (v.tag == t)

#define lisp_value_is_integer(v)  (__lisp_value_is(v, lisp_tag_integer))
#define lisp_value_is_real(v)     (__lisp_value_is(v, lisp_tag_real))
#define lisp_value_is_boolean(v)  (__lisp_value_is(v, lisp_tag_boolean))
#define lisp_value_is_uinteger(v) (__lisp_value_is(v, lisp_tag_uinteger))
#define lisp_value_is_nil(v)      (__lisp_value_is(v, lisp_tag_nil))
#define lisp_value_is_unit(v)     (__lisp_value_is(v, lisp_tag_unit))
#define lisp_value_is_pair(v)     (__lisp_value_is(v, lisp_tag_pair))
#define lisp_value_is_string(v)   (__lisp_value_is(v, lisp_tag_string))
#define lisp_value_is_symbol(v)   (__lisp_value_is(v, lisp_tag_symbol))


#endif
