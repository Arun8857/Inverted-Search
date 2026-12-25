OBJ:= $(patsubst %.c,%.o,$(wildcard *.c))
INVERTED.exe: $(OBJ)
	gcc -o $@ $^
clean:
	rm *.exe *.o