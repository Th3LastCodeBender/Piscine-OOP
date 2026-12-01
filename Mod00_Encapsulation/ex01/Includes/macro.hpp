#ifndef MACRO_H
#define 	MACRO_H

# define X 'X'
# define Y 'Y'

#if defined(DEBUG) && DEBUG
  #define DBG_MSG(msg) (std::cout << (msg) << std::endl)
#else
  #define DBG_MSG(msg) ((void)0)
#endif

#endif