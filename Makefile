./codexion 5 1000 60 60 60 10 500 fifoNAME    = codexion
HEADER  = codex.h
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -I./
RM      = rm -f

SRC     = main.c \
		parse.c \
		ultis.c \
		routine.c \
		burn.c \
		filo.c \
		heap.c \
		clean.c \
		filo2.c
OBJ     = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ)
	@echo "⋆ ˚｡⋆୨$(NAME)୧⋆ ˚｡ compiled ⋆ ˚｡"

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJ)
	@echo "Objects removed /ᐠ. .ᐟ\ฅ"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(NAME) removed /ᐠ. .ᐟ\ฅ"

re: fclean all

.PHONY: all clean fclean re
