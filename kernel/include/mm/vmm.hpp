#ifndef __INCLUDE_MM_VMM_HPP__
#define __INCLUDE_MM_VMM_HPP__

#include <cstddef>

namespace kernel {
namespace mm {
namespace vmm {
constexpr int C_ALLOC_KERNEL = (1 << 0);
constexpr int C_ALLOC_USER = 0;

constexpr int C_MAP_PROT = (3 << 1);
constexpr int C_MAP_PROT_RO = 0;
constexpr int C_MAP_PROT_RW = (1 << 1);
constexpr int C_MAP_PROT_X = (1 << 2);
constexpr int C_MAP_PROT_RX = C_MAP_PROT_RW | C_MAP_PROT_X;
constexpr int C_MAP_CACHE = (7 << 3);
constexpr int C_MAP_CACHE_WRITEBACK = 0;
constexpr int C_MAP_CACHE_WRITETHROUGH = (1 << 3);
constexpr int C_MAP_CACHE_UNCACHED_MTRR = (2 << 3);
constexpr int C_MAP_CACHE_UNCACHED = (3 << 3);
constexpr int C_MAP_CACHE_WRITEPROTECT = (4 << 3);
constexpr int C_MAP_CACHE_WRITECOMBINING = (5 << 3);

class IContext {
public:
    virtual int alloc(void *&p_addr, std::size_t p_size, int p_flags) = 0;
    virtual void free(void *p_addr, std::size_t p_size) = 0;
    virtual int map(
        void *p_pptr,
        void *p_vptr,
        std::size_t p_size,
        int p_flags
    ) = 0;
    virtual void unmap(void *p_vptr, std::size_t p_size) = 0;
    virtual int getPhysicalAddress(void *&p_pptr, void *p_vptr) = 0;
    virtual int use(void) = 0;
};

IContext &getKernelContext();
}
}
}

#endif
