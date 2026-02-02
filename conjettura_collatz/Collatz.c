#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void print_binary(size_t n)
{
    if(n > 1)
        print_binary(n / 2);
    printf("%zu", n % 2);
}

int count_bits(size_t n)
{
    int bits = 0;
    if (n == 0)
        return 1;
    while (n > 0)
    {
        bits++;
        n >>= 1;
    }
    return bits;
}

void print_binary_right_aligned(size_t n, int width)
{
    int bits = count_bits(n);
    for (int i = 0; i < width - bits; i++)
        printf(" ");
    print_binary(n);
}

size_t even_count = 0;
size_t odd_count = 0;

size_t collatz(size_t n, size_t jumps)
{
    if(n == 1)
    {
        printf("%15zu | %-40s | ", n, "[FINE]");
        print_binary_right_aligned(n, 35);
        printf("\n");
        return jumps;
    }
    else if(n % 2 == 0)
    {
        size_t next = n / 2;
        char buffer[50];
        sprintf(buffer, "[PARI] %zu / 2 = %zu", n, next);
        printf("%15zu | %-40s | ", n, buffer);
        print_binary_right_aligned(n, 35);
        printf("\n");
        even_count++;
        jumps++;
        return collatz(next, jumps);
    }
    else
    {
        size_t next = (3 * n) + 1;
        char buffer[50];
        sprintf(buffer, "[DISPARI] 3 * %zu + 1 = %zu", n, next);
        printf("%15zu | %-40s | ", n, buffer);
        print_binary_right_aligned(n, 35);
        printf("\n");
        odd_count++;
        jumps++;
        return collatz(next, jumps);
    }
    return jumps;
}

int main(int ac, char **av)
{
    size_t jumps = 0;
    size_t  num;
    if( ac != 2 || av[1][0] == '0')
    {
        printf("Usage: ./collatz n (n can not be zero)\n");
        return 1;
    }
    num = atoi(av[1]);
    jumps = collatz(num, 0);
    printf("the number of jumps with n = %zu is jumps = %zu\n", num, jumps);
    
    size_t total_ops = even_count + odd_count;
    printf("\n=== STATISTICHE ===\n");
    printf("Operazioni PARI (/ 2):     %zu (%.2f%%)\n", even_count, (even_count * 100.0) / total_ops);
    printf("Operazioni DISPARI (* 3 + 1): %zu (%.2f%%)\n", odd_count, (odd_count * 100.0) / total_ops);
    printf("Totale operazioni:         %zu\n", total_ops);
    
    return 0;
}