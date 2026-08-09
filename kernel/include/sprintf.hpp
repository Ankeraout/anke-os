#ifndef __INCLUDE_SPRINTF_HPP__
#define __INCLUDE_SPRINTF_HPP__

#include <cstdarg>
#include <cstddef>

namespace std {
int sprintf(char *p_buffer, const char *p_format, ...);
int vsprintf(char *p_buffer, const char *p_format, std::va_list p_args);
int snprintf(char *p_buffer, std::size_t p_size, const char *p_format, ...);
int vsnprintf(
    char *p_buffer,
    std::size_t p_size,
    const char *p_format,
    std::va_list p_args
);
}

#endif
