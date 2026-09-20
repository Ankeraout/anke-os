#include "bootstrap.hpp"
#include "mm/mm.hpp"
#include "mm/pmm.hpp"
#include "util/list.hpp"
#include "util/memoryRange.hpp"

// TODO: protect with spinlock

static kernel::util::LinkedList<kernel::util::MemoryRange> s_map;

static void tryMergeNodes(
    kernel::util::LinkedListNode<kernel::util::MemoryRange> *p_node
) {
    if(p_node->m_next == nullptr) {
        return;
    }

    void *l_endPtr = kernel::mm::getEndAddress(p_node->m_data);

    if(l_endPtr == p_node->m_next->m_data.m_ptr) {
        p_node->m_data.m_size += p_node->m_next->m_data.m_size;
        p_node->m_next = p_node->m_next->m_next;
    }
}

int kernel::mm::pmm::init(void) {
    const bootstrap::Information *l_information =
        bootstrap::getInformation();

    g_pmm_hhdm = l_information->m_hhdm;

    for(
        int l_index = l_information->m_memoryMap.m_memoryMapLength - 1;
        l_index >= 0;
        l_index--
    ) {
        bootstrap::MemoryMapEntry &l_entry(
            l_information->m_memoryMap.m_memoryMap[l_index]
        );

        if(l_entry.m_type != bootstrap::MemoryMapEntryType::FREE) {
            continue;
        }

        std::size_t l_startAddress =
            roundUpPage((std::size_t)l_entry.m_range.m_ptr);
        std::size_t l_rangeStartOffset =
            (std::size_t)l_entry.m_range.m_ptr - l_startAddress;
        
        if(l_entry.m_range.m_size < l_rangeStartOffset) {
            continue;
        }

        std::size_t l_size =
            roundDownPage(l_entry.m_range.m_size)
            - (l_startAddress - (std::size_t)l_entry.m_range.m_ptr);
        
        if(l_size == 0) {
            continue;
        }

        free((void *)l_startAddress, l_size);
    }

    return 0;
}

void *kernel::mm::pmm::alloc(std::size_t p_size) {
    const std::size_t l_size = roundUpPage(p_size);
    struct util::LinkedListNode<util::MemoryRange> *l_node = s_map.getFirst();
    
    while(l_node != nullptr) {
        if(l_node->m_data.m_size >= l_size) {
            std::size_t l_startAddress =
                (std::size_t)l_node->m_data.m_ptr
                + l_node->m_data.m_size
                - l_size;
            
            if(l_node->m_data.m_size == l_size) {
                s_map.removeNode(l_node, false);
            } else {
                l_node->m_data.m_size -= l_size;
            }

            return reinterpret_cast<void *>(l_startAddress);
        } else {
            l_node = l_node->m_next;
        }
    }

    return nullptr;
}

void kernel::mm::pmm::free(void *p_ptr, std::size_t p_size) {
    const std::size_t l_size = roundUpPage(p_size);
    util::LinkedListNode<util::MemoryRange> *l_newNode(
        reinterpret_cast<util::LinkedListNode<util::MemoryRange> *>(
            physicalToLinear(p_ptr)
        )
    );

    l_newNode->m_data.m_ptr = p_ptr;
    l_newNode->m_data.m_size = l_size;

    util::LinkedListNode<util::MemoryRange> *l_node(s_map.getFirst());

    while((l_node != nullptr) && (l_node->m_data.m_ptr < p_ptr)) {
        l_node = l_node->m_next;
    }

    if(l_node == nullptr) {
        s_map.addNode(l_newNode);

        if(l_newNode->m_previous != nullptr) {
            tryMergeNodes(l_newNode->m_previous);
        }
    } else {
        s_map.insertNodeBefore(l_node, l_newNode);

        if(l_newNode->m_previous != nullptr) {
            tryMergeNodes(l_newNode->m_previous);
        }
        
        tryMergeNodes(l_newNode);
    }
}

void kernel::mm::pmm::setHhdm(void *p_hhdm) {
    s_map.remap(g_pmm_hhdm, p_hhdm);
    g_pmm_hhdm = p_hhdm;
}
