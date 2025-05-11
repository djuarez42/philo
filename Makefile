# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: djuarez <djuarez@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/09 17:37:04 by djuarez           #+#    #+#              #
#    Updated: 2025/05/09 20:01:28 by djuarez          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Executable name
NAME = philo

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD

# SRC files and object files
SRCS = dinner.c init.c monitor.c getters_setters.c \
	   main.c parsing.c safe_functions.c utils.c \
	   synchro_utils.c write.c
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

# Main rule
all: $(NAME)

# Compile the executable
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# Include dependency files automatically generated
-include $(DEPS)

# Compile rules
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up object files and dependency files
clean:
	rm -f $(OBJS) $(DEPS)

# Clean up all files
fclean: clean
	rm -f $(NAME)

# Recompile everything from scratch
re: fclean all

# Declare like rules and not like files
.PHONY: all clean fclean re