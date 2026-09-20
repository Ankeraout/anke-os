#include "util/memoryRange.hpp"

bool kernel::util::MemoryRange::overlaps(
    const struct MemoryRange &p_range
) const {
    std::uintptr_t l_ptr1 = reinterpret_cast<std::uintptr_t>(this->m_ptr);
    std::uintptr_t l_ptr2 = reinterpret_cast<std::uintptr_t>(p_range.m_ptr);
    
    if(l_ptr1 <= l_ptr2) {
        return (l_ptr2 - l_ptr1) < this->m_size;
    } else {
        return (l_ptr1 - l_ptr2) < p_range.m_size;
    }
}
