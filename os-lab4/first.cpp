#include "contract.h"
#include <math.h>

float cos_derivative(float a, float dx) {
    double x = a;
    return (cos(x + dx) - cos(x)) / dx;
}

int *sort(int *array, size_t n) {
    while (n > 1) {
        bool changed = false;
        for (size_t i = 1; i < n; i++) {
            if (array[i-1] > array[i]) {
                int temp = array[i-1];
                array[i-1] = array[i];
                array[i] = temp;
                changed = true;
            }
        }
        if (!changed) break;
        n--;
    }
    return array;
}
