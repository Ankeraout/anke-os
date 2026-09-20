#ifndef __INCLUDE_UTIL_MEMORYRANGE_HPP__
#define __INCLUDE_UTIL_MEMORYRANGE_HPP__

#include <cstddef>
#include <cstdint>

namespace kernel {
namespace util {
struct MemoryRange {
    void *m_ptr;
    std::size_t m_size;
    bool overlaps(const struct MemoryRange &p_range) const;
};
}
}

#endif
