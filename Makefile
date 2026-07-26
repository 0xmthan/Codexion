NAME = codexion

CFLAGS = -g -O0 -fsanitize=address -Wall -Werror -Wextra -pthread

SRC_DIR = src
OBJ_DIR = obj

SRCS = codexion.c arg_parse.c coder.c coder_actions.c \
	   utils.c monitor.c pqueue.c scheduler.c
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	@cc $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/codexion.h
	@mkdir -p $(OBJ_DIR)
	@cc $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
