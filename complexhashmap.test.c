#include <standardloop/logger.h>
#include <standardloop/testing.h>
#include <standardloop/util.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "./collections.h"

static void testComplexHashMapRemove()
{
    ComplexHashMap *map = ComplexHashMapInitDefault();
    TestCaseVerify(true,
                   "ensure ComplexHashMapInitDefault returns a non null value",
                   map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ItemValueStringOperations);
    ComplexHashMapInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(ComplexHashMapGet(map, key)->value, "value") == 0);
    TestCaseVerify(true, "ensure maps size is 1", ComplexHashMapSize(map) == 1);

    ComplexHashMapRemove(map, key);
    TestCaseVerify(true, "ensure ComplexHashMapRemove removed the entry",
                   ComplexHashMapGet(map, key) == NULL);
    TestCaseVerify(true, "ensure maps size is 0", ComplexHashMapSize(map) == 0);

    ItemFree(key);
    ComplexHashMapFree(map);
}

[[maybe_unused]] static void testTODO()
{
    ComplexHashMap *map = ComplexHashMapInitDefault();
    TestCaseVerify(true, "", map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ItemValueStringOperations);
    ComplexHashMapInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(ComplexHashMapGet(map, key)->value, "value") == 0);

    // this is getting crazy

    List *list = ListInitDefault();
    ListAddFirst(list,
                 ItemInit(StringInit("listvalue1"), &SL_COLLECTIONS_TYPE_STRING,
                          &ItemValueStringOperations));
    ListAddFirst(list,
                 ItemInit(StringInit("listvalue2"), &SL_COLLECTIONS_TYPE_STRING,
                          &ItemValueStringOperations));

    Item *list_key =
        ItemInit(list, &SL_COLLECTIONS_TYPE_LIST, &ItemValueListOperations);
    ComplexHashMapInsert(map, list_key,
                         ItemInit(StringInit("value_where_list_is_key"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));

    TestCaseVerify(true, "check if inserted item is there with list key",
                   strcmp(ComplexHashMapGet(map, list_key)->value,
                          "value_where_list_is_key") == 0);

    // complexhashmap as key now
    ComplexHashMap *map_will_be_key = ComplexHashMapInitDefault();
    ComplexHashMapInsert(
        map_will_be_key,
        ItemInit(StringInit("key_here"), &SL_COLLECTIONS_TYPE_STRING,
                 &ItemValueStringOperations),
        ItemInit(StringInit("value_key"), &SL_COLLECTIONS_TYPE_STRING,
                 &ItemValueStringOperations));

    Item *map_key =
        ItemInit(map_will_be_key, &SL_COLLECTIONS_TYPE_COMPLEX_HASHMAP,
                 &ItemValueComplexHashMapOperations);

    ComplexHashMapInsert(map, map_key,
                         ItemInit(StringInit("value_where_key_is_cmap"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));

    //     ComplexHashMapPrint(map);
    //     printf("\n");
    //     fflush(stdout);
    ComplexHashMapFree(map);
}

extern void TestComplexHashMap()
{
    // ---
    testComplexHashMapRemove();
}
