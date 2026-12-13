#ifndef INCLUDE_KERNEL_H
#define INCLUDE_KERNEL_H
// ========================================

// Utilities

int sum_of_three(int v, int v1, int v2);
int mult_of_three(int v, int v1, int v2);
int div_of_three(int v, int v1, int v2);

// Main

int __attribute__((cdecl)) main();

// ========================================
#endif // KERNEL_H