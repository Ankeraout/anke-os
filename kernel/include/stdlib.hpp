#ifndef __INCLUDE_STDLIB_HPP__
#define __INCLUDE_STDLIB_HPP__

#include <cstddef>

namespace std {
void *malloc(std::size_t p_size);
void free(void *p_ptr);
}

#endif
