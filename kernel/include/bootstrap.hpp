#ifndef __INCLUDE_BOOTSTRAP_HPP__
#define __INCLUDE_BOOTSTRAP_HPP__

#include <cstddef>

#include "util/memoryRange.hpp"

namespace kernel {
namespace bootstrap {
enum class MemoryMapEntryType {
    FREE,
    RESERVED
};

struct MemoryMapEntry {
    MemoryMapEntryType m_type;
    util::MemoryRange m_range;
};

struct MemoryMap {
    MemoryMapEntry *m_memoryMap;
    std::size_t m_memoryMapLength;
};

struct KernelAddress {
    void *m_physicalAddress;
    void *m_virtualAddress;
};

struct Information {
    MemoryMap m_memoryMap;
    void *m_hhdm;
    struct KernelAddress m_kernelAddress;
};

extern "C" void bootstrap_init(void);
const struct Information *getInformation(void);
}
}

#endif
