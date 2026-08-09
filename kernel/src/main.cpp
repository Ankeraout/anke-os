#include "util/list.hpp"
#include "util/tree.hpp"
#include "mm/pmm.hpp"

extern "C" void main() {
    kernel::mm::pmm::init();

    while(1) {
        asm("hlt");
    }
}
