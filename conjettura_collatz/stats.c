#include <stdio.h>
#include <stdlib.h>

size_t even_count = 0;
size_t odd_count = 0;

void collatz_stats(size_t n)
{
    while(n != 1)
    {
        if(n % 2 == 0)
        {
            even_count++;
            n = n / 2;
        }
        else
        {
            odd_count++;
            n = (3 * n) + 1;
        }
    }
}

int main(int ac, char **av)
{
    size_t start = 1;
    size_t end = 1000;
    
    if(ac >= 2)
        end = atoi(av[1]);
    if(ac >= 3)
        start = atoi(av[2]);
    
    for(size_t i = start; i <= end; i++)
    {
        collatz_stats(i);
    }
    
    size_t total = even_count + odd_count;
    printf("Test da %zu a %zu:\n", start, end);
    printf("Operazioni PARI (/ 2):        %zu (%.2f%%)\n", even_count, (even_count * 100.0) / total);
    printf("Operazioni DISPARI (* 3 + 1): %zu (%.2f%%)\n", odd_count, (odd_count * 100.0) / total);
    printf("Totale operazioni:            %zu\n\n", total);
    
    return 0;
}
