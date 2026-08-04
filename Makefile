NAME=codexion
INCLUDE=Include
CC=cc
CFLAGS=-Wall -Wextra -Werror -pthread -g -I$(INCLUDE)
SRC=main.c queue/utils3.c src/parser.c src/threading.c src/processes.c queue/queue.c queue/utils.c queue/scheduler.c queue/utils2.c src/monitoring.c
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
	rm -f $(OBJS)

.PHONY: all clean fclean re
