.PHONY: run
CC = cc
CFLAGS = -Wall -Wextra
LIBS =  -lraylib -lm -ldl -lrt

OUT = game
SRC = main.c scene.c object.c vec.c 


$(OUT): $(SRC)
	$(CC) $(SRC) -o $(OUT)  $(CFLAGS) $(LIBS)
run:
	./$(OUT)

clean:
	rm -f $(OUT)

