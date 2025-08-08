NAME = philosophers

CC = cc

CFLAGS = -Wall -Wextra -Werror -g

RM = rm -rf

SRC = philosophers.c error.c ft_func.c parsing.c routine.c dialectic_dinner.c \
		super_v.c startandstop_r.c actions.c

OBJS = $(SRC:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean :
	$(RM) $(OBJS)

fclean : clean
	$(RM) $(NAME)

re : fclean all

.PHONY : re fclean clean all