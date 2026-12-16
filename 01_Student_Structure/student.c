#include <stdio.h>
#include <stdlib.h>

struct Student
{
    char Name[50];
    char Reg_no[20];
    float marks[3];
    float average_marks;
};

void read(struct Student *s, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of Student %d\n", i + 1);

        printf("Enter Name: ");
        scanf(" %49[^\n]", s[i].Name);

        printf("Enter Register Number: ");
        scanf(" %19s", s[i].Reg_no);

        printf("Enter marks in 3 tests: ");
        for (j = 0; j < 3; j++)
            scanf("%f", &s[i].marks[j]);

        s[i].average_marks = 0;
    }
}

void calculate(struct Student *s, int n)
{
    int i;
    float a, b, c;

    for (i = 0; i < n; i++)
    {
        a = s[i].marks[0];
        b = s[i].marks[1];
        c = s[i].marks[2];

        if (a <= b && a <= c)
            s[i].average_marks = (b + c) / 2;
        else if (b <= a && b <= c)
            s[i].average_marks = (a + c) / 2;
        else
            s[i].average_marks = (a + b) / 2;
    }

    printf("\nAverage of best two tests calculated successfully!\n");
}

void display(struct Student *s, int n, int average_done)
{
    int i;

    printf("\nStudent Information\n");

    for (i = 0; i < n; i++)
    {
        printf("\nName: %s", s[i].Name);
        printf("\nRegister Number: %s", s[i].Reg_no);
        printf("\nMarks: %.2f %.2f %.2f",
               s[i].marks[0], s[i].marks[1], s[i].marks[2]);

        if (average_done)
            printf("\nAverage Marks: %.2f\n", s[i].average_marks);
        else
            printf("\nAverage Marks: Not calculated yet\n");
    }
}

int main(void)
{
    struct Student *s;
    int n, choice;
    int data_read = 0, average_done = 0;

    printf("Enter number of students: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid number of students!\n");
        return 1;
    }

    s = malloc(n * sizeof(struct Student));

    if (s == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    do
    {
        printf("\n----- STUDENT MENU -----");
        printf("\n1. Read Student Information");
        printf("\n2. Display Student Information");
        printf("\n3. Calculate Average of Best Two Tests");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                read(s, n);
                data_read = 1;
                average_done = 0;
                break;

            case 2:
                if (data_read)
                    display(s, n, average_done);
                else
                    printf("\nPlease read student information first.\n");
                break;

            case 3:
                if (data_read)
                {
                    calculate(s, n);
                    average_done = 1;
                }
                else
                    printf("\nPlease read student information first.\n");
                break;

            case 4:
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 4);

    free(s);
    return 0;
}
