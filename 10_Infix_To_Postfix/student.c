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
