# Program 11 – Infix to Prefix Conversion and Evaluation

## 1. Practical Question

Develop a menu driven program to convert infix expression to prefix expression using stack and evaluate the prefix expression (Test for nested parenthesized expressions).

**Note:** Define Stack structure and implement the operations. Use different stacks for conversion and evaluation.

## 2. Aim

To convert an infix expression into prefix form using a stack and evaluate a prefix expression using another stack. The program also handles nested parentheses.

## 3. Program

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

/* Stack used for infix-to-prefix conversion */
struct CharStack
{
    char a[MAX];
    int top;
};

/* Separate stack used for prefix evaluation */
struct IntStack
{
    int a[MAX];
    int top;
};

void initChar(struct CharStack *s)
{
    s->top = -1;
}

int emptyChar(struct CharStack *s)
{
    return s->top == -1;
}

void pushChar(struct CharStack *s, char x)
{
    if (s->top < MAX - 1)
        s->a[++s->top] = x;
}

char popChar(struct CharStack *s)
{
    if (emptyChar(s))
        return '\0';
    return s->a[s->top--];
}

char peekChar(struct CharStack *s)
{
    if (emptyChar(s))
        return '\0';
    return s->a[s->top];
}

void initInt(struct IntStack *s)
{
    s->top = -1;
}

int emptyInt(struct IntStack *s)
{
    return s->top == -1;
}

void pushInt(struct IntStack *s, int x)
{
    if (s->top < MAX - 1)
        s->a[++s->top] = x;
}

int popInt(struct IntStack *s)
{
    if (emptyInt(s))
        return 0;
    return s->a[s->top--];
}

int isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '/' || ch == '^';
}

int precedence(char ch)
{
    if (ch == '^')
        return 3;
    if (ch == '*' || ch == '/')
        return 2;
    if (ch == '+' || ch == '-')
        return 1;
    return 0;
}

/* Calculate a non-negative integer power */
int powerInt(int base, int exp)
{
    int result = 1;
    while (exp > 0)
    {
        result = result * base;
        exp--;
    }
    return result;
}

/* Reverse a string */
void reverseString(char str[])
{
    int i, j;
    char temp;

    for (i = 0, j = (int)strlen(str) - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

/* Convert infix expression to prefix expression */
int infixToPrefix(char infix[], char prefix[])
{
    struct CharStack s;
    char rev[MAX], post[MAX];
    int i, k = 0, j = 0;

    strcpy(rev, infix);
    reverseString(rev);

    /* Interchange opening and closing parentheses after reversing */
    for (i = 0; rev[i] != '\0'; i++)
    {
        if (rev[i] == '(')
            rev[i] = ')';
        else if (rev[i] == ')')
            rev[i] = '(';
    }

    initChar(&s);

    for (i = 0; rev[i] != '\0'; i++)
    {
        char ch = rev[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch))
            post[k++] = ch;
        else if (ch == '(')
            pushChar(&s, ch);
        else if (ch == ')')
        {
            while (!emptyChar(&s) && peekChar(&s) != '(')
                post[k++] = popChar(&s);

            if (emptyChar(&s))
                return 0; /* Mismatched parentheses */

            popChar(&s); /* Remove '(' */
        }
        else if (isOperator(ch))
        {
            /* Equal precedence is popped only for '^'.
               This handles associativity after reversing. */
            while (!emptyChar(&s) && isOperator(peekChar(&s)) &&
                   (precedence(peekChar(&s)) > precedence(ch) ||
                   (precedence(peekChar(&s)) == precedence(ch) && ch == '^')))
            {
                post[k++] = popChar(&s);
            }
            pushChar(&s, ch);
        }
        else
            return 0; /* Invalid character */
    }

    while (!emptyChar(&s))
    {
        if (peekChar(&s) == '(')
            return 0;
        post[k++] = popChar(&s);
    }

    post[k] = '\0';
    strcpy(prefix, post);
    reverseString(prefix);
    return 1;
}

/* Evaluate a prefix expression containing single-digit operands */
int evaluatePrefix(char prefix[], int *answer)
{
    struct IntStack s;
    int i, a, b, result;
    int len = (int)strlen(prefix);

    initInt(&s);

    for (i = len - 1; i >= 0; i--)
    {
        char ch = prefix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch))
            pushInt(&s, ch - '0');
        else if (isOperator(ch))
        {
            if (s.top < 1)
                return 0;

            a = popInt(&s);
            b = popInt(&s);

            switch (ch)
            {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0)
                        return 0;
                    result = a / b;
                    break;
                case '^':
                    if (b < 0)
                        return 0;
                    result = powerInt(a, b);
                    break;
                default: return 0;
            }
            pushInt(&s, result);
        }
        else
            return 0;
    }

    if (s.top != 0)
        return 0;

    *answer = popInt(&s);
    return 1;
}

int main()
{
    int choice, answer;
    char infix[MAX], prefix[MAX];

    do
    {
        printf("\n1. Convert Infix to Prefix");
        printf("\n2. Evaluate Prefix");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1)
            return 0;

        switch (choice)
        {
            case 1:
                printf("Enter infix expression: ");
                scanf("%99s", infix);

                if (infixToPrefix(infix, prefix))
                    printf("Prefix expression: %s\n", prefix);
                else
                    printf("Invalid infix expression.\n");
                break;

            case 2:
                printf("Enter prefix expression: ");
                scanf("%99s", prefix);

                if (evaluatePrefix(prefix, &answer))
                    printf("Result: %d\n", answer);
                else
                    printf("Invalid prefix expression.\n");
                break;

            case 3:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}
```

## 4. Sample Input and Output

The nested infix expression `2*(3+(4*5))` is converted to prefix form.

```text
1. Convert Infix to Prefix
2. Evaluate Prefix
3. Exit
Enter your choice: 1
Enter infix expression: 2*(3+(4*5))
Prefix expression: *2+3*45

1. Convert Infix to Prefix
2. Evaluate Prefix
3. Exit
Enter your choice: 2
Enter prefix expression: *2+3*45
Result: 46

1. Convert Infix to Prefix
2. Evaluate Prefix
3. Exit
Enter your choice: 3
Exiting program.
```

## 5. Program Explanation

The program has two menu operations:

1. **Convert Infix to Prefix:** It reverses the infix expression, swaps `(` with `)`, converts the reversed expression into postfix using a character stack, and reverses that result to obtain prefix.
2. **Evaluate Prefix:** It scans the prefix expression from right to left. Operands are pushed onto an integer stack. When an operator is found, two values are popped, the operation is performed, and the result is pushed back.

The conversion stack and evaluation stack are separate, as required by the question.

**Input limitation:** To keep the practical program simple, operands must be single digits (`0` to `9`). Supported operators are `+`, `-`, `*`, `/`, and `^`. Exponent values must be non-negative. Division uses integer division. Enter expressions without spaces.

## 6. Header Files

| Header file | Purpose |
| ----------- | ------- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `string.h` | Provides `strlen()` and `strcpy()` for string operations. |
| `ctype.h` | Provides `isdigit()` and `isspace()` to identify digits and spaces. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| -------- | --------- | ------- |
| `a` | `char[MAX]` in `CharStack` | Stores operators and parentheses during conversion. |
| `top` | `int` | Stores the index of the top element in each stack. |
| `a` | `int[MAX]` in `IntStack` | Stores operands and intermediate results during evaluation. |
| `infix` | `char[MAX]` | Stores the input infix expression. |
| `prefix` | `char[MAX]` | Stores the converted prefix expression or input prefix expression. |
| `rev` | `char[MAX]` | Stores the reversed infix expression with swapped parentheses. |
| `post` | `char[MAX]` | Temporarily stores the postfix expression. |
| `i`, `j`, `k` | `int` | Used as loop indexes and output-string positions. |
| `ch` | `char` | Stores the current expression character. |
| `a`, `b` | `int` | Store two popped operands during prefix evaluation. |
| `result` | `int` | Stores the result of an arithmetic operation. |
| `answer` | `int` | Receives the final evaluated result. |
| `choice` | `int` | Stores the menu selection. |
| `len` | `int` | Stores the length of the prefix expression. |

## 8. Logic Explanation

### A. Stack structure and operations

A stack follows **LIFO (Last In, First Out)**. The last item inserted is the first item removed.

Both structures use `top`:

- `top = -1` means the stack is empty.
- Push increases `top` and stores the new item.
- Pop returns the top item and decreases `top`.
- Peek reads the top item without removing it.

`CharStack` stores operators and parentheses during conversion. `IntStack` stores numbers during evaluation. They are different structures so conversion data and evaluation data do not get mixed.

### B. Operator precedence

The `precedence()` function assigns:

| Operator | Precedence |
| -------- | ---------- |
| `^` | 3 (highest) |
| `*`, `/` | 2 |
| `+`, `-` | 1 |

An operator with higher precedence is performed first. Parentheses control the order explicitly.

### C. Infix-to-prefix conversion

For example:

```text
Infix:  2*(3+(4*5))
```

**Step 1 – Reverse the infix expression**

```text
) ) 5 * 4 ( + 3 ( * 2
```

Without spaces:

```text
))5*4(+3(*2
```

**Step 2 – Swap parentheses**

Every `(` becomes `)` and every `)` becomes `(`:

```text
((5*4)+3)*2
```

This makes the reversed expression suitable for stack-based conversion.

**Step 3 – Convert the changed expression to postfix**

Scan from left to right:

- If the character is a digit, add it to `post`.
- If it is `(`, push it.
- If it is `)`, pop operators until `(` is found.
- If it is an operator, pop operators of higher precedence first. Equal precedence is also popped when the current operator is `^`; this special rule preserves associativity after reversing.
- At the end, pop the remaining operators.

For this example:

```text
Changed expression: ((5*4)+3)*2
Postfix:             54*3+2*
```

**Step 4 – Reverse the postfix result**

```text
Postfix: 54*3+2*
Prefix:  *2+3*45
```

Therefore, the prefix expression is `*2+3*45`.

**Why swap parentheses?** Reversing an expression also reverses the order of its opening and closing brackets. Swapping them allows the usual bracket-processing logic to work correctly, including for nested parentheses.

### D. Prefix evaluation

Prefix expressions place the operator before its operands.

Example:

```text
Prefix: *2+3*45
```

Scan from **right to left**:

- If a digit is found, push its numeric value.
- If an operator is found, pop the first value as `a`, pop the next value as `b`, calculate `a operator b`, and push the result.

For subtraction and division, the pop order matters. Do not reverse `a` and `b`.

| Scanned character | Action | Stack (bottom to top) |
| ----------------- | ------ | -------------------- |
| `5` | Push 5 | 5 |
| `4` | Push 4 | 5, 4 |
| `*` | 4 × 5 = 20; push 20 | 20 |
| `3` | Push 3 | 20, 3 |
| `+` | 3 + 20 = 23; push 23 | 23 |
| `2` | Push 2 | 23, 2 |
| `*` | 2 × 23 = 46; push 46 | 46 |

Only one value remains, so the final answer is **46**.

### E. Important functions

| Function | Purpose |
| -------- | ------- |
| `initChar()` / `initInt()` | Set the stack top to `-1`. |
| `pushChar()` / `pushInt()` | Insert an item into the respective stack. |
| `popChar()` / `popInt()` | Remove and return the top item. |
| `peekChar()` | Read the top character without removing it. |
| `isOperator()` | Checks whether a character is an arithmetic operator. |
| `precedence()` | Returns the priority of an operator. |
| `reverseString()` | Reverses a string in place. |
| `infixToPrefix()` | Converts infix to prefix and checks parentheses/characters. |
| `evaluatePrefix()` | Evaluates a prefix expression using the integer stack. |
| `powerInt()` | Calculates a non-negative integer power. |

## 9. Algorithm

### A. Infix to Prefix

1. Read the infix expression.
2. Copy it into a temporary string and reverse the string.
3. Swap every opening parenthesis with a closing parenthesis and vice versa.
4. Initialize the character stack.
5. Scan the changed expression from left to right.
6. Add operands directly to the postfix string.
7. Push opening parentheses onto the stack.
8. For a closing parenthesis, pop operators until an opening parenthesis is found.
9. For an operator, pop operators according to precedence and associativity, then push the current operator.
10. Pop remaining operators. If parentheses are unmatched, report an invalid expression.
11. Reverse the postfix string to obtain prefix.
12. Display the prefix expression.

### B. Prefix Evaluation

1. Read the prefix expression.
2. Initialize the integer stack.
3. Scan the expression from right to left.
4. If the character is an operand, convert it to an integer and push it.
5. If it is an operator, pop two operands.
6. Perform the operation in the correct order and push the result.
7. After scanning, exactly one value must remain.
8. Display that value; otherwise report an invalid expression.

## 10. Dry Run

Consider:

```text
Infix: 2*(3+(4*5))
```

### Conversion dry run

| Stage | Expression |
| ----- | ---------- |
| Original infix | `2*(3+(4*5))` |
| Reversed | `))5*4(+3(*2` |
| Parentheses swapped | `((5*4)+3)*2` |
| Postfix obtained | `54*3+2*` |
| Reverse postfix | `*2+3*45` |

### Evaluation dry run

Input prefix: `*2+3*45`

| Step | Character scanned (right to left) | Operation | Stack |
| ---- | --------------------------------- | --------- | ----- |
| 1 | `5` | Push 5 | 5 |
| 2 | `4` | Push 4 | 5, 4 |
| 3 | `*` | 4 × 5 = 20 | 20 |
| 4 | `3` | Push 3 | 20, 3 |
| 5 | `+` | 3 + 20 = 23 | 23 |
| 6 | `2` | Push 2 | 23, 2 |
| 7 | `*` | 2 × 23 = 46 | 46 |

Final result: **46**

## 11. Important DSA Concepts

1. **Stack:** A linear data structure that follows LIFO.
2. **Push:** Inserts an element at the top of a stack.
3. **Pop:** Removes the top element from a stack.
4. **Peek:** Reads the top element without removing it.
5. **Expression conversion:** Changes infix notation into prefix notation.
6. **Expression evaluation:** Uses a stack to calculate a prefix expression.
7. **Operator precedence and associativity:** Decide the order in which operators are processed.
8. **Nested parentheses:** Parentheses inside other parentheses are handled using the stack.

## 12. Time and Space Complexity

Let `n` be the number of characters in the expression.

| Operation | Time Complexity | Reason |
| --------- | --------------- | ------ |
| Infix-to-prefix conversion | `O(n)` | Each character is scanned and pushed/popped at most a constant number of times. |
| Prefix evaluation | `O(n)` | Each character is scanned once and each stack item is pushed/popped once. |
| String reversal | `O(n)` | Each character is visited once. |

- **Best case:** `O(n)` for conversion and evaluation.
- **Average case:** `O(n)` for conversion and evaluation.
- **Worst case:** `O(n)` for conversion and evaluation.
- **Auxiliary space:** `O(n)` for the temporary strings and stacks.

## 13. Compilation and Execution

### Linux / macOS

```bash
gcc student.c -o output
./output
```

### Windows (MinGW)

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

**1. What is a stack?**  
A stack is a linear data structure that follows LIFO (Last In, First Out).

**2. What is the main difference between infix and prefix notation?**  
In infix, the operator is between operands (`A+B`). In prefix, the operator comes before operands (`+AB`).

**3. Why is the infix expression reversed and its parentheses swapped during conversion?**  
This allows infix-to-prefix conversion to be performed using a stack-based postfix conversion method.

**4. Why is prefix evaluation performed from right to left?**  
The operands of an operator are encountered before that operator when scanning a prefix expression from right to left.

**5. What is the time complexity of conversion and evaluation?**  
Both take `O(n)` time because each expression character is processed a constant number of times.

## 15. Important Exam Points

| Remember | Key point |
| -------- | --------- |
| Stack initialization | Set `top = -1`. |
| Push | `a[++top] = value`. |
| Pop | Return `a[top--]`. |
| Conversion stack | Use a character stack for operators and parentheses. |
| Conversion method | Reverse infix, swap brackets, convert to postfix, then reverse. |
| Evaluation stack | Use a separate integer stack. |
| Evaluation direction | Scan prefix from right to left. |
| Operand handling | Push the digit's value (`ch - '0'`). |
| Operator handling | Pop two values, calculate in correct order, and push result. |
| Final check | A valid evaluated prefix expression leaves exactly one stack value. |
