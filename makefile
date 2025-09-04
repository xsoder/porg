CLIENT := client.c
SERVER := server.c

BIN_CLIENT := $(shell basename -s .c client.c)
BIN_SERVER := $(shell basename -s .c server.c)

all: $(BIN_SERVER) $(BIN_CLIENT)

$(BIN_SERVER): $(SERVER)
	gcc -o $(BIN_SERVER) $(SERVER) 

client: $(CLIENT)
	gcc -o $(BIN_CLIENT) $(CLIENT)

clean:
	rm client server
