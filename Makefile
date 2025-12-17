CC = gcc
CFLAGS = -pthread -Wall -g
OBJS = main.o customer.o chef.o utils.o
TARGET = bakery

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c bakery.h
	$(CC) $(CFLAGS) -c main.c

customer.o: customer.c bakery.h
	$(CC) $(CFLAGS) -c customer.c

chef.o: chef.c bakery.h
	$(CC) $(CFLAGS) -c chef.c

utils.o: utils.c bakery.h
	$(CC) $(CFLAGS) -c utils.c

clean:
	rm -f $(TARGET) $(OBJS)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
