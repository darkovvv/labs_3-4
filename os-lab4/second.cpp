#include "contract.h"
#include <math.h>

float cos_derivative(float a, float dx) {
    double x = a;
    return (cos(x + dx) - cos(x - dx)) / (2.0 * dx);
}

void quickSort(int *a, ptrdiff_t left, ptrdiff_t right) {
    while (left < right) {
        int pivot = a[left + (right - left) / 2];
        ptrdiff_t i = left, j = right;
        while (i <= j) {
            while (a[i] < pivot) i++;
            while (a[j] > pivot) j--;
            if (i <= j) {
                int temp = a[i];
                a[i++] = a[j];
                a[j--] = temp;
            }
        }
        if (j - left < right - i) {
            quickSort(a, left, j);
            left = i;
        } else {
            quickSort(a, i, right);
            right = j;
        }
    }
}

int *sort(int *array, size_t n) {
    if (n > 1) quickSort(array, 0, n - 1);
    return array;
}
