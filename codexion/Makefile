NAME	= codexion
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread -Iinclude
HEADER	= include/codexion.h
SRC		= src/dongels.c \
		src/dongels_hf.c \
		src/dongle_queue.c \
		src/f_initialization.c \
		src/heap.c \
		src/hf_gen.c \
		src/main.c \
		src/main_hf.c \
		src/monitor.c \
		src/parsing_initialization.c
OBJ		= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re