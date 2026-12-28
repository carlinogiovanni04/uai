CC = clang
SRC = examples/example.c src/uai_button.c src/uai_helpers.c ../base/src/arena.c ../base/src/platform/linux/linux_input.c ../base/src/platform/linux/linux_memory.c ../base/src/platform/linux/linux_renderer.c ../base/src/string8.c
OUT = bin_linux/example

all:
	@mkdir -p bin_linux
	$(CC) $(SRC) -I../base/include -Iinclude -o $(OUT) -lSDL3 -lSDL3_ttf
