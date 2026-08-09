#ifndef __INCLUDE_MM_PMM_HPP__
#define __INCLUDE_MM_PMM_HPP__

#include <cstddef>
#include <cstdint>

namespace kernel {
namespace mm {
namespace pmm {
extern "C" {
extern void *g_pmm_hhdm;
}

int init(void);
void *alloc(std::size_t p_size);
void free(void *p_ptr, std::size_t p_size);

static inline void *linearToPhysical(void *p_ptr) {
    return (void *)((std::uintptr_t)p_ptr - (std::uintptr_t)g_pmm_hhdm);
}

static inline void *physicalToLinear(void *p_ptr) {
    return (void *)((std::uintptr_t)p_ptr + (std::uintptr_t)g_pmm_hhdm);
}
}
}
}

#endif
