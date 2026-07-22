NAME=codexion
INCLUDE=include
CC=cc
CFLAGS=-Wall -Wextra -Werror -pthread -g -I$(INCLUDE)
SRC=src/main.c src/parser.c src/threading.c src/processes.c
OBJS=$(SRC:.c=.o)


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
		rm -rf ${NAME}

re: fclean all

.PHONY: all clean fclean re
