NAME = cub3D

CC = cc

CFLAGS = -Wall -Wextra -Werror

INCLUDES = -I/usr/include -Imlx

LIBFT = ./libft/libft.a
MLX = ./mlx/libmlx.a ./mlx/libmlx_Linux.a

MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11 -lm

FILE = main 
FILE_PARS = parsing textures textures_assign map
FILE_UTILS = init init2 epur free is splitfiles splitcolor hook render

FILE_MINIMAP = put_pixel move minimap
FILE_RAYCASTING = raycasting_2d raycasting_utils print_textures

GREEN = \033[1;32m
BLUE= \033[1;34m
RED = \033[1;31m
NC = \033[0m

INCLUDE = ./libft/libft.a

FILE_DIR = ./src/
OBJ_DIR = ./obj/
DIR_PARS = ./parsing/
DIR_UTILS = ./utils/
DIR_MINIMAP = ./minimap/
DIR_RAYCASTING = ./raycasting/

FILES = $(addprefix $(FILE_DIR), $(addsuffix .c, $(FILE)))
OBJS = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILE)))

FILES_PARS = $(addprefix $(DIR_PARS), $(addsuffix .c, $(FILE_PARS)))
OBJS_PARS = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILE_PARS)))

FILES_UTILS = $(addprefix $(DIR_UTILS), $(addsuffix .c, $(FILE_UTILS)))
OBJS_UTILS = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILE_UTILS)))

FILES_MINIMAP = $(addprefix $(DIR_MINIMAP), $(addsuffix .c, $(FILE_MINIMAP)))
OBJS_MINIMAP = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILE_MINIMAP)))

FILES_RAYCASTING = $(addprefix $(DIR_RAYCASTING), $(addsuffix .c, $(FILE_RAYCASTING)))
OBJS_RAYCASTING = $(addprefix $(OBJ_DIR), $(addsuffix .o, $(FILE_RAYCASTING)))
all : $(NAME)
	
$(OBJ_DIR)%.o: $(FILE_DIR)%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)
	@echo "$@ : $(GREEN)[OK]$(NC)"

$(OBJ_DIR)%.o: $(DIR_PARS)%.c
	@$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)
	@echo "$@ : $(GREEN)[OK]$(NC)"

$(OBJ_DIR)%.o: $(DIR_UTILS)%.c
	@$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)
	@echo "$@ : $(GREEN)[OK]$(NC)"

$(OBJ_DIR)%.o: $(DIR_MINIMAP)%.c
	@$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)
	@echo "$@ : $(GREEN)[OK]$(NC)"

$(OBJ_DIR)%.o: $(DIR_RAYCASTING)%.c
	@$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)
	@echo "$@ : $(GREEN)[OK]$(NC)"

$(NAME): $(LIBFT) $(MLX) $(OBJS) $(OBJS_PARS) $(OBJS_UTILS) $(OBJS_MINIMAP) $(OBJS_RAYCASTING)
	@$(CC) $(CFLAGS)  $(OBJS) $(OBJS_PARS) $(OBJS_UTILS) $(OBJS_MINIMAP) $(OBJS_RAYCASTING) $(MLX_FLAGS) $(INCLUDE) -o  $(NAME)
	@echo "\n$(BLUE)=============================================$(NC)\n"
	

$(LIBFT):
	@make -C ./libft all

$(MLX):
	@make -C ./mlx all
	@clear
	@echo "\n$(BLUE)================= [ START ] =================$(NC)\n"
	@echo "libft : $(GREEN)[OK]$(NC)"
	@echo "mlx : $(GREEN)[OK]$(NC)"

clean :
	@make clean -C ./libft
	@make clean -C ./mlx
	@clear
	@echo "$(RED)========== [ OBJECT DELETED ] ==========$(NC)"
	rm -rf $(OBJ_DIR)
	@echo "clean -C ./libft"
	@echo "clean -C ./mlx"
	@echo "$(RED)========================================$(NC)"
	
fclean : clean
	@make fclean -C ./libft
	@make clean -C ./mlx
	@clear
	@echo "$(RED)========== [ OBJECT / EX DELETED ] ==========$(NC)"
	rm -f $(NAME) 
	@echo "fclean -C ./libft"
	@echo "fclean -C ./mlx"
	@echo "$(RED)=============================================$(NC)"
	

re : fclean all

	
.PHONY : all clean fclean re

