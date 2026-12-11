#include "mm/mm.hpp"
#include "mm/pmm.hpp"
#include "mm/vmm.hpp"
#include "stdlib.hpp"

namespace std {
struct ts_header {
    std::size_t m_size;
};

void *malloc(std::size_t p_size) {
    std::size_t l_size = kernel::mm::roundUpPage(p_size + 16UL);

    void *l_pptr = kernel::mm::pmm::alloc(l_size);

    if(l_pptr == nullptr) {
        return nullptr;
    }

    void *l_vptr;

    kernel::mm::vmm::IContext& l_kernelContext(
        kernel::mm::vmm::getKernelContext()
    );

    if(
        l_kernelContext.alloc(
            l_vptr,
            l_size,
            kernel::mm::vmm::C_ALLOC_KERNEL
        ) != 0
    ) {
        kernel::mm::pmm::free(l_pptr, l_size);
        return nullptr;
    }

    if(
        l_kernelContext.map(
            l_pptr,
            l_vptr,
            l_size,
            kernel::mm::vmm::C_MAP_PROT_RW
            | kernel::mm::vmm::C_MAP_CACHE_WRITETHROUGH
        ) != 0
    ) {
        kernel::mm::pmm::free(l_pptr, l_size);
        l_kernelContext.free(l_vptr, l_size);
        return nullptr;
    }

    *reinterpret_cast<std::size_t *>(l_vptr) = l_size;

    return &reinterpret_cast<std::size_t *>(l_vptr)[1];
}

void free(void *p_ptr) {
    std::size_t *l_addr = &reinterpret_cast<std::size_t *>(p_ptr)[-1];
    std::size_t l_size = *l_addr;
    kernel::mm::vmm::IContext& l_kernelContext(
        kernel::mm::vmm::getKernelContext()
    );
    void *l_pptr;

    l_kernelContext.unmap(l_addr, l_size);
    l_kernelContext.free(l_addr, l_size);
    l_kernelContext.getPhysicalAddress(l_pptr, l_addr);
    kernel::mm::pmm::free(l_pptr, l_size);
}
}
