CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -I./include
SRC = srcs/main.c srcs/utils.c
OBJ = $(SRC:.c=.o)
TARGET = http_server_c

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ)

re: clean all

.PHONY: all clean re   
