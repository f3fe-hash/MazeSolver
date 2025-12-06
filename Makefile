CC := gcc

ifeq ($(debug),1)
	DEBUG := -DDEBUG
	OPTS := -O0 -fsanitize=address,undefined -g
else
	OPTS := -Ofast -funroll-loops -ffast-math
endif

WARN    := -Wall -Wextra
CCFLAGS := $(WARN) $(OPTS) $(DEBUG)
LIBS    := -lpthread -lm

SRC_DIR     := src
INCLUDE_DIR := include
BUILD_DIR   := build

TARGET := $(BUILD_DIR)/mazesolver

SRC := $(shell find $(SRC_DIR) -name '*.c')
OBJ := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.c.o,$(SRC))
DIR := $(sort $(dir $(OBJ)))

RED    := \033[91m
YELLOW := \033[93m
GREEN  := \033[92m
BLUE   := \033[94m
RESET  := \033[0m

all: $(TARGET)

$(TARGET): $(OBJ)
	@printf "$(BLUE)  LD   Linking $@\n$(RESET)"
	@$(CC) $(CCFLAGS) $(OBJ) -o $(TARGET) $(LIBS)
ifeq ($(debug),1)
	@printf "$(YELLOW)  WARN   Warning: Compiling in DEBUG MODE\n"
endif

$(BUILD_DIR)/%.c.o: $(SRC_DIR)/%.c | $(DIR)
	@printf "$(GREEN)  CC   Building object $@\n$(RESET)"
	@$(CC) $(CCFLAGS) -I$(INCLUDE_DIR) $(GPU) -c -o $@ $<

$(DIR):
	@mkdir -p $(DIR)

clean:
	@printf "$(RED)  RM   Building directory $(BUILD_DIR)/\n$(RESET)"
	@rm -rf $(BUILD_DIR)

run:
	@printf "$(YELLOW)  RUN  Running executable $(TARGET)\n$(RESET)"
ifeq ($(debug),1)
	@gdb $(TARGET)
else
	@./$(TARGET)
endif
	@printf "$(YELLOW)  RUN  Done running executable $(TARGET)\n$(RESET)"

size:
	@wc -c < $(TARGET) | awk '{printf "%.2f KB\n", $$1 / 1000}'

requirements:
