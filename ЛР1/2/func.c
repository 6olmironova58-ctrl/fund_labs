#include "func.h"
#include <math.h>

long primeNumber(long x) {
    int f = 1;
    if ((x % 2 == 0) && (x != 2))
        f = 0;
    for (long i = 3; i * i <= x; i += 2) {
        if (x % i == 0)
            f = 0;
    }
    return f;
}

long findPrime(long n) {
    if (n == 1)
        return 2;
    
    // int size = 100;
    // long* PN = (long*)malloc(size * sizeof(long));
    // if (PN == NULL)
    //     return -1;
    // 

    long count = 1;
    long option = 1;
    while (count < n) {
        option += 2;
        if (primeNumber(option)) {
            // PN[count - 1] = option
            // if count == size
            //      realoc(PN)
            count++;
        }
    }
    return option;
}