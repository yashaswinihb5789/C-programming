
#include <stdio.h>
#include <string.h>

int main()
{
    int studentCount, maxMarks;
    int marks[5];
    int total, highest, lowest;
    int classTotal = 0;
    int topperTotal = 0;

    float percentage, classAverage;
    float topperPercentage = -1;

    char name[50], topperName[50], grade;

    printf("Enter number of students: ");
    scanf("%d", &studentCount);

    if(studentCount <= 0)
    {
        printf("Invalid number of students!\n");
        return 1;
    }

    printf("Enter maximum marks per subject: ");
    scanf("%d", &maxMarks);

    if(maxMarks <= 0)
    {
        printf("Invalid maximum marks!\n");
        return 1;
    }

    for(int s = 0; s < studentCount; s++)
    {
        total = 0;

        printf("\n--- STUDENT %d ---\n", s + 1);

        printf("Enter student name: ");
        scanf(" %49[^\n]", name);

        for(int i = 0; i < 5; i++)
        {
            printf("Subject %d: ", i + 1);
            scanf("%d", &marks[i]);

            if(marks[i] < 0 || marks[i] > maxMarks)
            {
                printf("Invalid marks!\n");
                return 1;
            }

            total += marks[i];

            if(i == 0)
            {
                highest = marks[i];
                lowest = marks[i];
            }
            else
            {
                if(marks[i] > highest)
                    highest = marks[i];

                if(marks[i] < lowest)
                    lowest = marks[i];
            }
        }

        percentage = (float)total / (maxMarks * 5) * 100;

        if(percentage >= 90)
            grade = 'A';
        else if(percentage >= 80)
            grade = 'B';
        else if(percentage >= 70)
            grade = 'C';
        else if(percentage >= 60)
            grade = 'D';
        else
            grade = 'F';

        classTotal += total;

        if(percentage > topperPercentage)
        {
            topperPercentage = percentage;
            topperTotal = total;

            for(int i = 0; name[i] != '\0'; i++)
                topperName[i] = name[i];

            topperName[strlen(name)] = '\0';
        }

        printf("\nName: %s\n", name);
        printf("Total: %d / %d\n", total, maxMarks * 5);
        printf("Percentage: %.2f%%\n", percentage);
        printf("Grade: %c\n", grade);
        printf("Highest Marks: %d\n", highest);
        printf("Lowest Marks: %d\n", lowest);

        if(percentage >= 40)
            printf("Result: PASS\n");
        else
            printf("Result: FAIL\n");
    }

    classAverage = (float)classTotal /
                   (studentCount * maxMarks * 5) * 100;

    printf("\n===== CLASS SUMMARY =====\n");
    printf("Number of students: %d\n", studentCount);
    printf("Class Average: %.2f%%\n", classAverage);

    printf("\n===== CLASS TOPPER =====\n");
    printf("Topper: %s\n", topperName);
    printf("Total Marks: %d\n", topperTotal);
    printf("Percentage: %.2f%%\n", topperPercentage);

    return 0;
}
