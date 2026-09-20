#include "arch/amd64/mm/vmm.hpp"
#include "mm/pmm.hpp"
#include "printk.hpp"
#include "util/list.hpp"
#include "util/tree.hpp"

extern "C" void main() {
    kernel::printk("Initializing PMM...\n");

    int l_error = kernel::mm::pmm::init();

    if(l_error != 0) {
        kernel::printk("Failed to initialize PMM.\n");
        return;
    }

    kernel::printk("Initializing VMM...\n");

    l_error = kernel::mm::vmm::Context::init();

    if(l_error != 0) {
        kernel::printk("Failed to initialize VMM.\n");
        return;
    }

    kernel::printk("Ready.\n");

    while(1) {
        asm("hlt");
    }
}
