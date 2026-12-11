#include <cstddef>

#include "arch/amd64/asm.hpp"
#include "arch/amd64/mm/vmm.hpp"
#include "bootstrap.hpp"
#include "mm/mm.hpp"
#include "mm/pmm.hpp"
#include "mm/vmm.hpp"
#include "string.hpp"
#include "util/list.hpp"
#include "util/memoryRange.hpp"

namespace kernel {
namespace mm {
namespace vmm {
static constexpr std::size_t C_ENTRIES_PER_PAGE =
    C_PAGE_SIZE / sizeof(util::LinkedListNode<util::MemoryRange>);

static constexpr std::uint64_t C_PAGING_XD = 1LU << 63LU;
static constexpr std::uint64_t C_PAGING_G = 1 << 8;
static constexpr std::uint64_t C_PAGING_PAT = 1 << 7;
static constexpr std::uint64_t C_PAGING_D = 1 << 6;
static constexpr std::uint64_t C_PAGING_A = 1 << 5;
static constexpr std::uint64_t C_PAGING_PCD = 1 << 4;
static constexpr std::uint64_t C_PAGING_PWT = 1 << 3;
static constexpr std::uint64_t C_PAGING_US = 1 << 2;
static constexpr std::uint64_t C_PAGING_RW = 1 << 1;
static constexpr std::uint64_t C_PAGING_P = 1 << 0;
static constexpr std::uint64_t C_PAGING_LEVELS = 4;
static constexpr std::uint64_t C_PAGING_LEVEL_PT = 0;
static constexpr std::uint64_t C_PAGING_LEVEL_PD = 1;
static constexpr std::uint64_t C_PAGING_LEVEL_PDPT = 2;
static constexpr std::uint64_t C_PAGING_LEVEL_PML4 = 3;
static constexpr std::uintptr_t C_HHDM_ADDRESS = 0xffff800000000000;

static const std::uint64_t s_shiftTable[C_PAGING_LEVELS] = {
    12,
    21,
    30,
    39
};

static Context s_kernelContext;
static bool s_kernelContextInitialized = false;

extern "C" {
extern int g_kernelStart;
extern int g_kernelTextStart;
extern int g_kernelTextEnd;
extern int g_kernelRodataStart;
extern int g_kernelRodataEnd;
extern int g_kernelDataStart;
extern int g_kernelDataEnd;
extern int g_kernelBssStart;
extern int g_kernelBssEnd;
}

int Context::init(void) {
    if(s_kernelContextInitialized) {
        return -1;
    }

    // Populate kernel PML4
    int l_error = s_kernelContext.populatePml4();

    if(l_error != 0) {
        return l_error;
    }

    l_error = Context::initKernelMap();

    if(l_error != 0) {
        return l_error;
    }

    l_error = Context::initHhdmMap();

    if(l_error != 0) {
        return l_error;
    }

    s_kernelContext.use();

    Context::initRemapHhdm();

    s_kernelContextInitialized = true;

    return 0;
}

int Context::initKernelMap(void) {
    std::uintptr_t l_kernelPhysicalAddress = reinterpret_cast<std::uintptr_t>(
        bootstrap::getInformation()->m_kernelAddress.m_physicalAddress
    );
    std::uintptr_t l_kernelStart =
        reinterpret_cast<std::uintptr_t>(&g_kernelStart);
    std::uintptr_t l_kernelTextStart =
        reinterpret_cast<std::uintptr_t>(&g_kernelTextStart);
    std::uintptr_t l_kernelTextEnd =
        reinterpret_cast<std::uintptr_t>(&g_kernelTextEnd);
    std::uintptr_t l_kernelRodataStart =
        reinterpret_cast<std::uintptr_t>(&g_kernelRodataStart);
    std::uintptr_t l_kernelRodataEnd =
        reinterpret_cast<std::uintptr_t>(&g_kernelRodataEnd);
    std::uintptr_t l_kernelDataStart =
        reinterpret_cast<std::uintptr_t>(&g_kernelDataStart);
    std::uintptr_t l_kernelDataEnd =
        reinterpret_cast<std::uintptr_t>(&g_kernelDataEnd);
    std::uintptr_t l_kernelBssStart =
        reinterpret_cast<std::uintptr_t>(&g_kernelBssStart);
    std::uintptr_t l_kernelBssEnd =
        reinterpret_cast<std::uintptr_t>(&g_kernelBssEnd);
    std::ptrdiff_t l_kernelTextLength =
        mm::roundUpPage(l_kernelTextEnd - l_kernelTextStart);
    std::ptrdiff_t l_kernelRodataLength =
        mm::roundUpPage(l_kernelRodataEnd - l_kernelRodataStart);
    std::ptrdiff_t l_kernelDataLength =
        mm::roundUpPage(l_kernelDataEnd - l_kernelDataStart);
    std::ptrdiff_t l_kernelBssLength =
        mm::roundUpPage(l_kernelBssEnd - l_kernelBssStart);
    std::ptrdiff_t l_kernelTextOffset = l_kernelTextStart - l_kernelStart;
    std::ptrdiff_t l_kernelRodataOffset =
        l_kernelRodataStart - l_kernelStart;
    std::ptrdiff_t l_kernelDataOffset = l_kernelDataStart - l_kernelStart;
    std::ptrdiff_t l_kernelBssOffset = l_kernelBssStart - l_kernelStart;

    int l_error = s_kernelContext.map(
        reinterpret_cast<void *>(l_kernelPhysicalAddress + l_kernelTextOffset),
        &g_kernelTextStart,
        l_kernelTextLength,
        C_MAP_PROT_RX | C_MAP_CACHE_WRITEPROTECT
    );

    if(l_error != 0) {
        return l_error;
    }

    l_error = s_kernelContext.map(
        reinterpret_cast<void *>(
            l_kernelPhysicalAddress + l_kernelRodataOffset
        ),
        &g_kernelRodataStart,
        l_kernelRodataLength,
        C_MAP_PROT_RO | C_MAP_CACHE_WRITEPROTECT
    );

    if(l_error != 0) {
        return l_error;
    }

    l_error = s_kernelContext.map(
        reinterpret_cast<void *>(
            l_kernelPhysicalAddress + l_kernelDataOffset
        ),
        &g_kernelDataStart,
        l_kernelDataLength,
        C_MAP_PROT_RW | C_MAP_CACHE_WRITETHROUGH
    );

    if(l_error != 0) {
        return l_error;
    }

    l_error = s_kernelContext.map(
        reinterpret_cast<void *>(
            l_kernelPhysicalAddress + l_kernelBssOffset
        ),
        &g_kernelBssStart,
        l_kernelBssLength,
        C_MAP_PROT_RW | C_MAP_CACHE_WRITETHROUGH
    );

    return l_error;
}

int Context::initHhdmMap(void) {
    const bootstrap::Information *l_information = bootstrap::getInformation();
    util::MemoryRange l_memoryRangeKernel = {
        .m_ptr = reinterpret_cast<void *>(0xffffffff80000000),
        .m_size = 0x0000000080000000
    };

    util::MemoryRange l_memoryRangeUser = {
        .m_ptr = nullptr,
        .m_size = 0x0000800000000000
    };

    for(
        std::size_t l_index = 0;
        l_index < l_information->m_memoryMap.m_memoryMapLength;
        l_index++
    ) {
        const bootstrap::MemoryMapEntry *l_entry =
            &l_information->m_memoryMap.m_memoryMap[l_index];

        std::uintptr_t l_paddr =
            reinterpret_cast<std::uintptr_t>(l_entry->m_range.m_ptr);
        std::uintptr_t l_vaddr = l_paddr + C_HHDM_ADDRESS;

        util::MemoryRange l_range = {
            .m_ptr = reinterpret_cast<void *>(l_vaddr),
            .m_size = l_entry->m_range.m_size
        };

        if(
            (l_range.overlaps(l_memoryRangeKernel))
            || (l_range.overlaps(l_memoryRangeUser))
        ) {
            continue;
        }

        int l_error = s_kernelContext.map(
            l_entry->m_range.m_ptr,
            reinterpret_cast<void *>(l_vaddr),
            l_entry->m_range.m_size,
            C_MAP_PROT_RW | C_MAP_CACHE_WRITEBACK
        );

        if(l_error != 0) {
            return l_error;
        }
    }

    return 0;
}

void Context::initRemapHhdm(void) {
    void *l_oldHhdm = pmm::physicalToLinear(nullptr);

    pmm::setHhdm(reinterpret_cast<void *>(C_HHDM_ADDRESS));

    s_kernelContext.m_allocatedPages.remap(
        l_oldHhdm,
        reinterpret_cast<void *>(C_HHDM_ADDRESS)
    );
    s_kernelContext.m_freeRanges.remap(
        l_oldHhdm,
        reinterpret_cast<void *>(C_HHDM_ADDRESS)
    );
    s_kernelContext.m_rangePool.remap(
        l_oldHhdm,
        reinterpret_cast<void *>(C_HHDM_ADDRESS)
    );
}

Context::Context() {
    if(s_kernelContextInitialized) {
        std::memset(this->m_pml4, 0, mm::C_PAGE_SIZE / 2);
        std::memcpy(
            &this->m_pml4[256],
            &s_kernelContext.m_pml4[256],
            2048
        );

        this->free(nullptr, 0x0000800000000000);

        std::memcpy(
            &this->m_pml4[256],
            &s_kernelContext.m_pml4[256],
            2048
        );
    } else {
        std::memset(this->m_pml4, 0, mm::C_PAGE_SIZE);
    }
}

Context::~Context() {
    // TODO
}

int Context::alloc(void *&p_addr, std::size_t p_size, int p_flags) {
    util::LinkedListNode<util::MemoryRange> *l_node =
        this->m_freeRanges.getFirst();
    std::size_t l_size = mm::roundUpPage(p_size);
    
    bool l_requireKernel = (p_flags & 1) == C_ALLOC_KERNEL;
    
    while(l_node != nullptr) {
        bool l_isKernel = (
            reinterpret_cast<std::uintptr_t>(l_node->m_data.m_ptr)
            & (1UL << 63UL)
        ) != 0UL;
        
        if(l_requireKernel ^ l_isKernel) {
            continue;
        }
        
        if(l_node->m_data.m_size < l_size) {
            continue;
        }

        break;
    }

    if(l_node == nullptr) {
        return -1;
    }

    l_node->m_data.m_size -= p_size;

    if(l_node->m_data.m_size == 0) {
        this->m_freeRanges.removeNode(l_node, false);
        this->m_rangePool.addNode(l_node);
    }
    
    p_addr = reinterpret_cast<void *>(
        reinterpret_cast<std::uintptr_t>(l_node->m_data.m_ptr) + p_size
    );

    return 0;
}

void Context::free(void *p_addr, std::size_t p_size) {
    util::LinkedListNode<util::MemoryRange> *l_node;
    
    if(this->getNode(l_node) != 0) {
        // TODO: unhandled error case
        return;
    }

    l_node->m_data.m_ptr = p_addr;
    l_node->m_data.m_size = mm::roundUpPage(p_size);

    this->addNodeToList(this->m_freeRanges, l_node);
}

int Context::map(void *p_pptr, void *p_vptr, std::size_t p_size, int p_flags) {
    std::uint64_t l_pdFlags = C_PAGING_RW | C_PAGING_US | C_PAGING_P;
    std::uint64_t l_ptFlags = C_PAGING_US | C_PAGING_P;

    // Check that the range is aligned
    std::uintptr_t l_pptr = reinterpret_cast<std::uintptr_t>(p_pptr);
    std::uintptr_t l_vptr = reinterpret_cast<std::uintptr_t>(p_vptr);

    if((l_pptr & 0xfff) != 0) {
        return -1;
    }
    
    if((l_vptr & 0xfff) != 0) {
        return -1;
    }

    if((p_size & 0xfff) != 0) {
        return -1;
    }

    // TODO: sanity checks (user/kernel overlapping)

    if((p_flags & C_MAP_PROT_X) == 0) {
        l_ptFlags |= C_PAGING_XD;
    }

    if((p_flags & C_MAP_PROT_RW) != 0) {
        l_ptFlags |= C_PAGING_RW;
    }

    return mapRecursive(
        s_kernelContext.m_pml4,
        p_pptr,
        p_vptr,
        p_size,
        l_pdFlags,
        l_ptFlags,
        C_PAGING_LEVEL_PML4
    );
}

void Context::unmap(void *p_addr, std::size_t p_size) {
    // TODO: Call unmapRecursive
}

int Context::getPhysicalAddress(void *&p_pptr, void *p_vptr) {
    return getPhysicalAddressRecursive(
        p_pptr,
        p_vptr,
        this->m_pml4,
        C_PAGING_LEVEL_PML4
    );
}

int Context::use(void) {
    void *l_pml4Address;
    
    int l_error = this->getPhysicalAddress(
        l_pml4Address,
        reinterpret_cast<void *>(this->m_pml4)
    );

    if(l_error != 0) {
        return l_error;
    }

    assembly::writeCr3(reinterpret_cast<std::uint64_t>(l_pml4Address));

    return 0;
}

int Context::populatePml4(void) {
    for(int l_index = 256; l_index < 512; l_index++) {
        void *l_page = pmm::alloc(mm::C_PAGE_SIZE);

        if(l_page == nullptr) {
            return -1;
        }

        std::memset(pmm::physicalToLinear(l_page), 0, mm::C_PAGE_SIZE);

        this->m_pml4[l_index] =
            reinterpret_cast<std::uintptr_t>(l_page) | C_PAGING_P | C_PAGING_RW;
    }

    return 0;
}

void Context::addNodeToList(
    util::LinkedList<util::MemoryRange> &p_list,
    util::LinkedListNode<util::MemoryRange> *p_node
) {
    util::LinkedListNode<util::MemoryRange> *l_nextNode =
        p_list.getFirst();
    
    while(
        (l_nextNode != nullptr)
        && (l_nextNode->m_data.m_ptr < p_node->m_data.m_ptr)
    ) {
        l_nextNode = l_nextNode->m_next;
    }

    if(l_nextNode == nullptr) {
        p_list.addNode(p_node);
    } else {
        p_list.insertNodeBefore(l_nextNode, p_node);
    }

    if(p_node->m_previous != nullptr) {
        this->tryMergeNodes(p_list, p_node->m_previous);
    }

    this->tryMergeNodes(p_list, p_node);
}

int Context::allocatePage(void *&p_vptr) {
    void *l_pptr = pmm::alloc(mm::C_PAGE_SIZE);
    void *l_vptr = pmm::physicalToLinear(l_pptr);

    if(l_pptr == nullptr) {
        return -1;
    }

    if(this->m_rangePool.getLength() == 0) {
        this->refillPoolFromPage(pmm::physicalToLinear(l_pptr));
        this->registerPageAllocation(l_vptr);

        return this->allocatePage(p_vptr);
    } else {
        this->registerPageAllocation(l_vptr);
        p_vptr = l_vptr;
    }

    return 0;
}

int Context::getNode(util::LinkedListNode<util::MemoryRange> *&p_node) {
    int l_error = this->refillPoolIfNeeded();

    if(l_error != 0) {
        return l_error;
    }

    p_node = this->m_rangePool.getLast();
    
    this->m_rangePool.removeNode(p_node, false);

    return 0;
}

int Context::getPhysicalAddressRecursive(
    void *&p_pptr,
    void *p_vptr,
    std::uint64_t *p_currentStructure,
    int p_level
) {
    std::uintptr_t l_vptr = reinterpret_cast<std::uintptr_t>(p_vptr);
    std::size_t l_structureIndex =
        (l_vptr >> s_shiftTable[p_level]) & 0x1ff;
    std::uint64_t l_structureValue = p_currentStructure[l_structureIndex];
    std::uint64_t l_structureValueMasked =
        l_structureValue & 0x000ffffffffff000;

    if(p_level == C_PAGING_LEVEL_PT) {
        if((l_structureValue & C_PAGING_P) == 0) {
            return -1;
        } else {
            std::size_t l_pageOffset = l_vptr & 0xfff;

            p_pptr = reinterpret_cast<void *>(
                l_structureValueMasked + l_pageOffset
            );

            return 0;
        }
    } else {
        if((l_structureValue & C_PAGING_P) == 0) {
            return -1;
        }

        void *l_nextStructure = pmm::physicalToLinear(
            reinterpret_cast<void *>(l_structureValueMasked)
        );

        return getPhysicalAddressRecursive(
            p_pptr,
            p_vptr,
            reinterpret_cast<std::uint64_t *>(l_nextStructure),
            p_level - 1
        );
    }
}

int Context::mapRecursive(
    std::uint64_t *p_currentStructure,
    void *&p_pptr,
    void *&p_vptr,
    std::size_t &p_size,
    std::uint64_t p_pdFlags,
    std::uint64_t p_ptFlags,
    int p_level
) {
    std::uintptr_t l_vptr = reinterpret_cast<std::uintptr_t>(p_vptr);
    unsigned int l_structureIndex = (l_vptr >> s_shiftTable[p_level]) & 0x1ff;

    while((p_size > 0) && (l_structureIndex < 512)) {
        if(p_level == C_PAGING_LEVEL_PT) {
            p_currentStructure[l_structureIndex] =
                reinterpret_cast<std::uint64_t>(p_pptr) | p_ptFlags;

            l_structureIndex++;
            p_size -= mm::C_PAGE_SIZE;

            p_pptr = reinterpret_cast<void *>(
                reinterpret_cast<std::uintptr_t>(p_pptr) + mm::C_PAGE_SIZE
            );
            p_vptr = reinterpret_cast<void *>(
                reinterpret_cast<std::uintptr_t>(p_vptr) + mm::C_PAGE_SIZE
            );
        } else {
            if((p_currentStructure[l_structureIndex] & C_PAGING_P) == 0) {
                void *l_structure;
                int l_error = allocatePage(l_structure);

                if(l_error != 0) {
                    return l_error;
                }
                
                std::memset(l_structure, 0, mm::C_PAGE_SIZE);

                p_currentStructure[l_structureIndex] =
                    reinterpret_cast<std::uint64_t>(
                        pmm::linearToPhysical(l_structure)
                    ) | p_pdFlags;
            }

            std::uint64_t *l_structure = reinterpret_cast<std::uint64_t *>(
                pmm::physicalToLinear(
                    reinterpret_cast<void *>(
                        p_currentStructure[l_structureIndex]
                        & 0x000ffffffffff000
                    )
                )
            );

            int l_error = mapRecursive(
                l_structure,
                p_pptr,
                p_vptr,
                p_size,
                p_pdFlags,
                p_ptFlags,
                p_level - 1
            );

            if(l_error != 0) {
                return l_error;
            } else {
                l_structureIndex++;
            }
        }
    }

    return 0;
}

int Context::refillPool(void) {
    void *l_newPage;
    int l_error = this->allocatePage(l_newPage);

    if(l_error != 0) {
        return l_error;
    }

    this->refillPoolFromPage(l_newPage);

    return 0;
}

void Context::refillPoolFromPage(void *p_vptr) {
    util::LinkedListNode<util::MemoryRange> *l_newEntries =
        reinterpret_cast<util::LinkedListNode<util::MemoryRange> *>(p_vptr);

    for(std::size_t l_i = 0; l_i < C_ENTRIES_PER_PAGE; l_i++) {
        this->m_rangePool.addNode(&l_newEntries[l_i]);
    }
}

int Context::refillPoolIfNeeded(void) {
    if(this->m_rangePool.getLength() == 0) {
        return this->refillPool();
    }

    return 0;
}

void Context::registerPageAllocation(void *p_vptr) {
    util::LinkedListNode<util::MemoryRange> *l_node;

    if(this->getNode(l_node) != 0) {
        return; // TODO: unhandled error case
    }
    
    l_node->m_data.m_ptr = p_vptr;
    l_node->m_data.m_size = mm::C_PAGE_SIZE;

    this->addNodeToList(this->m_allocatedPages, l_node);
}


void Context::tryMergeNodes(
    util::LinkedList<util::MemoryRange> &p_list,
    util::LinkedListNode<util::MemoryRange> *p_node
) {
    if(p_node->m_next == nullptr) {
        return;
    }

    std::uintptr_t l_endAddress =
        reinterpret_cast<std::uintptr_t>(p_node->m_data.m_ptr)
        + p_node->m_data.m_size;
    std::uintptr_t l_nextStartAddress =
        reinterpret_cast<std::uintptr_t>(p_node->m_next->m_data.m_ptr);
    
    if(l_endAddress == l_nextStartAddress) {
        util::LinkedListNode<util::MemoryRange> *l_nodeToFree = p_node->m_next;
        p_node->m_data.m_size += l_nodeToFree->m_data.m_size;
        p_node->m_next = l_nodeToFree->m_next;
        p_list.removeNode(l_nodeToFree, false);
        this->m_rangePool.addNode(l_nodeToFree);
    }
}

IContext &getKernelContext() {
    return s_kernelContext;
}
}
}
}
