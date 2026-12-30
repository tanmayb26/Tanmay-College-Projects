
#include <stdio.h>
#include <string.h>

int main()
{
char names[10][50] = {
        "Tanmay", "Atharva", "Viraj", "Sarthak", "Mahesh",
        "Sanket", "Dhiraj", "Ramesh", "Naman", "Aayush"
};

    char searchName[50];
    int n = 10;
    int found = 0;

    printf("STUDENT NAME SEARCH\n");
    printf("-------------------\n");

    printf("Enter Student Name: ");
    scanf("%49s", searchName);

    // Linear Search
    for(int i = 0; i < n; i++)
    {
        if(strcmp(names[i], searchName) == 0)  //comparison between given name and same name
        {
            printf("\nStudent Found!\n");
            printf("Student Name: %s\n", names[i]);
            printf("Array Position: %d\n", i);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nStudent Record Not Found!\n");
    }

    return 0;
}
