#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/util.h>

#include "./collections.h"

#define SL_BOOL_TRUE "true"
#define SL_BOOL_FALSE "false"

const char SL_COLLECTIONS_TYPE_BOOL = 0;

extern bool *BoolInit(bool value)
{
    bool *new_bool = malloc(sizeof(bool));
    if (new_bool != NULL)
    {
        *new_bool = value;
    }
    return new_bool;
}

extern void *BoolDuplicate(void *original)
{
    if (original == NULL)
    {
        return NULL;
    }

    bool *copy = malloc(sizeof(bool));
    if (copy != NULL)
    {
        *copy = *(bool *)original;
    }
    return copy;
}

extern void BoolPrint(void *value)
{
    if (value != NULL)
    {
        if (*(bool *)value)
        {
            printf("%s", SL_BOOL_TRUE);
        }
        else
        {
            printf("%s", SL_BOOL_FALSE);
        }
    }
}

extern char *BoolToString(void *b)
{
    if (*(bool *)b)
    {
        return StringInit(SL_BOOL_TRUE);
    }
    else
    {
        return StringInit(SL_BOOL_FALSE);
    }
}

extern u_int32_t BoolHash(void *b)
{
    if (b == NULL)
    {
        return 0;
    }
    return (u_int32_t) * (bool *)b;
}

extern bool BoolEquivalence(void *b1, void *b2)
{
    if (b1 == NULL && b2 == NULL)
    {
        return true;
    }
    else if (b1 == NULL || b2 == NULL)
    {
        return false;
    }
    return *(bool *)b1 == *(bool *)b2;
}

ItemValueOperations ITEM_VALUE_BOOL_DEFAULT_OPERATIONS = {
    .freeFunction = free,
    .printFunction = BoolPrint,
    .toStringFunction = BoolToString,
    .duplicateFunction = BoolDuplicate,
    .equivalenceFunction = BoolEquivalence,
    .hashFunction = BoolHash};
