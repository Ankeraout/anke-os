#ifndef __INCLUDE_ARCH_AMD64_ASM_HPP__
#define __INCLUDE_ARCH_AMD64_ASM_HPP__

#include <cstdint>

namespace kernel {
namespace assembly {
static inline void outb(std::uint16_t p_port, std::uint8_t p_value) {
    asm volatile("outb %0, %1" :: "a"(p_value), "Nd"(p_port));
}

static inline void outw(std::uint16_t p_port, std::uint16_t p_value) {
    asm volatile("outw %0, %1" :: "a"(p_value), "Nd"(p_port));
}

static inline void outl(std::uint16_t p_port, std::uint32_t p_value) {
    asm volatile("outl %0, %1" :: "a"(p_value), "Nd"(p_port));
}

static inline std::uint64_t readCr3(void) {
    std::uint64_t l_returnValue;

    asm volatile("movq %%cr3, %0": "=a"(l_returnValue));

    return l_returnValue;
}

static inline void writeCr3(std::uint64_t p_value) {
    asm volatile("movq %0, %%cr3" :: "a"(p_value));
}

static inline std::uint8_t inb(std::uint16_t p_port) {
    std::uint8_t l_returnValue;

    asm volatile("inb %1, %0" : "=a"(l_returnValue) : "Nd"(p_port));

    return l_returnValue;
}

static inline std::uint16_t inw(std::uint16_t p_port) {
    std::uint16_t l_returnValue;

    asm volatile("inw %1, %0" : "=a"(l_returnValue) : "Nd"(p_port));

    return l_returnValue;
}

static inline std::uint32_t inl(std::uint16_t p_port) {
    std::uint32_t l_returnValue;

    asm volatile("inl %1, %0" : "=a"(l_returnValue) : "Nd"(p_port));

    return l_returnValue;
}

static inline void iowait(void) {
    outb(0x80, 0x00);
}

static inline void lidt(void *p_base, std::uint16_t p_size) {
    struct {
        std::uint16_t m_size;
        void *m_base;
    } __attribute__((packed)) l_idtr = {p_size, p_base};

    asm("lidt %0" :: "m"(l_idtr));
}

static inline void lgdt(void *p_base, std::uint16_t p_size) {
    struct {
        std::uint16_t m_size;
        void *m_base;
    } __attribute__((packed)) l_gdtr = {p_size, p_base};

    asm("lgdt %0" :: "m"(l_gdtr));
}

static inline void cli(void) {
    asm("cli");
}

static inline void sti(void) {
    asm("sti");
}

static inline void hlt(void) {
    asm("hlt");
}

static inline void ltr(std::uint16_t p_selector) {
    asm("ltr %0" :: "r"(p_selector));
}

static inline std::uint64_t rdmsr(std::uint32_t p_msr) {
    std::uint32_t l_low;
    std::uint32_t l_high;

    asm volatile("rdmsr" : "=a"(l_low), "=d"(l_high) : "c"(p_msr));

    return ((std::uint64_t)l_high << 32UL) | l_low;
}

static inline void wrmsr(std::uint32_t p_msr, std::uint64_t p_value) {
    std::uint32_t l_low = p_value;
    std::uint32_t l_high = p_value >> 32;

    asm volatile("wrmsr" :: "a"(l_low), "d"(l_high), "c"(p_msr));
}

static inline void cpuid(
    std::uint32_t p_code,
    std::uint32_t *p_eax,
    std::uint32_t *p_edx
) {
    asm volatile(
        "cpuid" : "=a"(*p_eax), "=d"(*p_edx) : "a"(p_code) : "ecx", "ebx"
    );
}
}
}

#endif
