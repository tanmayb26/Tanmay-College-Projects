
#include <stdio.h>
#include <math.h>

int main()
{
    int bookIDs[] = {
        100, 110, 120, 130, 140,
        150, 160, 170, 180, 190,
        200, 210, 220, 230, 240
    };

    int n = 15;
    int searchID;

    int step = sqrt(n);
    int prev = 0;
    int found = 0;

    printf("LIBRARY BOOK SEARCH\n");
    printf("-------------------\n");

    printf("Enter Book ID: ");
    scanf("%d", &searchID);

    // Jump Search
    int current = step;

    while(prev < n &&
          bookIDs[(current < n ? current : n) - 1] < searchID) 
    {
        prev = current;
        current += step;

        if(prev >= n)
            break;
    }

    // Linear Search inside identified block
    for(int i = prev; i < n && i < current; i++)
    {
        if(bookIDs[i] == searchID)
        {
            printf("\nBook Found!\n");
            printf("Book ID: %d\n", bookIDs[i]);
            printf("Position: %d\n", i);
            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nBook Not Found!\n");
    }

    return 0;
}
