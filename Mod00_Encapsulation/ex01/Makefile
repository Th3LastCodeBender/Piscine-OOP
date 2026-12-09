NAME = IdKWImDoing

CC = c++
FLAGS = -Wall -Wextra -Werror -g
DEBUG ?= 0
CPPFLAGS = -std=c++98 -DDEBUG=$(DEBUG)

SRCS = mainTest.cpp $(addprefix Graph/, Graph.cpp Vector.cpp)

OBJ_DIR = obj
OBJS = $(SRCS:%.cpp=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

RUN_ARGS := $(filter-out run val all clean fclean gdb re debug,$(MAKECMDGOALS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) $(FLAGS) $(CPPFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: fclean
	$(MAKE) --no-print-directory DEBUG=1 run $(RUN_ARGS)

run: $(NAME)
	clear ; ./$(NAME) $(RUN_ARGS)

val: $(NAME)
	clear ; valgrind ./$(NAME) $(RUN_ARGS)

gdb: $(NAME)
	clear ; gdb --args ./$(NAME) $(RUN_ARGS)

.PHONY: all clean fclean re run val gdb debug

-include $(DEPS)

%:
	@:

.SILENT: