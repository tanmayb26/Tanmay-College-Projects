//Implement Exponential Search for searching customer IDs.

#include <stdio.h>

// Binary Search function
int binarySearch(int arr[], int low, int high, int key)
{
    while(low <= high)
    {
        int mid = low + (high - low) / 2;

        if(arr[mid] == key)
            return mid;

        if(arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// Exponential Search function
int exponentialSearch(int arr[], int n, int key)
{
    if(n <= 0)
        return -1;

    if(arr[0] == key)
        return 0;

    int i = 1;

    // Find the search range
    while(i < n && arr[i] <= key)
    {
        i = i * 2;
    }

    // Apply Binary Search
    int low = i / 2;
    int high = (i < n) ? i : n - 1;

    return binarySearch(arr, low, high, key);
}

int main()
{
    int customerIDs[] = {
        10001, 10005, 10010, 10015, 10020,
        10025, 10030, 10035, 10040, 10045,
        10050, 10055, 10060, 10065, 10070
    };

    int n = 15;
    int searchID;
    int result;

    printf("CUSTOMER ID SEARCH\n");
    printf("------------------\n");

    printf("Enter Customer ID: ");
    scanf("%d", &searchID);

    result = exponentialSearch(customerIDs, n, searchID);

    if(result != -1)
    {
        printf("\nCustomer Found!\n");
        printf("Customer ID: %d\n", customerIDs[result]);
        printf("Position: %d\n", result);
    }
    else
    {
        printf("\nCustomer Not Found!\n");
    }

    return 0;
}
