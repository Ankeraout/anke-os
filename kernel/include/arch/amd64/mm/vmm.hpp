#ifndef __INCLUDE_ARCH_AMD64_MM_VMM_HPP__
#define __INCLUDE_ARCH_AMD64_MM_VMM_HPP__

#include <cstdint>

#include "mm/mm.hpp"
#include "mm/vmm.hpp"
#include "util/list.hpp"
#include "util/memoryRange.hpp"

namespace kernel {
namespace mm {
namespace vmm {

class Context : public IContext {
public:
    Context();
    ~Context();
    static int init(void);
    virtual int alloc(void *&p_addr, std::size_t p_size, int p_flags) final;
    virtual void free(void *p_addr, std::size_t p_size) final;
    virtual int map(
        void *p_pptr,
        void *p_vptr,
        std::size_t p_size,
        int p_flags
    ) final;
    virtual void unmap(void *p_addr, std::size_t p_size) final;
    virtual int getPhysicalAddress(void *&p_pptr, void *p_vptr) final;
    virtual int use(void) final;
    int populatePml4(void);

private:
    static bool m_kernelContextInitialized;
    util::LinkedList<util::MemoryRange> m_rangePool;
    util::LinkedList<util::MemoryRange> m_allocatedPages;
    util::LinkedList<util::MemoryRange> m_freeRanges;
    __attribute__((aligned(0x1000)))
        std::uint64_t m_pml4[mm::C_PAGE_SIZE / sizeof(std::uint64_t)];

    static int initKernelMap(void);
    static int initHhdmMap(void);
    static void initRemapHhdm(void);
    void addNodeToList(
        util::LinkedList<util::MemoryRange> &p_list,
        util::LinkedListNode<util::MemoryRange> *p_node
    );
    int allocatePage(void *&p_vptr);
    int getNode(util::LinkedListNode<util::MemoryRange> *&p_node);
    int getPhysicalAddressRecursive(
        void *&p_pptr,
        void *p_vptr,
        std::uint64_t *p_currentStructure,
        int p_level
    );
    int mapRecursive(
        std::uint64_t *p_currentStructure,
        void *&p_pptr,
        void *&p_vptr,
        std::size_t &p_size,
        std::uint64_t p_pdFlags,
        std::uint64_t p_ptFlags,
        int p_level
    );
    int refillPool(void);
    void refillPoolFromPage(void *p_vptr);
    int refillPoolIfNeeded(void);
    void registerPageAllocation(void *p_vptr);
    void tryMergeNodes(
        util::LinkedList<util::MemoryRange> &p_list,
        util::LinkedListNode<util::MemoryRange> *p_node
    );
};
}
}
}

#endif
