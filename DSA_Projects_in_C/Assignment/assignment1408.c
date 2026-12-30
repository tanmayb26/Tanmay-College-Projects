
#include <stdio.h>
#include <time.h>

#define MAX 100000
#define REPEAT 1000

// Linear Search
int linearSearch(int arr[], int n, int key)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(arr[i] == key)
            return i;
    }

    return -1;
}

// Binary Search
int binarySearch(int arr[], int n, int key)
{
    int low = 0, high = n - 1, mid;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(arr[mid] == key)
            return mid;

        else if(arr[mid] < key)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}

int main()
{
    int arr[MAX];
    int sizes[] = {1000, 10000, 100000};
    int i, j, n, key;

    clock_t start, end;
    double linearTime, binaryTime;

    volatile int result;

    // Create sorted array
    for(i = 0; i < MAX; i++)
    {
        arr[i] = i + 1;
    }

    printf("SEARCHING TIME COMPARISON\n");
    printf("------------------------\n");

    for(i = 0; i < 3; i++)
    {
        n = sizes[i];
        key = n;

        // Linear Search Time
        start = clock();

        for(j = 0; j < REPEAT; j++)
        {
            result = linearSearch(arr, n, key);
        }

        end = clock();

        linearTime = (double)(end - start) / CLOCKS_PER_SEC;

        // Binary Search Time
        start = clock();

        for(j = 0; j < REPEAT; j++)
        {
            result = binarySearch(arr, n, key);
        }

        end = clock();

        binaryTime = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nNumber of Elements: %d\n", n);

        printf("Linear Search Time: %f seconds\n",
               linearTime);

        printf("Binary Search Time: %f seconds\n",
               binaryTime);
    }

    return 0;
}
