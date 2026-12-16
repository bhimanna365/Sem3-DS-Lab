# DSA Practical – Program 10: Infix to Postfix Conversion and Evaluation

## 1. Practical Question

Develop a menu driven program to convert infix expression to postfix expression using stack and evaluate the postfix expression. (Test for nested parenthesized expressions)

**Note:** Define Stack structure and implement the operations. Use different stacks for conversion and evaluation.

## 2. Aim

To convert an infix expression into postfix form using a character stack and evaluate a postfix expression using a separate integer stack. The program also handles nested parentheses.

## 3. Program

```c
#include <stdio.h>
#include <ctype.h>

#define MAX 100

// Stack used for infix-to-postfix conversion
struct CharStack
{
    char item[MAX];
    int top;
};

// Stack used for postfix evaluation
struct IntStack
{
    int item[MAX];
    int top;
};

void initCharStack(struct CharStack *s)
{
    s->top = -1;
}

void initIntStack(struct IntStack *s)
{
    s->top = -1;
}

int isCharEmpty(struct CharStack *s)
{
    return s->top == -1;
}

int isIntEmpty(struct IntStack *s)
{
    return s->top == -1;
}

int pushChar(struct CharStack *s, char ch)
{
    if (s->top == MAX - 1)
        return 0;

    s->item[++s->top] = ch;
    return 1;
}

char popChar(struct CharStack *s)
{
    return s->item[s->top--];
}

char peekChar(struct CharStack *s)
{
    return s->item[s->top];
}

int pushInt(struct IntStack *s, int value)
{
    if (s->top == MAX - 1)
        return 0;

    s->item[++s->top] = value;
    return 1;
}

int popInt(struct IntStack *s)
{
    return s->item[s->top--];
}

int precedence(char op)
{
    if (op == '^')
        return 3;
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}

int isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '/' || ch == '^';
}

int powerInt(int base, int exp)
{
    int result = 1, i;

    for (i = 0; i < exp; i++)
        result = result * base;

    return result;
}

int infixToPostfix(char infix[], char postfix[])
{
    struct CharStack s;
    int i, j = 0;
    char ch;

    initCharStack(&s);

    for (i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if (ch == ' ')
            continue;

        if (isdigit((unsigned char)ch))
        {
            postfix[j++] = ch;
        }
        else if (ch == '(')
        {
            if (!pushChar(&s, ch))
                return 0;
        }
        else if (ch == ')')
        {
            while (!isCharEmpty(&s) && peekChar(&s) != '(')
                postfix[j++] = popChar(&s);

            if (isCharEmpty(&s))
                return 0;  // Closing bracket has no matching opening bracket

            popChar(&s);   // Remove '('
        }
        else if (isOperator(ch))
        {
            while (!isCharEmpty(&s) && peekChar(&s) != '(' &&
                   (precedence(peekChar(&s)) > precedence(ch) ||
                   (precedence(peekChar(&s)) == precedence(ch) && ch != '^')))
            {
                postfix[j++] = popChar(&s);
            }

            if (!pushChar(&s, ch))
                return 0;
        }
        else
        {
            return 0;  // Invalid character
        }
    }

    while (!isCharEmpty(&s))
    {
        if (peekChar(&s) == '(')
            return 0;  // Opening bracket has no matching closing bracket

        postfix[j++] = popChar(&s);
    }

    postfix[j] = '\0';
    return 1;
}

int evaluatePostfix(char postfix[], int *answer)
{
    struct IntStack s;
    int i, a, b, result;
    char ch;

    initIntStack(&s);

    for (i = 0; postfix[i] != '\0'; i++)
    {
        ch = postfix[i];

        if (ch == ' ')
            continue;

        if (isdigit((unsigned char)ch))
        {
            if (!pushInt(&s, ch - '0'))
                return 0;
        }
        else if (isOperator(ch))
        {
            if (s.top < 1)
                return 0;  // Not enough operands

            b = popInt(&s);
            a = popInt(&s);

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
                default:
                    return 0;
            }

            if (!pushInt(&s, result))
                return 0;
        }
        else
        {
            return 0;
        }
    }

    if (s.top != 0)
        return 0;  // A valid expression must leave exactly one result

    *answer = popInt(&s);
    return 1;
}

int main()
{
    char infix[MAX], postfix[MAX];
    int choice, result;

    do
    {
        printf("\n--- Infix and Postfix Expression ---\n");
        printf("1. Convert infix to postfix\n");
        printf("2. Evaluate postfix expression\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter infix expression (single-digit operands): ");
                scanf("%99s", infix);

                if (infixToPostfix(infix, postfix))
                    printf("Postfix expression: %s\n", postfix);
                else
                    printf("Invalid infix expression or stack overflow.\n");
                break;

            case 2:
                printf("Enter postfix expression (single-digit operands): ");
                scanf("%99s", postfix);

                if (evaluatePostfix(postfix, &result))
                    printf("Result: %d\n", result);
                else
                    printf("Invalid postfix expression or division by zero.\n");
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

This example tests nested parentheses using the infix expression `2*(3+(4*5))`. Its postfix form is `2345*+*`, and its value is 46.

```text
--- Infix and Postfix Expression ---
1. Convert infix to postfix
2. Evaluate postfix expression
3. Exit
Enter your choice: 1
Enter infix expression (single-digit operands): 2*(3+(4*5))
Postfix expression: 2345*+*

--- Infix and Postfix Expression ---
1. Convert infix to postfix
2. Evaluate postfix expression
3. Exit
Enter your choice: 2
Enter postfix expression (single-digit operands): 2345*+*
Result: 46

--- Infix and Postfix Expression ---
1. Convert infix to postfix
2. Evaluate postfix expression
3. Exit
Enter your choice: 3
Exiting program.
```

## 5. Program Explanation

The program performs two main tasks:

1. **Infix to postfix conversion:** It reads an infix expression and uses a character stack to temporarily store operators and parentheses. Operands are copied directly to the postfix expression.
2. **Postfix evaluation:** It reads a postfix expression and uses a separate integer stack to calculate the answer.

The program supports the operators `+`, `-`, `*`, `/`, and `^`, along with parentheses. It supports nested parentheses such as `2*(3+(4*5))`.

**Input limitation:** To keep the practical program simple, operands must be single digits (`0` to `9`). Do not enter multi-digit numbers, decimal numbers, or spaces within a number. Division uses integer division. Exponentiation uses a non-negative integer exponent.

## 6. Header Files

| Header file | Purpose |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `ctype.h` | Provides `isdigit()` to check whether a character is a digit. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `item` in `CharStack` | `char[MAX]` | Stores operators and opening parentheses during conversion. |
| `top` in `CharStack` | `int` | Stores the top index of the character stack. |
| `item` in `IntStack` | `int[MAX]` | Stores numbers during postfix evaluation. |
| `top` in `IntStack` | `int` | Stores the top index of the integer stack. |
| `infix` | `char[MAX]` | Stores the input infix expression. |
| `postfix` | `char[MAX]` | Stores the converted postfix expression or the postfix input to evaluate. |
| `i` | `int` | Traverses the input expression. |
| `j` | `int` | Tracks the position where the next postfix character is stored. |
| `ch` | `char` | Stores the current expression character. |
| `op` | `char` | Stores an operator passed to `precedence()`. |
| `value` | `int` | Value passed to the integer stack's push operation. |
| `a`, `b` | `int` | Operands popped from the evaluation stack. |
| `result` | `int` | Stores an arithmetic result or final answer. |
| `answer` | `int *` | Receives the final evaluated answer through a pointer. |
| `base`, `exp` | `int` | Base and exponent used by `powerInt()`. |
| `choice` | `int` | Stores the menu selection. |
| `s` | Stack structure | Local stack used by conversion or evaluation. |

## 8. Logic Explanation

### A. What are infix and postfix expressions?

**Infix:** The operator is written between operands.

Example: `A+B`

**Postfix:** The operator is written after its operands.

Example: `AB+`

For the expression:

```text
2 + 3 * 4
```

The postfix expression is:

```text
234*+
```

Multiplication is performed before addition because it has higher precedence.

### B. Stack structure

The program defines two different stack structures.

```c
struct CharStack
{
    char item[MAX];
    int top;
};

struct IntStack
{
    int item[MAX];
    int top;
};
```

- `CharStack` stores operators and parentheses during conversion.
- `IntStack` stores integer operands and intermediate results during evaluation.
- `top` stores the index of the top element.
- `top = -1` means the stack is empty.

This satisfies the requirement to use separate stacks for conversion and evaluation.

### C. Stack initialization

```c
void initCharStack(struct CharStack *s)
{
    s->top = -1;
}
```

The stack is passed using a pointer. Setting `top` to `-1` makes it empty.

`initIntStack()` performs the same operation for the integer stack.

### D. Push, pop, and peek operations

**Push:** Adds an item to the top of the stack.

```c
s->item[++s->top] = ch;
```

The top index is increased first, and then the item is stored.

**Pop:** Removes and returns the top item.

```c
return s->item[s->top--];
```

The top item is returned, and the top index is decreased.

**Peek:** Reads the top item without removing it.

```c
return s->item[s->top];
```

The program also checks whether the stack is full before pushing and whether it is empty before popping or peeking.

### E. Operator precedence

The `precedence()` function decides which operator has higher priority.

| Operator | Precedence |
| --- | ---: |
| `^` | 3 |
| `*`, `/` | 2 |
| `+`, `-` | 1 |

The `^` operator is right-associative. The conversion condition handles this by not popping an operator of equal precedence when the current operator is `^`.

### F. Infix to postfix conversion

The function is:

```c
infixToPostfix(infix, postfix)
```

It scans the infix expression from left to right.

**Rules used:**

1. If the character is an operand (digit), copy it directly to postfix.
2. If it is `(`, push it onto the character stack.
3. If it is `)`, pop operators to postfix until `(` is found. Remove the `(` without copying it.
4. If it is an operator, pop higher-precedence operators from the stack. Also pop equal-precedence operators for left-associative operators. Then push the current operator.
5. After scanning the expression, pop all remaining operators to postfix.
6. If parentheses do not match, report an invalid expression.

**Example:** `2*(3+(4*5))`

| Scanned character | Action | Postfix so far |
| --- | --- | --- |
| `2` | Copy operand | `2` |
| `*` | Push operator | `2` |
| `(` | Push opening bracket | `2` |
| `3` | Copy operand | `23` |
| `+` | Push operator | `23` |
| `(` | Push opening bracket | `23` |
| `4` | Copy operand | `234` |
| `*` | Push operator | `234` |
| `5` | Copy operand | `2345` |
| `)` | Pop `*`, remove `(` | `2345*` |
| `)` | Pop `+`, remove `(` | `2345*+` |
| End | Pop remaining `*` | `2345*+*` |

Final postfix expression: `2345*+*`.

Nested parentheses work because each opening parenthesis is pushed and each closing parenthesis pops only up to its matching opening parenthesis.

### G. Postfix evaluation

The function is:

```c
evaluatePostfix(postfix, &result)
```

It uses the separate integer stack.

**Rules used:**

1. If the character is a digit, convert it into an integer and push it.
2. If it is an operator, pop the second operand `b`, then pop the first operand `a`.
3. Calculate `a operator b`.
4. Push the result back onto the stack.
5. At the end, a valid expression must leave exactly one value in the stack.

The digit is converted to an integer using:

```c
ch - '0'
```

For an operator, the order of popping is important. For subtraction, `a - b` must be calculated, not `b - a`.

**Example:** Evaluate `2345*+*`.

| Character | Operation | Stack (bottom to top) |
| --- | --- | --- |
| `2` | Push 2 | `2` |
| `3` | Push 3 | `2, 3` |
| `4` | Push 4 | `2, 3, 4` |
| `5` | Push 5 | `2, 3, 4, 5` |
| `*` | Pop 5 and 4; calculate 4 × 5 = 20; push 20 | `2, 3, 20` |
| `+` | Pop 20 and 3; calculate 3 + 20 = 23; push 23 | `2, 23` |
| `*` | Pop 23 and 2; calculate 2 × 23 = 46; push 46 | `46` |

Final answer: `46`.

### H. Arithmetic operations

The `switch` statement performs the required calculation:

- `+` adds the operands.
- `-` subtracts the second operand from the first.
- `*` multiplies the operands.
- `/` divides the first operand by the second using integer division.
- `^` calls `powerInt()` to calculate the power.

Before division, the program checks whether the second operand is zero. Negative exponents are rejected by this simple integer implementation.

### I. Menu-driven main function

The `do-while` loop repeatedly displays the menu.

- Choice 1 reads an infix expression, converts it, and displays postfix.
- Choice 2 reads a postfix expression, evaluates it, and displays the result.
- Choice 3 exits the program.

The `switch` statement selects the operation based on the user's choice.

## 9. Algorithm

### Algorithm for Infix to Postfix Conversion

1. Initialize the character stack with `top = -1`.
2. Read the infix expression from left to right.
3. If the character is a digit, add it to postfix.
4. If it is `(`, push it onto the stack.
5. If it is `)`, pop operators to postfix until `(` is found, then remove `(`.
6. If it is an operator, pop operators with higher precedence. Also pop equal-precedence operators unless the current operator is `^`.
7. Push the current operator.
8. After scanning, pop remaining operators to postfix.
9. If unmatched parentheses or invalid characters are found, report an error.
10. End.

### Algorithm for Postfix Evaluation

1. Initialize the integer stack with `top = -1`.
2. Read the postfix expression from left to right.
3. If the character is a digit, convert it to an integer and push it.
4. If it is an operator:
   - Pop the second operand `b`.
   - Pop the first operand `a`.
   - Perform `a operator b`.
   - Push the result.
5. Check for division by zero and invalid stack conditions.
6. At the end, ensure exactly one value remains.
7. Pop that value as the final answer.
8. End.

## 10. Dry Run

Consider the nested infix expression:

```text
2*(3+(4*5))
```

**Conversion dry run:**

| Step | Character | Stack (bottom to top) | Postfix |
| --- | --- | --- | --- |
| 1 | `2` | Empty | `2` |
| 2 | `*` | `*` | `2` |
| 3 | `(` | `*, (` | `2` |
| 4 | `3` | `*, (` | `23` |
| 5 | `+` | `*, (, +` | `23` |
| 6 | `(` | `*, (, +, (` | `23` |
| 7 | `4` | `*, (, +, (` | `234` |
| 8 | `*` | `*, (, +, (, *` | `234` |
| 9 | `5` | `*, (, +, (, *` | `2345` |
| 10 | `)` | `*, (, +` | `2345*` |
| 11 | `)` | `*` | `2345*+` |
| 12 | End | Empty | `2345*+*` |

**Evaluation dry run:**

| Step | Symbol | Operation | Stack |
| --- | --- | --- | --- |
| 1 | `2` | Push 2 | `2` |
| 2 | `3` | Push 3 | `2, 3` |
| 3 | `4` | Push 4 | `2, 3, 4` |
| 4 | `5` | Push 5 | `2, 3, 4, 5` |
| 5 | `*` | 4 × 5 = 20 | `2, 3, 20` |
| 6 | `+` | 3 + 20 = 23 | `2, 23` |
| 7 | `*` | 2 × 23 = 46 | `46` |

**Final result: 46**

## 11. Important DSA Concepts

- **Stack:** A linear data structure that follows LIFO (Last In, First Out).
- **Push:** Inserts an element at the top of the stack.
- **Pop:** Removes the top element.
- **Peek:** Reads the top element without removing it.
- **Infix expression:** Operator appears between operands.
- **Postfix expression:** Operator appears after operands.
- **Operator precedence:** Determines which operator is processed first.
- **Parentheses:** Control the order of operations and can be nested.
- **Separate stacks:** A character stack is used for conversion, and an integer stack is used for evaluation.

## 12. Time and Space Complexity

Let `n` be the number of characters in the expression.

| Operation | Best case | Average case | Worst case |
| --- | --- | --- | --- |
| Infix to postfix conversion | O(n) | O(n) | O(n) |
| Postfix evaluation | O(n) | O(n) | O(n) |

**Explanation:**
- Each character is scanned once during conversion.
- Each operator is pushed and popped at most once.
- Each character is scanned once during postfix evaluation.
- Therefore, both operations take O(n) time.

**Space complexity:** O(n) for each operation in the worst case, because the stack and output expression may store up to O(n) characters or values.

## 13. Compilation and Execution

**Linux / macOS:**

```bash
gcc student.c -o output
./output
```

**Windows (Command Prompt with GCC):**

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

**1. What is a stack?**  
A linear data structure that follows LIFO: Last In, First Out.

**2. What is the difference between infix and postfix expressions?**  
In infix, the operator is between operands (`A+B`). In postfix, it follows the operands (`AB+`).

**3. Why are two different stacks used in this program?**  
A character stack stores operators during conversion, while an integer stack stores values during evaluation.

**4. Why are parentheses used in infix-to-postfix conversion?**  
They control the order of operations. The stack processes operators inside matching parentheses first, including nested parentheses.

**5. What is the time complexity of conversion and evaluation?**  
Both take O(n) time, where `n` is the number of expression characters.

## 15. Important Exam Points

| Important statement / function | Purpose |
| --- | --- |
| `s->top = -1;` | Initializes an empty stack. |
| `s->item[++s->top] = ch;` | Pushes an item onto the stack. |
| `return s->item[s->top--];` | Pops the top item. |
| `s->item[s->top]` | Peeks at the top item. |
| `precedence()` | Gives priority to operators. |
| `infixToPostfix()` | Converts infix into postfix using `CharStack`. |
| `evaluatePostfix()` | Evaluates postfix using `IntStack`. |
| `ch - '0'` | Converts a digit character into an integer. |
| `b = popInt(&s); a = popInt(&s);` | Gets operands in the correct order. |
| `isdigit()` | Checks whether a character is a digit. |
| LIFO | Stack follows Last In, First Out. |
| Nested parentheses | Each opening bracket is matched with its closing bracket. |
