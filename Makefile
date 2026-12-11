CC      := gcc
CFLAGS  := -std=c23 -Wall -Wextra -Werror -g
SANFLAGS := -fsanitize=address,undefined

BUILD   := build
INCLUDE := include
SRC     := src

LIB_OBJ := $(BUILD)/hashmap.o
EXAMPLES := int_keys string_keys struct_keys resize_demo

.PHONY: all run examples check clean

all: $(EXAMPLES:%=$(BUILD)/%)

$(BUILD):
	mkdir -p $(BUILD)

$(LIB_OBJ): $(SRC)/hashmap.c $(INCLUDE)/hashmap.h | $(BUILD)
	$(CC) $(CFLAGS) -I$(INCLUDE) -c -o $@ $(SRC)/hashmap.c

$(BUILD)/int_keys: examples/int_keys.c $(LIB_OBJ) | $(BUILD)
	$(CC) $(CFLAGS) -I$(INCLUDE) -o $@ examples/int_keys.c $(LIB_OBJ)

$(BUILD)/string_keys: examples/string_keys.c $(LIB_OBJ) | $(BUILD)
	$(CC) $(CFLAGS) -I$(INCLUDE) -o $@ examples/string_keys.c $(LIB_OBJ)

$(BUILD)/struct_keys: examples/struct_keys.c $(LIB_OBJ) | $(BUILD)
	$(CC) $(CFLAGS) -I$(INCLUDE) -o $@ examples/struct_keys.c $(LIB_OBJ)

$(BUILD)/resize_demo: examples/resize_demo.c $(LIB_OBJ) | $(BUILD)
	$(CC) $(CFLAGS) -I$(INCLUDE) -o $@ examples/resize_demo.c $(LIB_OBJ)

run: $(BUILD)/int_keys
	./$(BUILD)/int_keys

examples: $(EXAMPLES:%=$(BUILD)/%)
	@for ex in $(EXAMPLES); do echo "=== $$ex ==="; ./$(BUILD)/$$ex; done

$(BUILD)/check_int_keys: examples/int_keys.c $(SRC)/hashmap.c | $(BUILD)
	$(CC) $(CFLAGS) $(SANFLAGS) -I$(INCLUDE) -o $@ examples/int_keys.c $(SRC)/hashmap.c

$(BUILD)/check_string_keys: examples/string_keys.c $(SRC)/hashmap.c | $(BUILD)
	$(CC) $(CFLAGS) $(SANFLAGS) -I$(INCLUDE) -o $@ examples/string_keys.c $(SRC)/hashmap.c

$(BUILD)/check_struct_keys: examples/struct_keys.c $(SRC)/hashmap.c | $(BUILD)
	$(CC) $(CFLAGS) $(SANFLAGS) -I$(INCLUDE) -o $@ examples/struct_keys.c $(SRC)/hashmap.c

$(BUILD)/check_resize_demo: examples/resize_demo.c $(SRC)/hashmap.c | $(BUILD)
	$(CC) $(CFLAGS) $(SANFLAGS) -I$(INCLUDE) -o $@ examples/resize_demo.c $(SRC)/hashmap.c

check: $(EXAMPLES:%=$(BUILD)/check_%)
	@for ex in $(EXAMPLES); do echo "=== $$ex ==="; ./$(BUILD)/check_$$ex; done

clean:
	rm -rf $(BUILD)
