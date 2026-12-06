#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/util.h>

#include "./collections.h"

const char SL_COLLECTIONS_TYPE_DOUBLE = 0;

#define FLOAT_CHAR_MAX 10

extern char *DoubleToString(void *num)
{
    char *double_as_string =
        malloc((sizeof(char) * FLOAT_CHAR_MAX) + sizeof(char));
    if (double_as_string == NULL)
    {
        errno = ENOMEM;
        return NULL;
    }
    (void)gcvt(*(double *)num, FLOAT_CHAR_MAX, double_as_string);
    double_as_string[FLOAT_CHAR_MAX] = NULL_CHAR;
    return double_as_string;
}

extern double *DoubleInit(double value)
{
    double *new_double = malloc(sizeof(double));
    if (new_double != NULL)
    {
        *new_double = value;
    }
    return new_double;
}

extern void *DoubleDuplicate(void *original)
{
    if (original == NULL)
    {
        return NULL;
    }

    double *copy = malloc(sizeof(double));
    if (copy != NULL)
    {
        *copy = *(double *)original;
    }
    return copy;
}

extern void DoublePrint(void *value)
{
    if (value != NULL)
    {
        printf("%f", *((double *)value));
    }
}

extern u_int32_t DoubleHash(void *d)
{
    if (d == NULL)
    {
        return 0;
    }
    return (u_int32_t) * (int *)d;
}

extern bool DoubleEquivalence(void *d1, void *d2)
{
    if (d1 == NULL && d2 == NULL)
    {
        return true;
    }
    else if (d1 == NULL || d2 == NULL)
    {
        return false;
    }
    return *(double *)d1 == *(double *)d2;
}

ItemValueOperations ITEM_VALUE_DOUBLE_DEFAULT_OPERATIONS = {
    .freeFunction = free,
    .printFunction = DoublePrint,
    .toStringFunction = DoubleToString,
    .duplicateFunction = DoubleDuplicate,
    .equivalenceFunction = DoubleEquivalence,
    .hashFunction = DoubleHash};
