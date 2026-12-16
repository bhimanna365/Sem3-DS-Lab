# DSA Practical – Program 1: Student Structure

## 1. Practical Question

**1. Define a structure called Student with the members: Name, Reg_no, marks in 3 tests and average_marks. Develop a menu driven program to perform the following by writing separate function for each operation:**

a) Read information of N students  
b) Display student's information  
c) To calculate the average of best two test marks of each student.

**Note:** Allocate memory dynamically and illustrate the use of pointer to an array of structure.

## 2. Aim

To write a menu-driven C program using an array of structures to read and display N students' details and calculate the average of their best two test marks. The program uses dynamic memory allocation and a pointer to the first structure.

## 3. Program

```c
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
        printf("\\nEnter details of Student %d\\n", i + 1);

        printf("Enter Name: ");
        scanf(" %49[^\\n]", s[i].Name);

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

    printf("\\nAverage of best two tests calculated successfully!\\n");
}

void display(struct Student *s, int n, int average_done)
{
    int i;

    printf("\\nStudent Information\\n");

    for (i = 0; i < n; i++)
    {
        printf("\\nName: %s", s[i].Name);
        printf("\\nRegister Number: %s", s[i].Reg_no);
        printf("\\nMarks: %.2f %.2f %.2f",
               s[i].marks[0], s[i].marks[1], s[i].marks[2]);

        if (average_done)
            printf("\\nAverage Marks: %.2f\\n", s[i].average_marks);
        else
            printf("\\nAverage Marks: Not calculated yet\\n");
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
        printf("Invalid number of students!\\n");
        return 1;
    }

    s = malloc(n * sizeof(struct Student));

    if (s == NULL)
    {
        printf("Memory allocation failed!\\n");
        return 1;
    }

    do
    {
        printf("\\n----- STUDENT MENU -----");
        printf("\\n1. Read Student Information");
        printf("\\n2. Display Student Information");
        printf("\\n3. Calculate Average of Best Two Tests");
        printf("\\n4. Exit");
        printf("\\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\\nInvalid input!\\n");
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
                    printf("\\nPlease read student information first.\\n");
                break;

            case 3:
                if (data_read)
                {
                    calculate(s, n);
                    average_done = 1;
                }
                else
                    printf("\\nPlease read student information first.\\n");
                break;

            case 4:
                printf("\\nExiting Program...\\n");
                break;

            default:
                printf("\\nInvalid Choice!\\n");
        }

    } while (choice != 4);

    free(s);
    return 0;
}
```

## 4. Sample Input and Output

```text
Enter number of students: 2

----- STUDENT MENU -----
1. Read Student Information
2. Display Student Information
3. Calculate Average of Best Two Tests
4. Exit
Enter your choice: 1

Enter details of Student 1
Enter Name: Rahul
Enter Register Number: 101
Enter marks in 3 tests: 80 70 90

Enter details of Student 2
Enter Name: Kiran
Enter Register Number: 102
Enter marks in 3 tests: 60 75 85

----- STUDENT MENU -----
1. Read Student Information
2. Display Student Information
3. Calculate Average of Best Two Tests
4. Exit
Enter your choice: 3

Average of best two tests calculated successfully!

----- STUDENT MENU -----
1. Read Student Information
2. Display Student Information
3. Calculate Average of Best Two Tests
4. Exit
Enter your choice: 2

Student Information

Name: Rahul
Register Number: 101
Marks: 80.00 70.00 90.00
Average Marks: 85.00

Name: Kiran
Register Number: 102
Marks: 60.00 75.00 85.00
Average Marks: 80.00

----- STUDENT MENU -----
1. Read Student Information
2. Display Student Information
3. Calculate Average of Best Two Tests
4. Exit
Enter your choice: 4

Exiting Program...
```

## 5. Program Explanation

The program stores each student's name, register number, three test marks, and average in a structure called `Student`. It allocates memory for N students while the program is running. A menu lets the user read details, calculate the average of the best two marks, display the details, or exit.

## 6. Header Files

| Header file | Purpose |
|---|---|
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` for dynamic memory allocation and `free()` to release memory. |

## 7. Variables Explanation

| Variable | Data type | Purpose |
|---|---|---|
| `Name` | `char[50]` | Stores the student's name, including spaces. |
| `Reg_no` | `char[20]` | Stores the register number as text. |
| `marks[3]` | `float[3]` | Stores marks for the three tests. |
| `average_marks` | `float` | Stores the average of the best two test marks. |
| `s` | `struct Student *` | Points to the first element of the dynamically allocated student array. |
| `n` | `int` | Stores the number of students. |
| `choice` | `int` | Stores the menu option selected by the user. |
| `i` | `int` | Loops through the students. |
| `j` | `int` | Loops through the three test marks. |
| `a`, `b`, `c` | `float` | Temporarily hold the three marks during calculation. |
| `data_read` | `int` | Indicates whether student information has been entered. |
| `average_done` | `int` | Indicates whether the averages have been calculated. |

## 8. Logic Explanation

### Step 1: Define the structure

```c
struct Student
{
    char Name[50];
    char Reg_no[20];
    float marks[3];
    float average_marks;
};
```

A structure groups related information under one name. Here, one `Student` record contains the name, register number, three marks, and average.

### Step 2: Declare a structure pointer

```c
struct Student *s;
```

`s` is a pointer to a `Student`. It will point to the first element of the dynamically allocated array of student structures.

### Step 3: Read the number of students and allocate memory

```c
scanf("%d", &n);
s = malloc(n * sizeof(struct Student));
```

If `n` is 2, memory is allocated for two complete `Student` records. `sizeof(struct Student)` gives the memory size of one student record. `malloc()` reserves the required memory and returns its address.

```c
if (s == NULL)
```

Checks whether memory allocation failed. If it failed, the program stops safely.

### Step 4: Read student information

```c
void read(struct Student *s, int n)
```

This function receives the pointer and number of students.

```c
for (i = 0; i < n; i++)
```

Repeats the input process for every student.

```c
scanf(" %49[^\n]", s[i].Name);
```

Reads the student's name, including spaces. The leading space skips leftover whitespace, and the width limit protects the character array.

```c
scanf(" %19s", s[i].Reg_no);
```

Reads the register number.

```c
for (j = 0; j < 3; j++)
    scanf("%f", &s[i].marks[j]);
```

Reads the three test marks one by one.

### Step 5: Calculate the average of the best two marks

The function copies the three marks into `a`, `b`, and `c`.

```c
a = s[i].marks[0];
b = s[i].marks[1];
c = s[i].marks[2];
```

The program finds the smallest mark and excludes it. The remaining two marks are the best two marks.

| Condition | Calculation |
|---|---|
| `a` is smallest | `(b + c) / 2` |
| `b` is smallest | `(a + c) / 2` |
| `c` is smallest | `(a + b) / 2` |

For example, if marks are 80, 70, and 90, the smallest mark is 70.

Average of best two = `(80 + 90) / 2 = 85`.

The result is stored in `average_marks`.

### Step 6: Display student information

The `display()` function uses a loop to visit every student and print the name, register number, and three marks. It prints the average only if the calculation has been completed. Otherwise, it displays `Not calculated yet`.

### Step 7: Menu-driven operation

The `do-while` loop repeatedly displays the menu. The `switch` statement calls the required function based on the user's choice.

| Choice | Function / action |
|---|---|
| 1 | Calls `read()` |
| 2 | Calls `display()` |
| 3 | Calls `calculate()` |
| 4 | Exits the loop |

The `data_read` flag prevents displaying or calculating before student details have been entered. If the user enters the details again, `average_done` is reset because the old averages are no longer valid.

### Step 8: Release allocated memory

```c
free(s);
```

Releases the memory reserved by `malloc()`. This prevents the program from leaving dynamically allocated memory unused after it exits.

### How the pointer accesses the array

```text
s
|
v
+-------------------+
| Student 0         |
| Name, Reg_no      |
| marks[3], average |
+-------------------+
| Student 1         |
| Name, Reg_no      |
| marks[3], average |
+-------------------+
| ...               |
+-------------------+
```

`s[i]` accesses the i-th student. `s[i].marks[j]` accesses the j-th test mark of that student.

## 9. Algorithm

1. Start.
2. Define the structure `Student` with name, register number, three test marks, and average marks.
3. Read the number of students `n`.
4. Check that `n` is positive.
5. Allocate memory dynamically for `n` student structures using `malloc()`.
6. Display the menu.
7. Read the user's choice.
8. If the choice is 1:
   - Call `read()`.
   - Read the name, register number, and three test marks of every student.
   - Mark that student information has been entered.
9. If the choice is 2:
   - If information has been entered, call `display()`.
   - Otherwise, display a message asking the user to enter student information first.
10. If the choice is 3:
    - If information has been entered, find the smallest of the three marks for every student.
    - Calculate the average of the other two marks.
    - Store the result in `average_marks`.
    - Otherwise, ask the user to enter student information first.
11. If the choice is 4, exit the menu.
12. For any other choice, display an invalid-choice message.
13. Repeat the menu until the user selects 4.
14. Release allocated memory using `free()`.
15. Stop.

## 10. Dry Run

Consider one student:

| Detail | Value |
|---|---|
| Name | Rahul |
| Register number | 101 |
| Test 1 | 80 |
| Test 2 | 70 |
| Test 3 | 90 |

The marks are copied into temporary variables:

| Variable | Value |
|---|---:|
| `a` | 80 |
| `b` | 70 |
| `c` | 90 |

Check the conditions:

| Condition | Result |
|---|---|
| `a <= b && a <= c` | False |
| `b <= a && b <= c` | True |

Therefore, the second condition executes:

```c
average_marks = (a + c) / 2;
```

Calculation:

```text
average_marks = (80 + 90) / 2
              = 170 / 2
              = 85
```

Final record:

| Name | Register No. | Test 1 | Test 2 | Test 3 | Average |
|---|---|---:|---:|---:|---:|
| Rahul | 101 | 80 | 70 | 90 | 85 |

## 11. Important DSA Concepts

### 1. Structure
A user-defined data type that groups different variables under one name.

### 2. Array of Structures
Stores multiple structure records of the same type. Here, each element represents one student.

### 3. Pointer to Structure
A pointer stores the address of a structure. `struct Student *s` points to the first student in the allocated array.

### 4. Dynamic Memory Allocation
Memory is reserved while the program is running. `malloc()` allocates memory and `free()` releases it.

### 5. Functions
Separate functions perform separate tasks:
- `read()` accepts information.
- `calculate()` calculates averages.
- `display()` prints information.

### 6. Menu-driven Programming
A menu allows the user to select an operation. `do-while` repeats the menu and `switch` selects the operation.

## 12. Time and Space Complexity

Let `N` be the number of students.

| Operation | Best case | Average case | Worst case |
|---|---|---|---|
| Read | O(N) | O(N) | O(N) |
| Display | O(N) | O(N) | O(N) |
| Calculate average | O(N) | O(N) | O(N) |

Each operation visits every student exactly once. The calculation checks only three marks per student, so its work per student is constant.

**Overall time for one complete pass of each operation:** O(N).

**Space complexity:** O(N), because memory is allocated for N student structures.

**Auxiliary space:** O(1), because the functions use only a fixed number of extra variables.

## 13. Compilation and Execution

Save the source file as `student.c`.

**Compile:**

```bash
gcc student.c -o student
```

**Run on Linux/macOS:**

```bash
./student
```

**Run on Windows:**

```bash
student.exe
```

## 14. Important Viva Questions

**Q1. What is a structure in C?**  
A: A structure is a user-defined data type that groups different types of variables under one name.

**Q2. Why is `malloc()` used in this program?**  
A: It dynamically allocates memory for N student structures during program execution.

**Q3. How does the program calculate the average of the best two test marks?**  
A: It finds the smallest of the three marks, excludes it, and calculates the average of the remaining two.

**Q4. What is the purpose of `free(s)`?**  
A: It releases the dynamically allocated memory after its use.

**Q5. What is the time complexity of calculating the averages for N students?**  
A: O(N), because the program processes every student once and checks three marks per student.

## 15. Important Exam Points

| Topic | Important statement / point |
|---|---|
| Structure | `struct Student` |
| Structure pointer | `struct Student *s;` |
| Dynamic allocation | `s = malloc(n * sizeof(struct Student));` |
| Memory check | `if (s == NULL)` |
| Access student | `s[i]` |
| Access test mark | `s[i].marks[j]` |
| Read function | `read(s, n)` |
| Calculation function | `calculate(s, n)` |
| Display function | `display(s, n, average_done)` |
| Best-two logic | Exclude the smallest mark and average the other two |
| Release memory | `free(s);` |
| Complexity | O(N) per operation |

**Remember these five key points for the practical exam:**

1. Define the `Student` structure.
2. Declare a structure pointer and allocate memory using `malloc()`.
3. Use separate functions for reading, calculating, and displaying.
4. Find the smallest mark to calculate the average of the best two.
5. Release allocated memory using `free()`.
