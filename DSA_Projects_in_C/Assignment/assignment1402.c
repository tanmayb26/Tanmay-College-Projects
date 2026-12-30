
#include <stdio.h>

int main()
{
    int productIDs[] = {101, 105, 110, 115, 120,
                        125, 130, 135, 140, 145};

    int n = 10;
    int searchID;

    int low = 0;
    int high = n - 1;
    int mid;
    int found = 0;

    printf("PRODUCT ID SEARCH\n");
    printf("-----------------\n");

    printf("Enter Product ID: ");
    scanf("%d", &searchID);

    // Binary Search
    while(low <= high)
    {
        mid = (low + high) / 2;

        if(productIDs[mid] == searchID)
        {
            printf("\nProduct Found!\n");
            printf("Product ID: %d\n", productIDs[mid]);
            printf("Position: %d\n", mid);
            found = 1;
            break;
        }
        else if(productIDs[mid] < searchID)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    if(found == 0)
    {
        printf("\nProduct Not Found!\n");
    }

    return 0;
}
