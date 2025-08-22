NAME = philo
INCLUDES_DIR = ./includes/

PHILO_DIR = ./srcs/
SOURCES_PHILO = \
	main.c utils.c routine.c inputs.c lock_unlock.c thread.c
	
OBJ_DIR = obj
OBJECTS_PHILO = $(SOURCES_PHILO:%.c=$(OBJ_DIR)/%.o)
OBJECTS = $(OBJECTS_PHILO)
CC = cc
CFLAGS = -Wall -Wextra -Werror -o3 -pthread -g3

BRED = \033[1;31m
RED  = \033[0;31m
BGRN = \033[1;32m
GRN  = \033[0;32m
YEL  = \033[0;33m
BYEL = \033[1;33m
BLU  = \033[0;34m
BBLU = \033[1;34m
BMAG = \033[1;35m
MAG  = \033[0;35m
CYN  = \033[0;36m
BCYN = \033[1;36m
BWHT = \033[1;37m
NC   = \033[0m

all: create_dir $(OBJECTS) $(NAME)

create_dir:
	@if [ ! -d $(OBJ_DIR) ]; then \
		mkdir -p $(OBJ_DIR); \
		echo "$(BRED)Created directory $(OBJ_DIR) -> $(GRN)[OK]$(NC)"; \
	fi
$(NAME): $(OBJECTS)
	@echo "$(BBLU)Creating Binary $(NAME) -> $(GRN)[OK]$(NC)"
	@$(CC) $(CFLAGS) -I$(INCLUDES_DIR) -o $@ $^

$(OBJ_DIR)/%.o: $(PHILO_DIR)%.c
	@echo "$(BWHT)Compiling $< -> $(GRN)[OK]$(NC)"
	@$(CC) $(CFLAGS) -I$(INCLUDES_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: $(LIBFT_DIR)%.c
	@echo "$(BCYN)Compiling $< -> $(GRN)[OK]$(NC)"
	@$(CC) $(CFLAGS) -I$(INCLUDES_DIR) -c $< -o $@


clean:
	@echo "$(BRED)Cleaning up... -> $(GRN)[OK]$(NC)"
	@rm -rf $(OBJ_DIR) *a.out *.txt

fclean: clean
	@echo "$(BRED)Removing $(NAME), a.out and *.txt files... -> $(GRN)[OK]$(NC)"
	@rm -f $(NAME) bonus

re: fclean all

.PHONY: all clean fclean re create_dir


