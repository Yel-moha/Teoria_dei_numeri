#include <stdio.h>
#include <string.h>
#include <stdlib.h>

size_t collatz(size_t n, size_t jumps)
{
    if(n == 1)
        return jumps;
    else if(n % 2 == 0)
    {
        jumps++;
        return collatz(n / 2, jumps);
    }
    else
    {
        jumps++;
        return collatz((3 * n) + 1, jumps);
    }
    return jumps;
}

int main(int ac, char **av)
{
    size_t jumps = 0;
    size_t  num;
    if( ac != 2 || av[1][0] == '0')
    {
        printf("Usage: ./Collatz n (n can not be zero)\n");
        return 1;
    }
    num = atoi(av[1]);
    jumps = collatz(num, 0);
    printf("the number of jumps with n = %zu is jumps = %zu\n", num, jumps);
    return 0;
}