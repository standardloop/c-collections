#include <standardloop/logger.h>
#include <standardloop/testing.h>
#include <standardloop/util.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "./collections.h"

static void testHashMapRemove()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "ensure HashMapInitDefault returns a non null value",
                   map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ItemValueStringOperations);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(HashMapComplexGet(map, key)->value, "value") == 0);
    TestCaseVerify(true, "ensure maps size is 1", HashMapSize(map) == 1);

    HashMapComplexRemove(map, key);
    TestCaseVerify(true, "ensure HashMapRemove removed the entry",
                   HashMapComplexGet(map, key) == NULL);
    TestCaseVerify(true, "ensure maps size is 0", HashMapSize(map) == 0);

    ItemFree(key);
    HashMapFree(map);
}

[[maybe_unused]] static void testTODO()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "", map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ItemValueStringOperations);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(HashMapComplexGet(map, key)->value, "value") == 0);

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
    HashMapComplexInsert(map, list_key,
                         ItemInit(StringInit("value_where_list_is_key"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));

    TestCaseVerify(true, "check if inserted item is there with list key",
                   strcmp(HashMapComplexGet(map, list_key)->value,
                          "value_where_list_is_key") == 0);

    // complexhashmap as key now
    HashMap *map_will_be_key = HashMapInitDefault();
    HashMapComplexInsert(
        map_will_be_key,
        ItemInit(StringInit("key_here"), &SL_COLLECTIONS_TYPE_STRING,
                 &ItemValueStringOperations),
        ItemInit(StringInit("value_key"), &SL_COLLECTIONS_TYPE_STRING,
                 &ItemValueStringOperations));

    Item *map_key = ItemInit(map_will_be_key, &SL_COLLECTIONS_TYPE_HASHMAP,
                             &ItemValueHashMapOperations);

    HashMapComplexInsert(map, map_key,
                         ItemInit(StringInit("value_where_key_is_cmap"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ItemValueStringOperations));

    HashMapPrint(map);
    printf("\n");
    fflush(stdout);
    HashMapFree(map);
}

extern void TestHashMap()
{
    testHashMapRemove();
    // ---
    testTODO();
}
