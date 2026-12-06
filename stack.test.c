#include <standardloop/testing.h>
#include <standardloop/util.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/_types/_u_int32_t.h>
#include <unistd.h>

#include "./collections.h"

static void testStackSimple()
{
    Stack *s = StackInitDefault();
    TestCaseVerify(true, "ensure StackInit returns a non NULL ptr", s != NULL);
    TestCaseVerify(true, "ensure the stacks underlying list is not NULL",
                   s->list != NULL);
    TestCaseVerify(true, "ensure the stacks top is initialized to -1",
                   s->top == -1);

    // ---
    StackPush(s, ItemInit(StringInit("test"), &SL_COLLECTIONS_TYPE_STRING,
                          &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true, "ensure the stack size is correct after pushing",
                   StackSize(s) == 1);

    TestCaseVerify(true, "ensure peek works",
                   strcmp(StackPeek(s)->value, "test") == 0);

    u_int32_t size_before_pop = StackSize(s);
    Item *top = StackPop(s);
    TestCaseVerify(true, "ensure pop works", strcmp(top->value, "test") == 0);
    TestCaseVerify(true, "ensure size is correct after pop",
                   StackSize(s) == (size_before_pop - 1));

    ItemFree(top);
    StackFree(s);
}

static void testStackToString() {}

static void testStackPop() {}

static void testStackPeek() {}

static void testStackDuplicate() {}

extern void TestStack()
{
    testStackSimple();
    testStackToString();
    testStackPop();
    testStackPeek();
    testStackDuplicate();
}
