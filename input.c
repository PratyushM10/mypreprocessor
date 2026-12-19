
#include <stdio.h>
#include <stdlib.h>
#include "myheader.h"
/* ==================================
   TEST 1: COMMENT REMOVAL
   ================================== */

// This is a single-line comment

/*
   This is a
   multi-line comment
*/

int global = 10; // Comment after statement

/* Comment between */ int number = 20;


/* ==================================
   TEST 2: OBJECT-LIKE MACROS
   ================================== */

#define PI 3.14
#define MAX 100
#define MIN 10
#define NAME "Pratyush"

int a = PI;
int b = MAX;
int c = MIN;


/* ==================================
   TEST 3: MACRO REDEFINITION
   ================================== */

#define VALUE 50
int first = VALUE;

#define VALUE 200
int second = VALUE;


/* ==================================
   TEST 4: FUNCTION-LIKE MACROS
   ================================== */

#define SQUARE(x) ((x)*(x))
#define CUBE(x) ((x)*(x)*(x))
#define ADD(x) ((x)+10)
#define DOUBLE(x) ((x)*2)

int square_result = SQUARE(5);
int cube_result = CUBE(3);
int add_result = ADD(20);
int double_result = DOUBLE(15);


/* ==================================
   TEST 5: NESTED PARENTHESES
   ================================== */

int nested = SQUARE((2+3));


/* ==================================
   TEST 6: UNDEF
   ================================== */

#define TEMP 999
int before_undef = TEMP;

#undef TEMP

int after_undef = TEMP;


/* ==================================
   TEST 7: MULTIPLE MACRO USAGES
   ================================== */

int x = PI + MAX + MIN;
int y = SQUARE(4) + SQUARE(6);


/* ==================================
   TEST 8: STRINGS AND CHARACTERS
   ================================== */

#define ABC 123

char ch = 'A';

char *str = "ABC should not be expanded";

printf("PI is PI and ABC is ABC\n");


/* ==================================
   TEST 9: NORMAL C CODE
   ================================== */

int main()
{
    int p = 10;
    int q = 20;

    int sum = p + q;

    if (sum > 20)
    {
        printf("Sum is greater than 20\n");
    }

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", i);
    }

    return 0;
}
