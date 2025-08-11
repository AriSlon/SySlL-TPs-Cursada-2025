// Este es un codigo que le pedimos a chatGPT que nos haga
// que contenga varios casos de prueba para probar al automata

/*==============================================================
     STRING, CHAR, ANSI ESCAPE SEQUENCE & FLOAT/DOUBLE MATH PLAYGROUND
==============================================================*/

#include <stdio.h>
#include <string.h>  // strlen, strcpy, strcat, memset
#include <ctype.h>   // toupper, tolower
#include <stdlib.h>  // atoi

#define ESC "\x1b"  // ANSI escape character

/*========================== 1 / ENTRY POINT ==========================*/
int/* math can go anywhere */main() {

    /*========================== 2 / BASIC CHARACTERS ==========================*/
    char a = 'A';
    char quote = '\''; 
    char dquote = '"'; 
    char nl = '\n';
    printf("Char A: %c, Quote: %c, Double Quote: %c%c", a, quote, dquote, nl);

    /*========================== 3 / ANSI COLORS ==========================*/
    printf(ESC "[31mThis is red text\n");
    printf(ESC "[32mThis is green text\n");
    printf(ESC "[33mThis is yellow text\n");
    printf(ESC "[34mThis is blue text\n");
    printf(ESC "[0mBack to normal text\n");

    /*========================== 4 / ESCAPING QUOTES ==========================*/
    printf("She said: \"Hello, world!\"\n");
    printf("It's a beautiful day!\n");

    /*========================== 5 / STRING CONCATENATION ==========================*/
    char str[128] = "Hello";
    strcat(str, ", ");
    strcat(str, "world");
    strcat(str, "!");
    printf("Concatenated string: %s\n", str);

    /*========================== 6 / STRING LENGTH + MATH ==========================*/
    size_t len = strlen(str);
    printf("Length: %zu\n", len);
    printf("Length divided by 2: %zu\n", len / 2);
    printf("Length times 3: %zu\n", len * 3);

    /*========================== 7 / ASCII VALUES + MATH ==========================*/
    int asciiA = (int)'A';
    printf("ASCII of 'A': %d\n", asciiA);
    printf("'A' + 5 = %d (char: %c)\n", asciiA + 5, asciiA + 5);
    printf("ASCII of '\\n': %d\n", (int)'\n');

    /*========================== 8 / CURSOR MOVEMENT ==========================*/
    printf(ESC "[2A");
    printf("Moved cursor up 2 lines!\n");

    /*========================== 9 / WEIRD STRINGS ==========================*/
    char weird[] = "This\tstring\nhas \"weird\" chars and 'quotes'\n";
    printf("%s", weird);

    /*========================== 10 / ESCAPE BACKSLASH + MATH ==========================*/
    printf("This is how you print a backslash: \\\n");
    printf("2 + 2 = %d\n", 2 + 2);
    printf("35 / 56 = %.4f\n", 35 / 56.0); // floating point division

    /*========================== 11 / COMBO ARRAY ==========================*/
    char combo[] = { 'H', 'i', ',', ' ', '"', 'C', '"', '\0' };
    printf("Combo array: %s\n", combo);

    /*========================== 12 / STRING COPYING + MATH ==========================*/
    char copySrc[] = "Copy me!";
    char copyDst[64];
    strcpy(copyDst, copySrc);
    printf("Copied string: %s\n", copyDst);
    printf("7 * 8 = %d\n", 7 * 8);

    /*========================== 13 / STRING CLEARING ==========================*/
    memset(copyDst, 0, sizeof(copyDst));
    printf("After memset, string is: '%s'\n", copyDst);
    printf("Random subtraction: 100 - 42 = %d\n", 100 - 42);

    /*========================== 14 / TOUPPER / TOLOWER ==========================*/
    char mixedCase[] = "ThiS Is A MiXeD StrIng";
    for (size_t i = 0; i < strlen(mixedCase); i++) mixedCase[i] = tolower(mixedCase[i]);
    printf("Lowercase: %s\n", mixedCase);
    for (size_t i = 0; i < strlen(mixedCase); i++) mixedCase[i] = toupper(mixedCase[i]);
    printf("Uppercase: %s\n", mixedCase);

    /*========================== 15 / PARSING NUMBERS ==========================*/
    char numStr[] = "1234";
    int num = atoi(numStr);
    printf("String '%s' converted to int: %d\n", numStr, num);
    printf("%d + 66 = %d\n", num, num + 66);

    /*========================== 16 / MULTILINE STRINGS ==========================*/
    printf("This is line 1\n"
           "This is line 2 (5 * 5 = %d)\n"
           "And this is line 3 (99 / 3 = %d)\n", 5 * 5, 99 / 3);

    /*========================== 17 / FLOAT AND DOUBLE MATH ==========================*/
    float f1 = 35.0f;
    float f2 = 56.0f;
    double d1 = 1234.5678;
    double d2 = 0.0001;

    // Basic float operations
    float fSum = f1 + f2;
    float fDiff = f2 - f1;
    float fMul = f1 * f2;
    float fDiv = f1 / f2;

    // Basic double operations
    double dSum = d1 + d2;
    double dDiff = d1 - d2;
    double dMul = d1 * d2;
    double dDiv = d1 / d2;

    printf("Float operations:\n");
    printf(" %.2f + %.2f = %.2f\n", f1, f2, fSum);
    printf(" %.2f - %.2f = %.2f\n", f2, f1, fDiff);
    printf(" %.2f * %.2f = %.2f\n", f1, f2, fMul);
    printf(" %.2f / %.2f = %.6f\n", f1, f2, fDiv);

    printf("Double operations:\n");
    printf(" %.4lf + %.4lf = %.4lf\n", d1, d2, dSum);
    printf(" %.4lf - %.4lf = %.4lf\n", d1, d2, dDiff);
    printf(" %.4lf * %.4lf = %.8lf\n", d1, d2, dMul);
    printf(" %.4lf / %.4lf = %.8lf\n", d1, d2, dDiv);

    /* Edge case: division by zero float/double */
    float fZero = 0.0f;
    double dZero = 0.0;

    printf("Division by zero examples:\n");
    printf(" %.2f / %.2f = %f (float, expect inf or NaN)\n", f1, fZero, f1 / fZero);
    printf(" %.4lf / %.4lf = %f (double, expect inf or NaN)\n", d1, dZero, d1 / dZero);

    /*========================== 18 / ANIMATION + MATH ==========================*/
    printf("Loading");
    fflush(stdout);
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        for (volatile long j = 0; j < (50000000 / 5); j++);
    }
    printf("\nDone! (2^5 = %d)\n", 1 << 5);

    /*========================== 19 / FINISH ==========================*/
    printf(ESC "[35mGoodbye!%c", nl);
    printf(ESC "[0m");

    return 0;
}