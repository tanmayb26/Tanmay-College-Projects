// Implement Interpolation Search for searching sorted student marks

#include <stdio.h>

int main()
{
    int marks[] = {
        10, 20, 30, 40, 50,
        60, 70, 80, 90, 100
    };

    int n = 10;
    int searchMarks;

    int low = 0;
    int high = n - 1;
    int pos;
    int found = 0;

    printf("STUDENT MARKS SEARCH\n");
    printf("--------------------\n");

    printf("Enter Student Marks: ");
    scanf("%d", &searchMarks);

    // Interpolation Search
    while(low <= high &&
          searchMarks >= marks[low] &&
          searchMarks <= marks[high])
    {
        if(marks[low] == marks[high])
        {
            if(marks[low] == searchMarks)
            {
                printf("\nMarks Found!\n");
                printf("Marks: %d\n", marks[low]);
                printf("Position: %d\n", low);
                found = 1;
            }
            break;
        }

        pos = low + (int)(
            ((double)(searchMarks - marks[low]) *
            (high - low)) /
            (marks[high] - marks[low])
        );

        if(marks[pos] == searchMarks)
        {
            printf("\nMarks Found!\n");
            printf("Marks: %d\n", marks[pos]);
            printf("Position: %d\n", pos);
            found = 1;
            break;
        }

        if(marks[pos] < searchMarks)
        {
            low = pos + 1;
        }
        else
        {
            high = pos - 1;
        }
    }

    if(found == 0)
    {
        printf("\nMarks Not Found!\n");
    }

    return 0;
}
