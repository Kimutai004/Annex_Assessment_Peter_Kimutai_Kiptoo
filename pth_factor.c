#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare(const void *a, const void *b) {
    long val_a = *(long *)a;
    long val_b = *(long *)b;
    if (val_a < val_b) return -1;
    if (val_a > val_b) return 1;
    return 0;
}

long pthFactor(long n, long p) {
    // Find all factors of n efficiently
    long *factors = (long *)malloc(sizeof(long) * 100000);
    if (factors == NULL) {
        return 0;
    }
    
    int count = 0;
    
    // Iterate only up to sqrt(n) to find factors
    for (long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            factors[count++] = i;
            
            // Add the complementary factor if it's different
            if (i != n / i) {
                factors[count++] = n / i;
            }
        }
    }
    
    // Check if p is valid
    if (p > count) {
        free(factors);
        return 0;
    }
    
    // Sort factors in ascending order
    qsort(factors, count, sizeof(long), compare);
    
    // Return the p-th factor (1-based indexing)
    long result = factors[p - 1];
    free(factors);
    
    return result;
}

// Test function
int main() {
    // Test case 1: n = 10, p = 3
    // Factors: 1, 2, 5, 10
    // Expected: 5
    printf("Test 1: n=10, p=3\n");
    printf("Result: %ld\n", pthFactor(10, 3));
    printf("Expected: 5\n\n");
    
    // Test case 2: n = 12, p = 4
    // Factors: 1, 2, 3, 4, 6, 12
    // Expected: 4
    printf("Test 2: n=12, p=4\n");
    printf("Result: %ld\n", pthFactor(12, 4));
    printf("Expected: 4\n\n");
    
    // Test case 3: n = 7, p = 2
    // Factors: 1, 7
    // Expected: 7
    printf("Test 3: n=7, p=2\n");
    printf("Result: %ld\n", pthFactor(7, 2));
    printf("Expected: 7\n\n");
    
    // Test case 4: n = 100, p = 10
    // Factors: 1, 2, 4, 5, 10, 20, 25, 50, 100
    // Expected: 0 (only 9 factors, p > count)
    printf("Test 4: n=100, p=10\n");
    printf("Result: %ld\n", pthFactor(100, 10));
    printf("Expected: 0\n\n");
    
    // Test case 5: Large number
    printf("Test 5: n=1000000000000, p=1\n");
    printf("Result: %ld\n", pthFactor(1000000000000L, 1));
    printf("Expected: 1\n\n");
    
    return 0;
}
