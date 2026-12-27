test: test.out
	./test.out

test.out: test.c azb_dynamic_array.o
	gcc -Wall -Wextra -Werror azb_dynamic_array.o test.c -o test.out

azb_dynamic_array.o: azb_dynamic_array.c azb_dynamic_array.h
	gcc -Wall -Wextra -Werror -c azb_dynamic_array.c
