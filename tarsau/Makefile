CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = tarsau
SRCS   = main.c archive.c extract.c utils.c
OBJS   = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c tarsau.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
