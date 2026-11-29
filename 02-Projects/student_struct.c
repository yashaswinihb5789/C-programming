
#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int age;
    float percentage;
};

int main()
{
    struct Student s[100];
    int count = 0;
    int choice, found;
    char searchName[50];

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                if(count >= 100)
                {
                    printf("Student limit reached!\n");
                    break;
                }

                printf("\nEnter student name: ");
                scanf(" %49[^\n]", s[count].name);

                printf("Enter age: ");
                scanf("%d", &s[count].age);

                printf("Enter percentage: ");
                scanf("%f", &s[count].percentage);

                count++;
                printf("\nStudent added successfully!\n");
                break;

            case 2:
                if(count == 0)
                {
                    printf("\nNo student records found!\n");
                }

                for(int i = 0; i < count; i++)
                {
                    printf("\nStudent %d\n", i + 1);
                    printf("Name: %s\n", s[i].name);
                    printf("Age: %d\n", s[i].age);
                    printf("Percentage: %.2f%%\n", s[i].percentage);
                }
                break;

            case 3:
                printf("\nEnter name to search: ");
                scanf(" %49[^\n]", searchName);

                found = 0;

                for(int i = 0; i < count; i++)
                {
                    if(strcmp(s[i].name, searchName) == 0)
                    {
                        printf("\nStudent found!\n");
                        printf("Name: %s\n", s[i].name);
                        printf("Age: %d\n", s[i].age);
                        printf("Percentage: %.2f%%\n", s[i].percentage);
                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("\nStudent not found!\n");

                break;

            case 4:
                printf("\nEnter name to update: ");
                scanf(" %49[^\n]", searchName);

                found = 0;

                for(int i = 0; i < count; i++)
                {
                    if(strcmp(s[i].name, searchName) == 0)
                    {
                        printf("Enter new age: ");
                        scanf("%d", &s[i].age);

                        printf("Enter new percentage: ");
                        scanf("%f", &s[i].percentage);

                        printf("\nStudent updated successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("\nStudent not found!\n");

                break;

            case 5:
                printf("\nEnter name to delete: ");
                scanf(" %49[^\n]", searchName);

                found = 0;

                for(int i = 0; i < count; i++)
                {
                    if(strcmp(s[i].name, searchName) == 0)
                    {
                        for(int j = i; j < count - 1; j++)
                        {
                            s[j] = s[j + 1];
                        }

                        count--;
                        found = 1;
                        printf("\nStudent deleted successfully!\n");
                        break;
                    }
                }

                if(found == 0)
                    printf("\nStudent not found!\n");

                break;

            case 6:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 6);

    return 0;
}
