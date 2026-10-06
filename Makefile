# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/06 16:55:18 by qpupier           #+#    #+#              #
#    Updated: 2026/10/06 18:33:40 by qpupier          ###   ########lyon.fr    #
#                                                                              #
# **************************************************************************** #

NAME				=	ft_vox
DIR_SRC				=	src
DIR_OBJ_RELEASE		=	.obj
DIR_OBJ_DEBUG		=	.obj_debug
DIR_INC				=	inc
LST_SRC				=	main.cpp
LST_OBJ				=	$(LST_SRC:.cpp=.o)
LST_DEP				=	$(LST_OBJ:.o=.d)
LST_INC				= 	$(DIR_INC)
LST_DIRS			=	
SRC					=	$(addprefix $(DIR_SRC)/, $(LST_SRC))
OBJ_RELEASE			=	$(addprefix $(DIR_OBJ_RELEASE)/, $(LST_OBJ))
OBJ_DEBUG			=	$(addprefix $(DIR_OBJ_DEBUG)/, $(LST_OBJ))
DEP_RELEASE			=	$(addprefix $(DIR_OBJ_RELEASE)/, $(LST_DEP))
DEP_DEBUG			=	$(addprefix $(DIR_OBJ_DEBUG)/, $(LST_DEP))
INC					=	$(addprefix -I./, $(LST_INC))
DIRS_RELEASE		=	$(addprefix $(DIR_OBJ_RELEASE)/, $(LST_DIRS))
DIRS_DEBUG			=	$(addprefix $(DIR_OBJ_DEBUG)/, $(LST_DIRS))
CC					=	g++
CXXFLAGS_COMMON		=	-std=c++23 -W -Wall -Wextra -Werror# -Wshadow -Wold-style-cast -Wcast-qual -Wconversion -Wsign-conversion -Wstrict-aliasing
CXXFLAGS_RELEASE	=	$(CXXFLAGS_COMMON) -O2 -DNDEBUG
CXXFLAGS_DEBUG		=	$(CXXFLAGS_COMMON) -g3 -O0 -fsanitize=address
LIBS				=	VulkanSDK	\
						glm
LDFLAGS_COMMON		=
LDFLAGS_RELEASE		=	$(LDFLAGS_COMMON)
LDFLAGS_DEBUG		=	$(LDFLAGS_COMMON) -fsanitize=address
LDLIBS				=	-lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi
MAKEFLAGS			=	-j $(shell nproc)
CDEP				=	-MMD -MP
PRE_RUN				=	. VulkanSDK/setup-env.sh &&

# Colors
ERASE	=	\033[2K\r
GREY	=	\033[30m
RED		=	\033[31m
GREEN	=	\033[32m
YELLOW	=	\033[33m
BLUE	=	\033[34m
PINK	=	\033[35m
CYAN	=	\033[36m
WHITE	=	\033[37m
BOLD	=	\033[1m
UNDER	=	\033[4m
SUR		=	\033[7m
END		=	\033[0m

all: $(NAME)
	@printf "$(BLUE)> $(NAME): $(YELLOW)Project ready!$(END)\n"

install:
	@printf "$(BLUE)> $(NAME): $(YELLOW)Installing dependencies...$(END)\n"
	./setup.sh

$(NAME): $(OBJ_RELEASE)
	$(CC) $(CXXFLAGS_RELEASE) $^ $(LDFLAGS_RELEASE) $(LDLIBS) -o $@
	@printf "$(ERASE)$(BLUE)> $@: $(GREEN)Success!$(END)\n\n"

debug: $(OBJ_DEBUG)
	$(CC) $(CXXFLAGS_DEBUG) $^ $(LDFLAGS_DEBUG) $(LDLIBS) -o $@
	@printf "$(ERASE)$(BLUE)> $@: $(GREEN)Success!$(END)\n\n"
	@printf "$(BLUE)> $(NAME): $(YELLOW)Project ready! (Debug mode)$(END)\n"

-include $(DEP_RELEASE) $(DEP_DEBUG)

$(DIR_OBJ_RELEASE)/%.o: $(DIR_SRC)/%.cpp Makefile
	mkdir -p $(DIR_OBJ_RELEASE) $(DIRS_RELEASE)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_RELEASE) $(CDEP) $(INC) -c $< -o $@

$(DIR_OBJ_DEBUG)/%.o: $(DIR_SRC)/%.cpp Makefile
	mkdir -p $(DIR_OBJ_DEBUG) $(DIRS_DEBUG)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_DEBUG) $(CDEP) $(INC) -c $< -o $@

clean:
	@rm -rf $(DIR_OBJ_RELEASE) $(DIR_OBJ_DEBUG)
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(DIR_OBJ_RELEASE) $(DIR_OBJ_DEBUG)$(END)\n"

fclean: clean
	@rm -rf $(NAME) debug
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(NAME) debug$(END)\n"

ffclean: fclean
	@rm -rf $(LIBS)
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(LIBS)$(END)\n"

re: fclean all

run: $(NAME)
	$(PRE_RUN) ./$<

run_debug: debug
	$(PRE_RUN) ./$<

valgrind: $(NAME)
	$(PRE_RUN) valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all -s --suppressions=valgrind.supp ./$<

size: ffclean
	@echo -n "Number of files: "
	find * -type f | wc -l
	@echo -n "Total lines of code: "
	find . -type f ! -path '*/.*' -exec wc -l {} + | tail -n 1 | sed "s/  //" | sed "s/ total//"

.PHONY: all install debug clean fclean ffclean re run run_debug valgrind size
.SILENT:
