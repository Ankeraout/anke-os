#include <cstdint>

#include "mm/mm.hpp"

std::size_t kernel::mm::roundDownPage(std::size_t p_size) {
    return p_size & ~(C_PAGE_SIZE - 1);
}

std::size_t kernel::mm::roundUpPage(std::size_t p_size) {
    size_t l_size = roundDownPage(p_size);

    if(p_size != l_size) {
        return l_size + C_PAGE_SIZE;
    }

    return p_size;
}

void *kernel::mm::getEndAddress(
    const kernel::util::MemoryRange &p_range
) {
    return (void *)((std::uintptr_t)p_range.m_ptr + p_range.m_size);
}

void kernel::mm::alignRange(kernel::util::MemoryRange &p_range) {
    std::size_t l_pageOffset =
        ((std::uintptr_t)p_range.m_ptr) & (C_PAGE_SIZE - 1);

    p_range.m_ptr = (void *)(((std::uintptr_t)p_range.m_ptr) - l_pageOffset);
    p_range.m_size = roundUpPage(p_range.m_size + l_pageOffset);
}
