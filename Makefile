NAME    = codexion
HEADER  = codex.h
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -I./
RM      = rm -f

SRC     = main.c \
		parse.c \
		utils.c \
		routine.c \
		burn.c \
		filo.c \
		heap.c \
		clean.c \
		filo2.c
OBJ     = $(SRC:.c=.o)

NUM_CODERS		= 2 
TT_BURNOUT		= 3030
TT_COMPILE		= 200
TT_DEBUG		= 100
TT_REFACTOR		= 100
MIN_COMPILE		= 3
DONGLE_CD		= 800
SCHED			= edf

ARGS = $(NUM_CODERS) $(TT_BURNOUT) $(TT_COMPILE) $(TT_DEBUG) $(TT_REFACTOR) $(MIN_COMPILE) $(DONGLE_CD) $(SCHED)

all: $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ)
	@echo "⋆ ˚｡⋆୨$(NAME)୧⋆ ˚｡ compiled ⋆ ˚｡"

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

run:
	./$(NAME) $(ARGS)

valg: 
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes -s ./$(NAME) $(ARGS)

helg:
	valgrind --tool=helgrind ./$(NAME) $(ARGS)

clean:
	@$(RM) $(OBJ)
	@echo "Objects removed /ᐠ. .ᐟ\ฅ"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(NAME) removed /ᐠ. .ᐟ\ฅ"

re: fclean all

.PHONY: all clean fclean re
