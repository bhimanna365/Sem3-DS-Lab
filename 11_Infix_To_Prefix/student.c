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
