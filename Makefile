CC = g++
CFLAGS = 
OBJ = client.o server.o
%.o: %.cpp 
	$(CC) -c -o $@ $< $(CFLAGS)

client: client.o
	$(CC) -o $@ $^ $(CFLAGS)

server: server.o
	$(CC) -o $@ $^ $(CFLAGS)

all: client server

clean:
	rm -f *.o client server

