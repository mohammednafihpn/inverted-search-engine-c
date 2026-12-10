SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, %.o, $(SRC))

in_serach.out : $(OBJ)
		gcc -o $@ $^

clean:
		rm *.o in_serach.out