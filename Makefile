v = valgrind

n:
	cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c && $(v) ./a.out
b:
	cc -Wall -Wextra -Werror main.c get_next_line_bonus.c get_next_line_utils_bonus.c && $(v) ./a.out