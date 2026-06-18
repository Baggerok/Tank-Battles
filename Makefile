CC = clang
CFLAGS = -std=c11 -Wall -Werror -Wextra -Wpedantic -Iinc

SRC = src
OBJ = obj
INC = inc
BIN = endgame

SRC_FILES = $(wildcard $(SRC)/*.c)
OBJ_FILES = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(SRC_FILES)) 

all: $(BIN)

$(BIN): $(OBJ_FILES)
	$(CC) $(CFLAGS) $^ -o $@ -lncurses

$(OBJ)/%.o: $(SRC)/%.c | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ):
	mkdir -p $(OBJ)

clean:
	rm -rf $(OBJ)

uninstall: clean
	rm -rf $(BIN)

reinstall: uninstall all
