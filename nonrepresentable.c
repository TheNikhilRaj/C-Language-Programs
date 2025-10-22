#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int findSmallest(int arr[], int n) {
    if (n <= 0) {
        return 1; // 1 is the smallest positive integer.
    }

    // 1. Calculate the total sum of the array values.
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // 2. Initialize a boolean array (DP table) to track possible subset sums.
    // dp[i] will be true if a subset sum of 'i' is possible.
    // The size is sum + 1 to account for sums from 0 up to 'sum'.
    bool* dp = (bool*)calloc(sum + 1, sizeof(bool));
    if (dp == NULL) {
        // Handle memory allocation failure
        fprintf(stderr, "Memory allocation failed\n");
        return -1; // Indicate an error
    }

    // Sum 0 is always possible (empty subset).
    dp[0] = true;

    // 3. Dynamic Programming to fill the DP table.
    // For each element in the array, update all possible sums.
    for (int i = 0; i < n; i++) {
        // Iterate backward from 'sum - arr[i]' down to 0.
        // This ensures that 'arr[i]' is used at most once for each sum.
        for (int j = sum - arr[i]; j >= 0; j--) {
            // If sum 'j' is possible, then 'j + arr[i]' is also possible.
            if (dp[j]) {
                dp[j + arr[i]] = true;
            }
        }
    }

    // 4. Find the minimum value 'i' for which dp[i] is false.
    int result = sum + 1; // Default if all sums are possible
    for (int i = 1; i <= sum; i++) { // Start from 1 (smallest *positive* integer)
        if (dp[i] == false) {
            result = i;
            break;
        }
    }

    // Free the dynamically allocated memory.
    free(dp);

    // 5. Return the result.
    return result;
}

int main() {
    int arr[] = {1, 10, 3, 11, 6, 15};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("%d\n", findSmallest(arr, n)); // Output: 2
    
    return 0;
}
