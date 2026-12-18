#include <iostream>
#include "Version.h"

int main()
{
    std::cout << "EnvironmentTest OK\n";
    std::cout << "Project version: " << ENVIRONMENTTEST_VERSION << '\n';
#ifdef ENABLE_VERBOSE
    std::cout << "[verbose] C++ standard (__cplusplus): " << __cplusplus << '\n';
    std::cout << "[verbose] Pointer size: " << sizeof(void*) * 8 << " bit\n";
#if defined(_MSC_VER)
    std::cout << "[verbose] Compiler: MSVC " << _MSC_VER << '\n';
#elif defined(__clang__)
    std::cout << "[verbose] Compiler: Clang " << __clang_major__ << '.' << __clang_minor__ << '\n';
#elif defined(__GNUC__)
    std::cout << "[verbose] Compiler: GCC " << __GNUC__ << '.' << __GNUC_MINOR__ << '\n';
#else
    std::cout << "[verbose] Compiler: unknown\n";
#endif
#endif
    return 0;
}
