CFLAGS := -std=gnu23 -Wall -Wextra -g -fsanitize=address,undefined

# make <name>: compile <name>.c together with value.c and run it
%: %.c value.c
	@mkdir -p build
	@$(CC) $(CFLAGS) $^ -o build/$@
	@./build/$@
