#ifndef __INCLUDE_UTIL_MEMORYRANGE_HPP__
#define __INCLUDE_UTIL_MEMORYRANGE_HPP__

#include <cstddef>

namespace kernel {
namespace util {
struct MemoryRange {
    void *m_ptr;
    size_t m_size;
};
}
}

#endif
