#include <stdio.h>
#include <string.h>

#define SUBJECTS 5

struct Student
{
    char name[50];
    int regno;
    int marks[SUBJECTS];
    int total;
    float average;
};

void getDetails(struct Student *s);
void getMarks(struct Student *s);
int calculateTotal(struct Student s);
float calculateAverage(struct Student s);
int checkPass(struct Student s);
char* calculateGrade(struct Student s);
void displayResult(struct Student s);

int main()
{
    struct Student s;

    getDetails(&s);
    getMarks(&s);

    s.total = calculateTotal(s);
    s.average = calculateAverage(s);

    displayResult(s);

    return 0;
}

void getDetails(struct Student *s)
{
    printf("Enter Student Name: ");
    fgets(s->name, sizeof(s->name), stdin);

    s->name[strcspn(s->name, "\n")] = '\0';

    printf("Enter Register Number: ");
    scanf("%d", &s->regno);
}

void getMarks(struct Student *s)
{
    int i;

    printf("\nEnter Marks for 5 Subjects:\n");

    for(i = 0; i < SUBJECTS; i++)
    {
        do
        {
            printf("Subject %d: ", i + 1);
            scanf("%d", &s->marks[i]);

            if(s->marks[i] < 0 || s->marks[i] > 100)
                printf("Invalid mark! Enter 0 to 100.\n");

        } while(s->marks[i] < 0 || s->marks[i] > 100);
    }
}

int calculateTotal(struct Student s)
{
    int i, total = 0;

    for(i = 0; i < SUBJECTS; i++)
    {
        total += s.marks[i];
    }

    return total;
}

float calculateAverage(struct Student s)
{
    return s.total / (float)SUBJECTS;
}

int checkPass(struct Student s)
{
    int i;

    for(i = 0; i < SUBJECTS; i++)
    {
        if(s.marks[i] < 35)
            return 0;
    }

    return 1;
}

char* calculateGrade(struct Student s)
{
    if(!checkPass(s))
        return "F";

    if(s.average >= 90)
        return "A+";
    else if(s.average >= 80)
        return "A";
    else if(s.average >= 70)
        return "B";
    else if(s.average >= 60)
        return "C";
    else if(s.average >= 50)
        return "D";
    else
        return "E";
}

void displayResult(struct Student s)
{
    int i;

    printf("\n----- STUDENT RESULT -----\n");

    printf("Name: %s\n", s.name);
    printf("Register Number: %d\n", s.regno);

    for(i = 0; i < SUBJECTS; i++)
    {
        printf("Subject %d Marks: %d\n",
               i + 1, s.marks[i]);
    }

    printf("Total Marks: %d / 500\n", s.total);
    printf("Average: %.2f\n", s.average);

    if(checkPass(s))
        printf("Result: PASS\n");
    else
        printf("Result: FAIL\n");

    printf("Grade: %s\n", calculateGrade(s));
}
