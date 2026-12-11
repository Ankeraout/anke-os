#include "common.hpp"
#include "stdlib.hpp"

extern "C" int __cxa_atexit(
    void (*p_destructor) (void *),
    void *p_arg,
    void *p_dso
) {
    M_UNUSED_PARAMETER(p_destructor);
    M_UNUSED_PARAMETER(p_arg);
    M_UNUSED_PARAMETER(p_dso);

    return 0;
}

extern "C" void __cxa_finalize(void *p_f) {
    M_UNUSED_PARAMETER(p_f);
}

void *operator new(std::size_t p_size) {
    return std::malloc(p_size);
}

void *operator new[](size_t p_size) {
    return std::malloc(p_size);
}

void operator delete(void *p_ptr) {
    std::free(p_ptr);
}

void operator delete(void *p_ptr, std::size_t p_size) {
    M_UNUSED_PARAMETER(p_size);

    std::free(p_ptr);
}

void operator delete[](void *p_ptr) {
    std::free(p_ptr);
}

void operator delete[](void *p_ptr, std::size_t p_size) {
    M_UNUSED_PARAMETER(p_size);

    std::free(p_ptr);
}
