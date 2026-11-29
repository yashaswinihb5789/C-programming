
#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "02-Projects/students.txt"

struct Student
{
    int id;
    char name[50];
    int age;
    float percentage;
};

struct Student s[MAX];
int count = 0;
int nextID = 1;

int findStudent(int id)
{
    for(int i = 0; i < count; i++)
    {
        if(s[i].id == id)
            return i;
    }

    return -1;
}

void saveStudents()
{
    FILE *fp = fopen(FILE_NAME, "w");

    if(fp == NULL)
    {
        printf("Error saving records!\n");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        fprintf(fp, "%d|%s|%d|%.2f\n",
                s[i].id, s[i].name,
                s[i].age, s[i].percentage);
    }

    fclose(fp);
}

void loadStudents()
{
    FILE *fp = fopen(FILE_NAME, "r");
    char line[150];

    if(fp == NULL)
        return;

    while(count < MAX && fgets(line, sizeof(line), fp))
    {
        struct Student temp;

        if(sscanf(line, "%d|%49[^|]|%d|%f",
                  &temp.id, temp.name,
                  &temp.age, &temp.percentage) == 4)
        {
            s[count++] = temp;

            if(temp.id >= nextID)
                nextID = temp.id + 1;
        }
    }

    fclose(fp);
}

void addStudent()
{
    if(count >= MAX)
    {
        printf("Student limit reached!\n");
        return;
    }

    struct Student temp;
    temp.id = nextID;

    printf("Enter student name: ");
    scanf(" %49[^\n]", temp.name);

    if(strchr(temp.name, '|') != NULL)
    {
        printf("Invalid name!\n");
        return;
    }

    printf("Enter age: ");

    if(scanf("%d", &temp.age) != 1 ||
       temp.age <= 0 || temp.age > 120)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter percentage: ");

    if(scanf("%f", &temp.percentage) != 1 ||
       temp.percentage < 0 || temp.percentage > 100)
    {
        printf("Invalid percentage!\n");
        return;
    }

    s[count++] = temp;
    nextID++;

    saveStudents();

    printf("\nStudent added successfully!\n");
    printf("Student ID: %d\n", temp.id);
}

void displayStudents()
{
    if(count == 0)
    {
        printf("No student records found!\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    for(int i = 0; i < count; i++)
    {
        printf("\nID: %d\n", s[i].id);
        printf("Name: %s\n", s[i].name);
        printf("Age: %d\n", s[i].age);
        printf("Percentage: %.2f%%\n", s[i].percentage);
    }
}

void searchStudent()
{
    int id;

    printf("Enter student ID: ");

    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int pos = findStudent(id);

    if(pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    printf("\nStudent found!\n");
    printf("ID: %d\n", s[pos].id);
    printf("Name: %s\n", s[pos].name);
    printf("Age: %d\n", s[pos].age);
    printf("Percentage: %.2f%%\n", s[pos].percentage);
}

void updateStudent()
{
    int id;

    printf("Enter ID to update: ");

    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int pos = findStudent(id);

    if(pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    int age;
    float percentage;

    printf("Enter new age: ");

    if(scanf("%d", &age) != 1 ||
       age <= 0 || age > 120)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter new percentage: ");

    if(scanf("%f", &percentage) != 1 ||
       percentage < 0 || percentage > 100)
    {
        printf("Invalid percentage!\n");
        return;
    }

    s[pos].age = age;
    s[pos].percentage = percentage;

    saveStudents();

    printf("Student updated successfully!\n");
}

void deleteStudent()
{
    int id;

    printf("Enter ID to delete: ");

    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int pos = findStudent(id);

    if(pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    for(int i = pos; i < count - 1; i++)
        s[i] = s[i + 1];

    count--;

    saveStudents();

    printf("Student deleted successfully!\n");
}

void sortStudents()
{
    if(count == 0)
    {
        printf("No records to sort!\n");
        return;
    }

    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i - 1; j++)
        {
            if(s[j].percentage < s[j + 1].percentage)
            {
                struct Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("\nStudents sorted from highest to lowest!\n");
    displayStudents();
}

void findTopper()
{
    if(count == 0)
    {
        printf("No records found!\n");
        return;
    }

    int topper = 0;

    for(int i = 1; i < count; i++)
    {
        if(s[i].percentage > s[topper].percentage)
            topper = i;
    }

    printf("\n===== CLASS TOPPER =====\n");
    printf("ID: %d\n", s[topper].id);
    printf("Name: %s\n", s[topper].name);
    printf("Percentage: %.2f%%\n", s[topper].percentage);
}

int main()
{
    int choice;

    loadStudents();

    printf("\nWELCOME TO STUDENT MANAGEMENT SYSTEM!\n");

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM 2.0 =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Sort by Percentage\n");
        printf("7. Find Class Topper\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Restart the program.\n");
            break;
        }

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                sortStudents();
                break;

            case 7:
                findTopper();
                break;

            case 8:
                saveStudents();
                printf("\nTHANK YOU FOR USING THE SYSTEM!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 8);

    return 0;
}
