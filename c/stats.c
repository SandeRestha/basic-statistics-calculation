#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sort an array using a simple bubble sort
void sort_array(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to calculate the mean
double calculate_mean(const int* arr, int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

// Function to calculate the median
double calculate_median(int* arr, int size) {
    // A local copy is made to sort so we don't modify the original array
    int* sorted_arr = (int*)malloc(size * sizeof(int));
    if (sorted_arr == NULL) {
        return 0.0; // Error handling
    }
    memcpy(sorted_arr, arr, size * sizeof(int));
    sort_array(sorted_arr, size);

    double median;
    if (size % 2 == 1) {
        // Odd number of elements
        median = (double)sorted_arr[size / 2];
    } else {
        // Even number of elements
        int mid1 = sorted_arr[size / 2 - 1];
        int mid2 = sorted_arr[size / 2];
        median = (double)(mid1 + mid2) / 2.0;
    }
    
    free(sorted_arr);
    return median;
}

// Function to calculate the mode(s)
void calculate_mode(const int* arr, int size, int** mode_arr, int* mode_size) {
    // Create a frequency array (assuming integers are in a reasonable range, e.g., 0-100)
    int max_val = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    int* freq = (int*)calloc(max_val + 1, sizeof(int));
    if (freq == NULL) {
        *mode_arr = NULL;
        *mode_size = 0;
        return;
    }

    for (int i = 0; i < size; i++) {
        if (arr[i] >= 0 && arr[i] <= max_val) {
            freq[arr[i]]++;
        }
    }

    int max_freq = 0;
    for (int i = 0; i <= max_val; i++) {
        if (freq[i] > max_freq) {
            max_freq = freq[i];
        }
    }

    // Find how many modes there are
    int count_modes = 0;
    for (int i = 0; i <= max_val; i++) {
        if (freq[i] == max_freq && max_freq > 1) { // A mode must appear more than once
            count_modes++;
        }
    }
    
    // Allocate memory for the modes and store them
    *mode_arr = (int*)malloc(count_modes * sizeof(int));
    if (*mode_arr == NULL) {
        free(freq);
        *mode_size = 0;
        return;
    }
    
    int current_mode_index = 0;
    for (int i = 0; i <= max_val; i++) {
        if (freq[i] == max_freq && max_freq > 1) {
            (*mode_arr)[current_mode_index] = i;
            current_mode_index++;
        }
    }
    *mode_size = count_modes;

    free(freq);
}

int main() {
    // Example data
    int data[] = {1, 2, 3, 4, 4, 5, 5, 5, 6, 6};
    int size = sizeof(data) / sizeof(data[0]);

    int* mode_result = NULL;
    int mode_count = 0;

    double mean = calculate_mean(data, size);
    double median = calculate_median(data, size);
    calculate_mode(data, size, &mode_result, &mode_count);

    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);
    
    printf("Mode(s): ");
    if (mode_count > 0) {
        for (int i = 0; i < mode_count; i++) {
            printf("%d ", mode_result[i]);
        }
    } else {
        printf("None (or all values are unique)");
    }
    printf("\n");

    if (mode_result != NULL) {
        free(mode_result);
    }
    
    return 0;
}