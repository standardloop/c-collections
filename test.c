#include <_string.h>
#include <assert.h>
#include <standardloop/testing.h>
#include <standardloop/util.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "./collections.h"

[[maybe_unused]] static void testToString()
{
    //     HashMap *map = HashMapInitDefault();
    //     HashMapInsert(map, HashMapItemInit(StringInit("key"),
    //                                        ItemInit(StringInit("value"),
    //                                                 &SL_COLLECTIONS_TYPE_STRING,
    //                                                 &ITEM_VALUE_STRING_DEFAULT_OPERATIONS)));
    //
    //     List *list = ListInitDefault();
    //     ListAddFirst(list, ItemInit(map, &SL_COLLECTIONS_TYPE_HASHMAP,
    //                                 &ITEM_VALUE_HASHMAP_DEFAULT_OPERATIONS));
    //
    //     char *test_string = ListToString(list);
    //     TestCaseVerify(true, "check a complex structure to string",
    //                    strcmp(test_string, "[{\"key\":\"value\"}]") == 0);
    //     ListFree(list);
    //     free(test_string);
}

int main(void)
{
    TestingInit();

    TestItem();
    TestList();
    TestHashMap();
    TestLinkedList();
    TestStack();
    TestQueue();
    testToString();

    TestingTearDown();
    sleep(1);
    return EXIT_SUCCESS;
}
