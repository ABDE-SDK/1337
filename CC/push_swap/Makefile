NAME = push_swap
RM = rm -rf
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
LIB = push_swap.a
SRCS = main.c compute_disorder.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIB)
		   $(CC) $(CFLAGS) $(LIB) -o $(NAME)

$(LIB): $(OBJS)
		 $(AR) $(LIB) $(OBJS)

%.o: %.c push_swap.h
		$(CC) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME) $(LIB)

re: fclean all

.PHONY: clean
