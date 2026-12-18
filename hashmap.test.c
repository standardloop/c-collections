#include <assert.h>
#include <standardloop/logger.h>
#include <standardloop/testing.h>
#include <standardloop/util.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/_types/_u_int8_t.h>
#include <unistd.h>

#include "./collections.h"

#define QUICK_INSERT(key, val)                                           \
    HashMapInsert(map, key,                                              \
                  ItemInit(StringInit(val), &SL_COLLECTIONS_TYPE_STRING, \
                           &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));

#define ASSERT_VALUE(key, expected_val)                               \
    TestCaseVerify(true, "ensure value for a key is correct",         \
                   map != NULL && strcmp(HashMapGet(map, key)->value, \
                                         expected_val) == 0);

static void testHashMapInitDefault()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "Ensure HashMapInitDefault returns non null",
                   map != NULL);
    TestCaseVerify(true, "Ensure map->entries is non null",
                   map->entries != NULL);
    TestCaseVerify(true, "Ensure map->size is zero", HashMapSize(map) == 0);
    TestCaseVerify(true, "Ensure map->is_complex is false",
                   map->is_complex == false);
    HashMapFree(map);
}

static void testHashMapComplexInitDefault()
{
    HashMap *map = HashMapComplexInitDefault();
    TestCaseVerify(true, "Ensure HashMapComplexInitDefault returns non null",
                   map != NULL);
    TestCaseVerify(true, "Ensure map->entries is non null",
                   map->entries != NULL);
    TestCaseVerify(true, "Ensure map->size is zero", HashMapSize(map) == 0);
    TestCaseVerify(true, "Ensure map->is_complex is true",
                   map->is_complex == true);
    HashMapFree(map);
}

static void testHashMapInsert()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "Ensure HashMapInitDefault returns non null",
                   map != NULL);

    HashMapInsert(map, "key",
                  ItemInit(StringInit("value"), &SL_COLLECTIONS_TYPE_STRING,
                           &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true,
                   "Ensure after HashMapInsert the map size has increased",
                   HashMapSize(map) == 1);

    HashMapFree(map);
}

static void testHashMapGet()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "Ensure HashMapInitDefault returns non null",
                   map != NULL);

    HashMapInsert(map, "key",
                  ItemInit(StringInit("value"), &SL_COLLECTIONS_TYPE_STRING,
                           &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true,
                   "Ensure after HashMapInsert the map size has increased",
                   map->size == 1);

    Item *item = HashMapGet(map, "key");
    TestCaseVerify(true, "Ensure HashMapGet returns a non null Item",
                   item != NULL);
    TestCaseVerify(true, "Ensure the Item has the correct value",
                   strcmp("value", ItemGetValue(item)) == 0);

    HashMapFree(map);
}

static void testHashMapRemove()
{
    HashMap *map = HashMapInitDefault();
    TestCaseVerify(true, "Ensure HashMapInitDefault returns non null",
                   map != NULL);

    HashMapInsert(map, "key",
                  ItemInit(StringInit("value"), &SL_COLLECTIONS_TYPE_STRING,
                           &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true,
                   "Ensure after HashMapInsert the map size has increased",
                   HashMapSize(map) == 1);

    Item *item = HashMapGet(map, "key");
    TestCaseVerify(true, "Ensure HashMapGet returns a non null Item",
                   item != NULL);
    TestCaseVerify(true, "Ensure the Item has the correct value",
                   strcmp("value", ItemGetValue(item)) == 0);

    HashMapRemove(map, "key");
    TestCaseVerify(true,
                   "Ensure after HashMapRemove the map size has decreased",
                   HashMapSize(map) == 0);
    TestCaseVerify(true, "Ensure HashMapGet returns NULL",
                   HashMapGet(map, "key") == NULL);

    HashMapFree(map);
}

static void testHashMapComplexInsert()
{
    HashMap *map = HashMapComplexInitDefault();
    TestCaseVerify(true,
                   "ensure HashMapComplexInitDefault returns a non null value",
                   map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true, "ensure maps size is 1", HashMapSize(map) == 1);

    ItemFree(key);
    HashMapFree(map);
}

static void testHashMapComplexGet()
{
    HashMap *map = HashMapComplexInitDefault();
    TestCaseVerify(true,
                   "ensure HashMapComplexInitDefault returns a non null value",
                   map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true, "ensure maps size is 1", HashMapSize(map) == 1);
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(ItemGetValue(HashMapComplexGet(map, key)), "value") ==
                       0);

    ItemFree(key);
    HashMapFree(map);
}

static void testHashMapComplexRemove()
{
    HashMap *map = HashMapComplexInitDefault();
    TestCaseVerify(true,
                   "ensure HashMapComplexInitDefault returns a non null value",
                   map != NULL);

    Item *key = ItemInit(StringInit("key"), &SL_COLLECTIONS_TYPE_STRING,
                         &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(ItemGetValue(HashMapComplexGet(map, key)), "value") ==
                       0);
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
                         &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    HashMapComplexInsert(map, key,
                         ItemInit(StringInit("value"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    TestCaseVerify(true, "check if inserted item is there",
                   strcmp(HashMapComplexGet(map, key)->value, "value") == 0);

    // this is getting crazy

    List *list = ListInitDefault();
    ListAddFirst(list,
                 ItemInit(StringInit("listvalue1"), &SL_COLLECTIONS_TYPE_STRING,
                          &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));
    ListAddFirst(list,
                 ItemInit(StringInit("listvalue2"), &SL_COLLECTIONS_TYPE_STRING,
                          &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));

    Item *list_key = ItemInit(list, &SL_COLLECTIONS_TYPE_LIST,
                              &ITEM_VALUE_LIST_DEFAULT_OPERATIONS);
    HashMapComplexInsert(map, list_key,
                         ItemInit(StringInit("value_where_list_is_key"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));

    TestCaseVerify(true, "check if inserted item is there with list key",
                   strcmp(HashMapComplexGet(map, list_key)->value,
                          "value_where_list_is_key") == 0);

    // complexhashmap as key now
    HashMap *map_will_be_key = HashMapInitDefault();
    HashMapComplexInsert(
        map_will_be_key,
        ItemInit(StringInit("key_here"), &SL_COLLECTIONS_TYPE_STRING,
                 &ITEM_VALUE_STRING_DEFAULT_OPERATIONS),
        ItemInit(StringInit("value_key"), &SL_COLLECTIONS_TYPE_STRING,
                 &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));

    Item *map_key = ItemInit(map_will_be_key, &SL_COLLECTIONS_TYPE_HASHMAP,
                             &ITEM_VALUE_HASHMAP_DEFAULT_OPERATIONS);

    HashMapComplexInsert(map, map_key,
                         ItemInit(StringInit("value_where_key_is_cmap"),
                                  &SL_COLLECTIONS_TYPE_STRING,
                                  &ITEM_VALUE_STRING_DEFAULT_OPERATIONS));

    HashMapPrint(map);
    printf("\n");
    fflush(stdout);
    HashMapFree(map);
}

static u_int32_t collisionHashFunction(void *str);

static u_int32_t collisionHashFunction(void *str)
{
    if (str == NULL)
    {
        return 0;
    }
    return 0;
}

static void testCollisionsHashMap()
{
    HashMap *map = HashMapInit(1, 2, collisionHashFunction);
    TestCaseVerify(true, "Ensure HashMapInit returns non null", map != NULL);

    TestCaseVerify(
        true, "ensure collision hash function always returns 0",
        collisionHashFunction("key0") == 0 &&
            collisionHashFunction("key1") == 0 &&
            collisionHashFunction("asdasdfasd") == 0 &&
            collisionHashFunction("YWZ0ZXJiZW5lYXRodG9jaGFyYWN0ZXJsYXlhbG1vc3Rm"
                                  "ZWVsYXR0ZW1wdHByZXNlbnQ") == 0);

    //  for (u_int16_t i = 0; i < 65535; i++) passed, but takes a while hehe
    for (u_int8_t i = 0; i < 255; i++)
    {
        int len = snprintf(NULL, 0, "key%d", i);
        char *key = malloc(len + 1);
        if (key == NULL)
        {
            exit(1);
        }
        snprintf(key, len + 1, "key%d", i);

        int len_val = snprintf(NULL, 0, "value%d", i);
        char *value = malloc(len_val + 1);
        if (value == NULL)
        {
            exit(1);
        }
        snprintf(value, len + 1, "value%d", i);

        QUICK_INSERT(key, value);
        ASSERT_VALUE(key, value);

        free(key);
        free(value);
    }

    HashMapFree(map);
}

extern void TestHashMap()
{
    TestHashMapStatic();

    // normal (string keys only)
    testHashMapInitDefault();
    testHashMapInsert();
    testHashMapGet();
    testHashMapRemove();

    // custom hashfunction to force collisions
    testCollisionsHashMap();

    // complex
    testHashMapComplexInitDefault();
    testHashMapComplexInsert();
    testHashMapComplexGet();
    testHashMapComplexRemove();

    // ---
    // testTODO();
}
