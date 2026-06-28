# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/06 16:27:20 by sizgi             #+#    #+#              #
#    Updated: 2025/08/29 15:40:39 by sizgi            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRC =  1_main.c 2_mutex_funcs.c 3_philo_funcs.c 4_cycle_funcs.c \
5_take_release_fork.c 6_god_funcs.c 7_helper_funcs.c 8_get_funcs.c 9_time_utils.c

OBJ = $(SRC:.c=.o)

OBJ_DIR = obj

DEPS = $(OBJ:.o=.d)

NAME = philo

CFLAGS = -Wall -Werror -Wextra -MMD -MP -pthread
CC = cc

RM = rm -rf

OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	cc $(OBJ) -o $(NAME) $(CFLAGS)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	$(RM) $(DEPS) $(OBJ) $(OBJ_DIR)

fclean: clean
	$(RM) $(DEPS) $(NAME) $(OBJ_DIR)

re: fclean all
