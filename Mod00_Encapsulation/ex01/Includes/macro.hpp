#ifndef MACRO_H
#define 	MACRO_H

# define AXIS_X 'x'
# define AXIS_Y 'y'

# define MAX_GRAPH_SIZE 100

#if defined(DEBUG) && DEBUG
  #define DBG_MSG(msg) (std::cout << (msg) << std::endl)
#else
  #define DBG_MSG(msg) ((void)0)
#endif

#endif