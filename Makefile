CC      := clang
AR      := ar
CFLAGS  := -I. -Isrc -std=c23 -Wall -Werror -Wextra -pedantic -g
BUILD   := build
OBJDIR  := $(BUILD)/obj
TESTDIR := $(BUILD)/tests
LIB     := $(BUILD)/libbettershell.a

UNITY_DIR := vendor/unity
UNITY_OBJ := $(BUILD)/vendor/unity.o
UNITY_FLAGS := -I$(UNITY_DIR) -DUNITY_INCLUDE_DOUBLE
TEST_CFLAGS := $(CFLAGS) $(UNITY_FLAGS)

# Ignore empty scaffolding files until they contain code.
SRCS      := $(shell for f in $(wildcard src/*.c); do if [ -s "$$f" ]; then echo "$$f"; fi; done)
TEST_SRCS := $(shell for f in $(wildcard tests/*.c); do if [ -s "$$f" ]; then echo "$$f"; fi; done)
OBJS      := $(patsubst src/%.c,$(OBJDIR)/%.o,$(SRCS))
TEST_BINS := $(patsubst tests/%.c,$(TESTDIR)/%,$(TEST_SRCS))
TESTS     := $(patsubst tests/%.c,test-%,$(TEST_SRCS))

.PHONY: all clean test $(TESTS)

all: $(LIB)

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	$(AR) rcs $@ $^

$(OBJDIR)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Build vendored Unity without the project's strict warning flags.
$(UNITY_OBJ): $(UNITY_DIR)/unity.c $(UNITY_DIR)/unity.h $(UNITY_DIR)/unity_internals.h Makefile
	@mkdir -p $(@D)
	$(CC) $(UNITY_FLAGS) -std=c11 -g -c $< -o $@

$(TESTDIR)/%: tests/%.c $(LIB) $(UNITY_OBJ)
	@mkdir -p $(@D)
	$(CC) $(TEST_CFLAGS) -MMD -MP -MF $@.d $< $(UNITY_OBJ) $(LIB) -o $@

$(TESTS): test-%: $(TESTDIR)/%
	"$(abspath $<)"

test: $(TESTS)
	@if [ -z "$(TESTS)" ]; then echo "no tests found"; fi

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d) $(addsuffix .d,$(TEST_BINS))
