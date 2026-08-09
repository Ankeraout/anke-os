#ifndef __INCLUDE_MM_MM_HPP__
#define __INCLUDE_MM_MM_HPP__

#include <cstddef>

#include "util/list.hpp"
#include "util/memoryRange.hpp"

namespace kernel {
namespace mm {
const std::size_t C_PAGE_SIZE = 4096;

std::size_t roundDownPage(std::size_t p_size);
std::size_t roundUpPage(std::size_t p_size);
void *getEndAddress(const kernel::util::MemoryRange &p_range);
void alignRange(kernel::util::MemoryRange &p_range);
}
}

#endif
