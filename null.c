#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/util.h>

#include "./collections.h"

const char SL_COLLECTIONS_TYPE_NULL = 0;

extern void NullPrint(void *v)
{
    (void)v;
    printf("null");
}

extern void *NullDuplicate(void *v)
{
    (void)v; // should be NULL
    return NULL;
}

extern char *NullToString(void *v)
{
    (void)v; // should be NULL
    return StringInit("null");
}

extern u_int32_t NullHash(void *n)
{
    (void)n;
    return 0;
}

extern bool NullEquivalence(void *n1, void *n2)
{
    return n1 == NULL && n2 == NULL;
}

extern void *NullInit()
{
    return NULL;
}

ItemValueOperations ITEM_VALUE_NULL_DEFAULT_OPERATIONS = {
    .freeFunction = NULL,
    .printFunction = NullPrint,
    .toStringFunction = NullToString,
    .duplicateFunction = NullDuplicate,
    .equivalenceFunction = NullEquivalence,
    .hashFunction = NullHash};
