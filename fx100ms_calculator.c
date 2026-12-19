#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define PI 3.14159265358979323846

double memoryValue = 0.0;
int degreeMode = 1;

typedef struct {
    double value;
    double stored;
    char op;
    int newInput;
    int error;
    char display[64];
} Calculator;

double toRadians(double x) {
    return degreeMode ? x * PI / 180.0 : x;
}

void show(Calculator *c) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    printf("\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |              CASIO fx-100MS  (SIMULATOR)         |\n");
    printf("  |--------------------------------------------------|\n");
    printf("  |  %s%-44s|\n", degreeMode ? "D  " : "R  ", c->display);
    printf("  +--------------------------------------------------+\n");
    printf("  |  7       8       9       DEL      AC             |\n");
    printf("  |  4       5       6       x       /              |\n");
    printf("  |  1       2       3       +       -              |\n");
    printf("  |  0       .       +/-     =       Ans            |\n");
    printf("  |--------------------------------------------------|\n");
    printf("  | sin     cos     tan     log     ln               |\n");
    printf("  | sqrt    x^2     1/x     x!      DEG/RAD          |\n");
    printf("  |--------------------------------------------------|\n");
    printf("  | Memory: M+  M-  MR  MC       q = Quit            |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  Enter a key/command: ");
}

void setDisplay(Calculator *c) {
    snprintf(c->display, sizeof(c->display), "%.10g", c->value);
}

void clearAll(Calculator *c) {
    c->value = 0;
    c->stored = 0;
    c->op = 0;
    c->newInput = 1;
    c->error = 0;
    strcpy(c->display, "0");
}

void inputDigit(Calculator *c, char ch) {
    if (c->newInput || c->error) {
        strcpy(c->display, (char[]){ch, '\0'});
        c->newInput = 0;
        c->error = 0;
    } else if (strlen(c->display) < 25) {
        if (!(ch == '.' && strchr(c->display, '.'))) {
            size_t n = strlen(c->display);
            c->display[n] = ch;
            c->display[n + 1] = '\0';
        }
    }
    c->value = atof(c->display);
}

void calculate(Calculator *c) {
    double a = c->stored, b = c->value, result = 0;
    switch (c->op) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0) { c->error = 1; strcpy(c->display, "Math ERROR"); return; }
            result = a / b; break;
        case '^': result = pow(a, b); break;
        default: return;
    }
    c->value = result;
    setDisplay(c);
}

void chooseOperator(Calculator *c, char op) {
    if (c->error) return;
    if (c->op && !c->newInput) calculate(c);
    c->stored = c->value;
    c->op = op;
    c->newInput = 1;
}

void unary(Calculator *c, const char *cmd) {
    double x = c->value, y = x;
    if (c->error) return;

    if (!strcmp(cmd, "sin")) y = sin(toRadians(x));
    else if (!strcmp(cmd, "cos")) y = cos(toRadians(x));
    else if (!strcmp(cmd, "tan")) {
        double angle = toRadians(x);
        if (fabs(cos(angle)) < 1e-12) {
            c->error = 1; strcpy(c->display, "Math ERROR"); return;
        }
        y = tan(angle);
    }
    else if (!strcmp(cmd, "log")) {
        if (x <= 0) { c->error = 1; strcpy(c->display, "Math ERROR"); return; }
        y = log10(x);
    }
    else if (!strcmp(cmd, "ln")) {
        if (x <= 0) { c->error = 1; strcpy(c->display, "Math ERROR"); return; }
        y = log(x);
    }
    else if (!strcmp(cmd, "sqrt")) {
        if (x < 0) { c->error = 1; strcpy(c->display, "Math ERROR"); return; }
        y = sqrt(x);
    }
    else if (!strcmp(cmd, "x2")) y = x * x;
    else if (!strcmp(cmd, "inv")) {
        if (x == 0) { c->error = 1; strcpy(c->display, "Math ERROR"); return; }
        y = 1.0 / x;
    }
    else if (!strcmp(cmd, "fact")) {
        if (x < 0 || x > 170 || floor(x) != x) {
            c->error = 1; strcpy(c->display, "Math ERROR"); return;
        }
        y = 1;
        for (int i = 2; i <= (int)x; i++) y *= i;
    }

    c->value = y;
    setDisplay(c);
    c->newInput = 1;
}

int main(void) {
    Calculator calc;
    char command[32];

    clearAll(&calc);

    while (1) {
        show(&calc);
        if (scanf("%31s", command) != 1) break;

        for (int i = 0; command[i]; i++)
            command[i] = (char)tolower((unsigned char)command[i]);

        if (!strcmp(command, "q")) break;
        else if (!strcmp(command, "ac")) clearAll(&calc);
        else if (!strcmp(command, "del")) {
            if (!calc.newInput && !calc.error) {
                size_t n = strlen(calc.display);
                if (n > 1) calc.display[n - 1] = '\0';
                else strcpy(calc.display, "0");
                calc.value = atof(calc.display);
            }
        }
        else if (!strcmp(command, "ans")) {
            calc.newInput = 1;
            setDisplay(&calc);
        }
        else if (!strcmp(command, "deg")) degreeMode = 1;
        else if (!strcmp(command, "rad")) degreeMode = 0;
        else if (!strcmp(command, "m+")) memoryValue += calc.value;
        else if (!strcmp(command, "m-")) memoryValue -= calc.value;
        else if (!strcmp(command, "mr")) {
            calc.value = memoryValue; setDisplay(&calc); calc.newInput = 1;
        }
        else if (!strcmp(command, "mc")) memoryValue = 0;
        else if (!strcmp(command, "sin") || !strcmp(command, "cos") ||
                 !strcmp(command, "tan") || !strcmp(command, "log") ||
                 !strcmp(command, "ln") || !strcmp(command, "sqrt") ||
                 !strcmp(command, "x2") || !strcmp(command, "inv") ||
                 !strcmp(command, "fact")) unary(&calc, command);
        else if (strlen(command) == 1 && isdigit((unsigned char)command[0]))
            inputDigit(&calc, command[0]);
        else if (!strcmp(command, ".")) inputDigit(&calc, '.');
        else if (!strcmp(command, "+/-")) {
            calc.value = -calc.value; setDisplay(&calc);
        }
        else if (!strcmp(command, "+") || !strcmp(command, "-") ||
                 !strcmp(command, "*") || !strcmp(command, "/") ||
                 !strcmp(command, "^")) chooseOperator(&calc, command[0]);
        else if (!strcmp(command, "=")) {
            calculate(&calc); calc.op = 0; calc.newInput = 1;
        }
        else {
            strcpy(calc.display, "Invalid key");
            calc.error = 1;
        }
    }

    printf("\nCalculator closed. Thank you!\n");
    return 0;
}
