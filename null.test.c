#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/testing.h>

#include "./collections.h"

static void testNullPrint() {}

static void testNullDuplicate() {}

static void testNullToString()
{
    TestCaseVerify(true, "Ensure NullToString returns null as a string",
                   strcmp(NullToString(NULL), "null") == 0);
}

static void testNullHash() {}

static void testNullEquivalence() {}

static void testNullInit()
{
    TestCaseVerify(true, "Ensure NullInit returns NULL", NullInit() == NULL);
}

extern void TestNull()
{
    testNullPrint();
    testNullDuplicate();
    testNullToString();
    testNullHash();
    testNullEquivalence();
    testNullInit();
}
