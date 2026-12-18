# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qpupier <qpupier@student.42lyon.fr>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/06 16:55:18 by qpupier           #+#    #+#              #
#    Updated: 2026/12/11 19:51:51 by qpupier          ###   ########lyon.fr    #
#                                                                              #
# **************************************************************************** #

NAME				=	ft_vox
DIR_SRCS			=	sources
DIR_OBJS_RELEASE	=	.objects
DIR_OBJS_DEBUG		=	.objects_debug
DIR_INCS			=	includes 			\
						librairies/imgui 	\
						librairies/imgui/backends
DIR_LIBS			=	librairies
DIR_SHADERS			=	shaders
LST_SRCS			=	main.cpp										\
						Vulkan/VulkanApp.cpp							\
						Vulkan/buffer.cpp								\
						Vulkan/command.cpp								\
						Vulkan/descriptor.cpp							\
						Vulkan/device.cpp								\
						Vulkan/image.cpp								\
						Vulkan/instance.cpp								\
						Vulkan/pipeline.cpp								\
						Vulkan/ressources.cpp							\
						Vulkan/surface.cpp								\
						Vulkan/swapchain.cpp							\
						Vulkan/sync.cpp									\
						Vulkan/texture.cpp								\
						AABB.cpp										\
						Camera.cpp										\
						Chunk.cpp										\
						Ft_vox.cpp										\
						Plane.cpp										\
						World.cpp										\
						biomes.cpp										\
						Noise.cpp										\
						break_block.cpp									\
						events.cpp										\
						greedy_meshing.cpp								\
						utils.cpp										\
						librairies/imgui/imgui.cpp 						\
						librairies/imgui/imgui_demo.cpp 				\
						librairies/imgui/imgui_draw.cpp 				\
						librairies/imgui/imgui_tables.cpp				\
						librairies/imgui/imgui_widgets.cpp				\
						librairies/imgui/backends/imgui_impl_glfw.cpp 	\
						librairies/imgui/backends/imgui_impl_vulkan.cpp

LST_OBJS			=	$(LST_SRCS:.cpp=.o)
LST_DEPS			=	$(LST_OBJS:.o=.d)
LST_LIBS			=	VulkanSDK	\
						glm
LST_INCS			=	$(DIR_INCS)
LST_INCS			+=	$(DIR_LIBS)
LST_INCS			+=	$(addprefix $(DIR_LIBS)/, $(LST_LIBS))
LST_SHADERS			=	vert.spv	\
						frag.spv
SHADERS				=	$(addprefix $(DIR_SHADERS)/, $(LST_SHADERS))
DIR_VULKAN_SDK		=	$(DIR_LIBS)/VulkanSDK
GLSLC				=	$(DIR_VULKAN_SDK)/x86_64/bin/glslc
SRCS				=	$(addprefix $(DIR_SRCS)/, $(LST_SRCS))
OBJS_RELEASE		=	$(addprefix $(DIR_OBJS_RELEASE)/, $(LST_OBJS))
OBJS_DEBUG			=	$(addprefix $(DIR_OBJS_DEBUG)/, $(LST_OBJS))
DEPS_RELEASE		=	$(addprefix $(DIR_OBJS_RELEASE)/, $(LST_DEPS))
DEPS_DEBUG			=	$(addprefix $(DIR_OBJS_DEBUG)/, $(LST_DEPS))
INCS				=	$(addprefix -I./, $(LST_INCS))
LIBS				=	$(addprefix $(DIR_LIB)/, $(LST_LIB))
DIRS_RELEASE		=	$(addprefix $(DIR_OBJS_RELEASE)/, $(LST_DIRS))
DIRS_DEBUG			=	$(addprefix $(DIR_OBJS_DEBUG)/, $(LST_DIRS))
SHELL				=	/bin/sh
CC					=	g++
CXXFLAGS_COMMON		=	-std=c++23  #-W# -Wall -Wextra -Werror# -Wshadow -Wold-style-cast -Wcast-qual -Wconversion -Wsign-conversion -Wstrict-aliasing
CXXFLAGS_RELEASE	=	$(CXXFLAGS_COMMON) -g0 -DNDEBUG
CXXFLAGS_DEBUG		=	$(CXXFLAGS_COMMON) -g3 -O0 -fsanitize=address -DNDEBUG
LDFLAGS_COMMON		=
LDFLAGS_RELEASE		=	$(LDFLAGS_COMMON)
LDFLAGS_DEBUG		=	$(LDFLAGS_COMMON) -fsanitize=address
LDLIBS				=	-lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi
MAKEFLAGS			=	-j $(shell nproc)
CDEP				=	-MMD -MP
PRE_RUN				=	. $(DIR_LIBS)/VulkanSDK/setup-env.sh &&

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

$(NAME): $(OBJS_RELEASE)
	$(CC) $(CXXFLAGS_RELEASE) $^ $(LDFLAGS_RELEASE) $(LDLIBS) -o $@
	@printf "$(ERASE)$(BLUE)> $@: $(GREEN)Success!$(END)\n\n"

debug: $(OBJS_DEBUG)
	$(CC) $(CXXFLAGS_DEBUG) $^ $(LDFLAGS_DEBUG) $(LDLIBS) -o $@
	@printf "$(ERASE)$(BLUE)> $@: $(GREEN)Success!$(END)\n\n"
	@printf "$(BLUE)> $(NAME): $(YELLOW)Project ready! (Debug mode)$(END)\n"

-include $(DEPS_RELEASE) $(DEPS_DEBUG)

$(DIR_OBJS_RELEASE)/%.o: $(DIR_SRCS)/%.cpp $(SHADERS) Makefile
	mkdir -p $(dir $@)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_RELEASE) $(CDEP) $(INCS) -c $< -o $@

$(DIR_OBJS_RELEASE)/$(DIR_LIBS)/%.o: $(DIR_LIBS)/%.cpp $(SHADERS) Makefile
	mkdir -p $(dir $@)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_RELEASE) $(CDEP) $(INCS) -c $< -o $@

$(DIR_OBJS_DEBUG)/$(DIR_LIBS)/%.o: $(DIR_LIBS)/%.cpp $(SHADERS) Makefile
	mkdir -p $(dir $@)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_DEBUG) $(CDEP) $(INCS) -c $< -o $@

$(DIR_OBJS_DEBUG)/%.o: $(DIR_SRCS)/%.cpp $(SHADERS) Makefile
	mkdir -p $(dir $@)
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(CC) $(CXXFLAGS_DEBUG) $(CDEP) $(INCS) -c $< -o $@

$(DIR_SHADERS)/%.spv: $(DIR_SHADERS)/shader.%
	@printf "$(ERASE)$(BLUE)> Compilation:$(END) $<	"
	$(GLSLC) $< -o $@


clean:
	@rm -rf $(DIR_OBJS_RELEASE) $(DIR_OBJS_DEBUG)
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(DIR_OBJS_RELEASE) $(DIR_OBJS_DEBUG)$(END)\n"
fclean: clean
	@rm -rf $(NAME) debug
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(NAME) debug$(END)\n"

ffclean: fclean
	@rm -rf $(DIR_LIBS)
	@rm -rf $(DIR_SHADERS)/*.spv
	@printf "$(ERASE)$(ERASE)$(BLUE)> Deleted: $(RED)$(DIR_LIBS) $(DIR_SHADERS)/*.spv$(END)\n"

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
