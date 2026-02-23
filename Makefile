CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
LDFLAGS = -lpthread
BIN_DIR = bin
SRC_DIR = src
OBJ_DIR = obj

all: $(BIN_DIR)/server $(BIN_DIR)/client

$(BIN_DIR)/server: $(OBJ_DIR)/server.o
	@mkdir -p $(BIN_DIR)
	$(CC) $^ -o $@

$(BIN_DIR)/client: $(OBJ_DIR)/client.o
	@mkdir -p $(BIN_DIR)
	$(CC) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean
