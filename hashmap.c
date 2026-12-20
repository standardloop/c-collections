#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/logger.h>
#include <standardloop/util.h>

#define DEFAULT_MAP_SIZE 16
#define DEFAULT_MAP_RESIZE_MULTIPLE 2

#include "./collections.h"

typedef struct hashMapItem
{
    /** The key for a hashed value. */
    Item *key;
    /** the item hashed to the key. */
    Item *value;
    /** If a collision occurs, the next field - linked list for collisions. */
    struct hashMapItem *next;
} HashMapItem;

static HashMapItem *hashMapItemInit(Item *key, Item *item);
static void hashMapItemFree(HashMapItem *hashmap_item, bool deep);
static HashMapItem **hashMapEntriesInit(u_int32_t capacity);
static HashMapItem *hashMapItemDuplicate(HashMapItem *hashmap_item);

static inline bool isHashMapFull(HashMap *map);

static void hashMapFreeEntryList(HashMapItem *, bool);
static void hashMapFreeEntries(HashMapItem **, u_int32_t, bool, bool);
static void hashMapPrintEntry(HashMapItem *);

static bool hashMapEntriesInsert(HashMapItem **, u_int32_t, HashMapItem *);

static void hashMapResize(HashMap *map);

static HashMapItem *hashMapGetHashMapItem(HashMap *map, Item *key);

static void hashMapItemPrint(HashMapItem *hashmap_item);

static u_int32_t defaultHashFunction(void *str);

// Jenkins's one_at_a_time
static u_int32_t defaultHashFunction(void *str)
{
    if (str == NULL)
    {
        return 0;
    }
    char *key = (char *)str;
    u_int32_t len = strlen(key);
    u_int32_t hash = 0;

    for (u_int32_t i = 0; i < len; ++i)
    {
        hash += key[i];
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash;
}

static void hashMapItemPrint(HashMapItem *hashmap_item)
{
    if (hashmap_item != NULL && hashmap_item->value != NULL)
    {
        ItemPrint(hashmap_item->value);
    }
}

static void hashMapPrintEntry(HashMapItem *entry)
{
    if (entry == NULL || entry->value == NULL || entry->key == NULL)
    {
        errno = EINVAL;
        return;
    }
    HashMapItem *iterator = entry;
    while (iterator != NULL)
    {
        if (iterator->key != NULL && iterator->value != NULL)
        {
            // printf("\"%s\": ", iterator->key);
            ItemPrint(iterator->key);
            printf(": ");
            hashMapItemPrint(iterator);
        }
        iterator = iterator->next;
        if (iterator != NULL)
        {
            printf(", ");
        }
    }
}

static HashMapItem *hashMapItemInit(Item *key, Item *value)
{
    if (key == NULL || value == NULL)
    {
        return NULL;
    }
    HashMapItem *hashmap_item = malloc(sizeof(HashMapItem));
    if (hashmap_item == NULL)
    {
        errno = ENOMEM;
        return NULL;
    }
    hashmap_item->key = key;
    hashmap_item->value = value;
    hashmap_item->next = NULL;
    return hashmap_item;
}

static void hashMapItemFree(HashMapItem *hashmap_item, bool deep)
{
    if (hashmap_item != NULL)
    {
        if (deep)
        {
            ItemFree(hashmap_item->key);
            ItemFree(hashmap_item->value);
        }
        free(hashmap_item);
    }
}

static HashMapItem *hashMapItemDuplicate(HashMapItem *hashmap_item)
{
    if (hashmap_item == NULL)
    {
        return NULL;
    }

    // create the head first
    HashMapItem *dupe = hashMapItemInit(ItemDuplicate(hashmap_item->key),
                                        ItemDuplicate(hashmap_item->value));

    HashMapItem *dupe_itr = dupe;

    HashMapItem *item_itr = hashmap_item->next;
    while (item_itr != NULL)
    {
        HashMapItem *collision_dupe = hashMapItemInit(
            ItemDuplicate(item_itr->key), ItemDuplicate(item_itr->value));
        dupe_itr->next = collision_dupe;

        dupe_itr = dupe_itr->next;
        item_itr = item_itr->next;
    }
    return dupe;
}

static HashMapItem **hashMapEntriesInit(u_int32_t capacity)
{
    HashMapItem **entries = malloc(sizeof(HashMapItem *) * capacity);
    if (entries == NULL)
    {
        return NULL;
    }

    for (u_int32_t i = 0; i < capacity; i++)
    {
        entries[i] = NULL;
    }

    return entries;
}

extern HashMap *HashMapInit(u_int32_t initial_capacity,
                            u_int8_t resize_multiple,
                            ItemValueHashFunction *hashFunction)
{
    HashMap *map = HashMapComplexInit(initial_capacity, resize_multiple);

    ItemValueOperations *key_operations = malloc(sizeof(ItemValueOperations));

    key_operations->duplicateFunction = StringDuplicate;

    key_operations->freeFunction = free;
    key_operations->printFunction = StringPrint,
    key_operations->toStringFunction = StringToString;
    key_operations->duplicateFunction = StringDuplicate,
    key_operations->equivalenceFunction = StringEquivalence;
    key_operations->hashFunction = hashFunction;

    map->key_operations = key_operations;
    map->is_complex = false;
    return map;
}

extern HashMap *HashMapInitDefault()
{
    return HashMapInit(DEFAULT_MAP_SIZE, DEFAULT_MAP_RESIZE_MULTIPLE,
                       &defaultHashFunction);
}

extern void HashMapInsert(HashMap *map, char *key, Item *value)
{
    if (IsHashMapComplex(map))
    {
        // FIXME, errno here
        Log(ERROR, "HashMapInsert only works with non complex hashmaps");
        return;
    }
    Item *key_item = ItemInit(StringInit(key), &SL_COLLECTIONS_TYPE_STRING,
                              map->key_operations);
    HashMapComplexInsert(map, key_item, value);
    ItemFree(key_item);
}

// this function is a bit silly right now
// a lot of allocations just for a lookup
// in the future, we can just hash the key and check the map to see
// if there are collisions, we will have to get fancy, but if none it is simple
extern Item *HashMapGet(HashMap *map, char *key)
{
    if (IsHashMapComplex(map))
    {
        // FIXME, errno here
        return NULL;
    }
    Item *temp_key_item = ItemInit(StringInit(key), &SL_COLLECTIONS_TYPE_STRING,
                                   map->key_operations);

    Item *return_val = HashMapComplexGet(map, temp_key_item);
    ItemFree(temp_key_item);
    return return_val;
}

extern void *HashMapGetValueDirect(HashMap *map, char *key)
{
    return ItemGetValue(HashMapGet(map, key));
}

// this function is a bit silly right now
// a lot of allocations just for a remove
// in the future, we can just hash the key and check the map to see
// if there are collisions, we will have to get fancy, but if none it is
// simple
extern void HashMapRemove(HashMap *map, char *key)
{
    if (IsHashMapComplex(map))
    {
        // FIXME, errno here
        return;
    }
    Item *temp_key_item = ItemInit(StringInit(key), &SL_COLLECTIONS_TYPE_STRING,
                                   map->key_operations);

    HashMapComplexRemove(map, temp_key_item);
    ItemFree(temp_key_item);
}

extern HashMap *HashMapComplexInit(u_int32_t initial_capacity,
                                   u_int8_t resize_multiple)
{
    if (initial_capacity == 0)
    {
        errno = EINVAL;
        return NULL;
    }
    if (resize_multiple == 0 || resize_multiple == 1)
    {
        errno = EINVAL;
        return NULL;
    }
    HashMap *map = malloc(sizeof(HashMap));
    if (map == NULL)
    {
        errno = ENOMEM;
        return NULL;
    }
    map->resize_multiple = resize_multiple;
    map->size = 0;
    map->collision_count = 0;
    map->capacity = initial_capacity;
    map->is_complex = true;
    map->key_operations = NULL;
    map->entries = hashMapEntriesInit(initial_capacity);

    if (map->entries == NULL)
    {
        HashMapFree(map);
        return NULL;
    }

    return map;
}

extern HashMap *HashMapComplexInitDefault(void)
{
    return HashMapComplexInit(DEFAULT_MAP_SIZE, DEFAULT_MAP_RESIZE_MULTIPLE);
}

static inline bool isHashMapFull(HashMap *map)
{
    return map->capacity == map->size;
}

static bool hashMapEntriesInsert(HashMapItem **entries, u_int32_t index,
                                 HashMapItem *entry)
{
    // FIXME: may have to use enum for return values
    // collision, no collision, or error
    if (entries == NULL || entry == NULL || entry->key == NULL)
    {
        errno = EINVAL;
        return false;
    }
    // printf("[JOSH]: %s\n", entry->key);
    // fflush(stdout);
    HashMapItem *collision = entries[index];
    if (collision == NULL)
    {
        entry->next = NULL;
        entries[index] = entry;
        return false;
    }
    // printf("%s -> %s\n", collision->key, entry->key);

    // If duplicate key, update (in future could maybe make this a feature
    // flag for the init function)

    // why do we have this outside the loop and inside the loop?
    if (collision->key != NULL)
    {
        if (ItemEquivalence(collision->key, entry->key))
        {
            entry->next = collision->next;
            collision->next = NULL;
            hashMapItemFree(collision, true);
            entries[index] = entry;
            return true;
        }
    }
    HashMapItem *iterator_prev = collision;
    HashMapItem *iterator = collision->next;
    while (iterator != NULL)
    {
        if (iterator->key != NULL && entry->key != NULL)
        {
            if (ItemEquivalence(iterator->key, entry->key))
            {
                entry->next = collision->next;
                collision->next = NULL;
                hashMapItemFree(collision, true);
                entries[index] = entry;
                return true;
            }
        }
        iterator_prev = iterator;
        iterator = iterator->next;
    }
    entry->next = NULL;
    iterator_prev->next = entry;
    return true;
}

static void hashMapFreeEntries(HashMapItem **entries, u_int32_t size, bool deep,
                               bool entry_values)
{
    if (entries != NULL)
    {
        if (deep)
        {
            for (u_int32_t i = 0; i < size; i++)
            {
                if (entries[i] != NULL)
                {
                    hashMapFreeEntryList(entries[i], entry_values);
                    entries[i] = NULL;
                }
            }
        }
        free(entries);
    }
}

static void hashMapFreeEntryList(HashMapItem *entry, bool deep)
{
    if (entry == NULL)
    {
        errno = EINVAL;
        return;
    }
    HashMapItem *temp = NULL;
    while (entry != NULL)
    {
        temp = entry;
        entry = entry->next;
        if (temp != NULL)
        {
            hashMapItemFree(temp, deep);
        }
    }
}

static void hashMapResize(HashMap *map)
{
    // printf("hashMapResize\n");
    // fflush(stdout);
    if (map == NULL)
    {
        errno = EINVAL;
        return;
    }

    u_int32_t new_capacity = map->capacity * DEFAULT_MAP_RESIZE_MULTIPLE;
    u_int32_t new_size = 0;
    u_int32_t new_collision_count = 0;

    HashMapItem **new_entries = hashMapEntriesInit(new_capacity);

    if (new_entries == NULL)
    {
        return;
    }

    for (u_int32_t i = 0; i < map->capacity; i++)
    {
        HashMapItem *entry = map->entries[i];
        HashMapItem *iterator = entry;

        while (iterator != NULL)
        {
            HashMapItem *new_entry =
                hashMapItemInit(iterator->key, iterator->value);

            u_int32_t new_index = ItemHash(iterator->key) % new_capacity;

            bool collision =
                hashMapEntriesInsert(new_entries, new_index, new_entry);
            if (!collision)
            {
                new_size++;
            }
            else
            {
                new_collision_count++;
            }
            HashMapItem *temp = iterator;
            iterator = iterator->next;
            hashMapItemFree(temp, false);
        }
    }
    hashMapFreeEntries(map->entries, map->capacity, false, false);

    map->size = new_size;
    map->collision_count = new_collision_count;
    map->capacity = new_capacity;
    map->entries = new_entries;
}

extern void HashMapComplexInsert(HashMap *map, Item *key, Item *value)
{
    if (map == NULL || key == NULL || value == NULL)
    {
        errno = EINVAL;
        return;
    }
    if (isHashMapFull(map))
    {
        hashMapResize(map);
    }

    u_int32_t index = ItemHash(key) % map->capacity;
    // printf("[JOSH]: %lu\n", (unsigned long)index);
    assert(index < map->capacity); // TODO

    // we will make a duplicate of the key
    Item *key_duplicate = ItemDuplicate(key);
    if (key_duplicate == NULL)
    {
        Log(ERROR, "key_duplicate is NULL");
        return;
    }
    u_int32_t index_duplicate = ItemHash(key_duplicate) % map->capacity;

    assert(index == index_duplicate);

    bool collision = hashMapEntriesInsert(
        map->entries, index, hashMapItemInit(key_duplicate, value));
    if (collision)
    {
        map->collision_count++;
    }
    else
    {
        map->size++;
    }
}

static HashMapItem *hashMapGetHashMapItem(HashMap *map, Item *key)
{
    if (map == NULL || key == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    // printf("%s %d\n", key, (int)map->capacity);
    u_int32_t index = ItemHash(key) % map->capacity;
    // printf("%d\n", (int)index);
    HashMapItem *entry = map->entries[index];
    if (entry == NULL)
    {
        return NULL;
    }
    else if (entry->next ==
             NULL) // no collisions to check this must be the correct value
    {
        return entry;
    }
    HashMapItem *iterator = entry; // todo, learn why I cant do entry->next here
    while (iterator != NULL)
    {
        if (ItemEquivalence(iterator->key,
                            key)) // since we have collisions, we need to
                                  // check if it is exactly the same key
        {
            return iterator;
        }
        iterator = iterator->next;
    }
    return NULL;
}

extern Item *HashMapComplexGet(HashMap *map, Item *key)
{
    if (map == NULL || key == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    HashMapItem *hashmap_item = hashMapGetHashMapItem(map, key);
    if (hashmap_item ==
        NULL) // || hashmap_item->value == NULL) // think about this more
    {
        return NULL;
    }
    return hashmap_item->value;
}

extern bool IsHashMapComplex(HashMap *map)
{
    return map != NULL && map->is_complex == true;
}

extern void *HashMapDuplicate(void *map)
{
    if (map == NULL)
    {
        return NULL;
    }

    HashMap *map_ptr = ((HashMap *)map);

    HashMap *dupe = NULL;
    if (IsHashMapComplex(map_ptr))
    {
        dupe = HashMapComplexInit(map_ptr->capacity, map_ptr->resize_multiple);
    }
    else
    {
        dupe = HashMapInit(map_ptr->capacity, map_ptr->resize_multiple,
                           map_ptr->key_operations->hashFunction);
    }

    dupe->size = map_ptr->size;
    dupe->collision_count = map_ptr->collision_count;

    for (u_int64_t i = 0; i < map_ptr->capacity; i++)
    {
        dupe->entries[i] = hashMapItemDuplicate(map_ptr->entries[i]);
    }
    return dupe;
}

extern void HashMapPrint(void *map)
{
    if (map == NULL)
    {
        errno = EINVAL;
        return;
    }
    HashMap *map_ptr = (HashMap *)map;
    printf("{");
    u_int32_t entry_count = 0;
    for (u_int32_t i = 0; i < map_ptr->capacity; i++)
    {
        HashMapItem *entry = map_ptr->entries[i];
        if (entry != NULL)
        {
            hashMapPrintEntry(entry);
            if (entry_count < map_ptr->size - 1)
            {
                printf(", ");
            }
            entry_count++;
        }
    }
    printf("}");
}

extern char *HashMapToString(void *map)
{
    if (map == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    size_t obj_as_string_size = 3; // "{}\0"
    char *obj_as_string = malloc(sizeof(char) * obj_as_string_size);
    if (obj_as_string == NULL)
    {
        return NULL;
    }
    obj_as_string[0] = CURLY_OPEN_CHAR;
    obj_as_string[1] = NULL_CHAR;

    size_t chars_written = 2 - 1;

    u_int64_t entry_count = 0;
    for (u_int64_t i = 0; i < ((HashMap *)map)->capacity; i++)
    {
        HashMapItem *map_entry = ((HashMap *)map)->entries[i];
        bool needs_comma = false;

        while (map_entry != NULL)
        {
            char *entry_key = ItemToString(map_entry->key);
            size_t duplicated_key_size = strlen(entry_key);
            char *duplicated_key =
                StringInit(entry_key); // or PutQuotesAroundString?

            // duplicated_key_size += 2;

            char *entry_value = ItemToString(map_entry->value);
            size_t entry_value_len = strlen(entry_value);
            if ((map_entry->next == NULL &&
                 entry_count < ((HashMap *)map)->size - 1) ||
                map_entry->next != NULL)
            {
                needs_comma = true;
            }

            obj_as_string_size += duplicated_key_size;
            obj_as_string_size++; // ':'
            obj_as_string_size += entry_value_len;
            obj_as_string_size += needs_comma;

            obj_as_string = realloc(obj_as_string, obj_as_string_size);

            CopyStringCanary(obj_as_string, duplicated_key, chars_written);
            chars_written += duplicated_key_size;
            CopyStringCanary(obj_as_string, ":", chars_written);
            chars_written++;
            CopyStringCanary(obj_as_string, entry_value, chars_written);
            chars_written += entry_value_len;
            if (needs_comma)
            {
                CopyStringCanary(obj_as_string, ",", chars_written);
                chars_written++;
            }
            free(duplicated_key);
            free(entry_value);
            if (map_entry->next == NULL)
            {
                entry_count++;
            }
            needs_comma = false;
            map_entry = map_entry->next;
        }
    }

    obj_as_string[obj_as_string_size - 2] = CURLY_CLOSE_CHAR;
    obj_as_string[obj_as_string_size - 1] = NULL_CHAR;
    return obj_as_string;
}

extern u_int32_t HashMapSize(HashMap *map)
{
    if (map != NULL)
    {
        return map->size;
    }
    return 0;
}

extern u_int64_t HashMapTotalEntriesCount(HashMap *map)
{
    if (map != NULL)
    {
        return map->size + map->collision_count;
    }
    return 0;
}

extern void HashMapFree(void *map)
{
    if (map != NULL)
    {
        HashMap *map_ptr = (HashMap *)map;
        if (map_ptr->entries != NULL)
        {
            hashMapFreeEntries(map_ptr->entries, map_ptr->capacity, true, true);
            map_ptr->entries = NULL;
        }
        if (map_ptr->key_operations != NULL)
        {
            free(map_ptr->key_operations);
        }
        free(map);
    }
}

static bool complexHashMapItemEquivalence(HashMapItem *hmi1, HashMapItem *hmi2);

static bool complexHashMapItemEquivalence(HashMapItem *hmi1, HashMapItem *hmi2)
{
    // XNOR pointers
    if (hmi1 == NULL && hmi2 == NULL)
    {
        return true;
    }
    else if (hmi1 == NULL || hmi2 == NULL)
    {
        return false;
    }

    HashMapItem *hmi1_itr = hmi1;
    HashMapItem *hmi2_itr = hmi2;
    while (hmi1_itr != NULL && hmi2_itr != NULL)
    {
        if (!ItemEquivalence(hmi1_itr->key, hmi2_itr->key) ||
            !ItemEquivalence(hmi1_itr->value, hmi2_itr->value))
        {
            return false;
        }
        // XNOR pointers->next
        if (hmi1_itr->next == NULL && hmi2_itr->next == NULL)
        {
            return true;
        }
        else if (hmi1_itr->next == NULL || hmi2_itr->next == NULL)
        {
            return false;
        }
        // XNOR end
        hmi1_itr = hmi1_itr->next;
        hmi2_itr = hmi2_itr->next;
    }
    return true;
}

extern bool HashMapEquivalence(void *map1, void *map2)
{
    // XNOR pointers
    if (map1 == NULL && map2 == NULL)
    {
        return true;
    }
    else if (map1 == NULL || map2 == NULL)
    {
        return false;
    }
    // XNOR end

    HashMap *map1_ptr = (HashMap *)(map1);
    HashMap *map2_ptr = (HashMap *)(map2);

    if (map1_ptr->capacity != map2_ptr->capacity ||
        map1_ptr->collision_count != map2_ptr->collision_count ||
        map1_ptr->resize_multiple != map2_ptr->resize_multiple ||
        map1_ptr->size != map2_ptr->size)
    {
        return false;
    }
    // XNOR entries
    if (map1_ptr->entries == NULL && map2_ptr->entries == NULL)
    {
        return true;
    }
    else if (map1_ptr->entries == NULL || map2_ptr->entries == NULL)
    {
        return false;
    }
    // XNOR end

    // map1_ptr->capacity and map2_ptr->capacity are same
    for (u_int32_t i = 0; i < map1_ptr->capacity; i++)
    {
        if (!complexHashMapItemEquivalence(map1_ptr->entries[i],
                                           map2_ptr->entries[i]))
        {
            return false;
        }
    }
    return true;
}

extern u_int32_t HashMapHash(void *map)
{
    if (map == NULL)
    {
        return 0;
    }
    return 1;
}

extern void HashMapComplexRemove(HashMap *map, Item *key)
{
    if (map == NULL || (key == NULL))
    {
        errno = EINVAL;
        return;
    }
    u_int32_t index = ItemHash(key) % map->capacity;

    HashMapItem *entry = map->entries[index];
    if (entry == NULL)
    {
        return;
    }
    if (entry->next == NULL)
    {
        hashMapItemFree(entry, true);
        map->entries[index] = NULL;
        map->size--;
        return;
    }
    if (ItemEquivalence(key, entry->key))
    {
        HashMapItem *temp = entry;
        map->entries[index] = entry->next;
        entry->next = NULL;
        hashMapItemFree(temp, true);
        map->collision_count--;
        return;
    }

    HashMapItem *iterator_prev = entry;
    HashMapItem *iterator = entry->next;
    while (iterator != NULL)
    {
        if (ItemEquivalence(key, entry->key))
        {
            iterator_prev->next = iterator->next;
            map->entries[index] = iterator_prev;
            hashMapItemFree(iterator, true);
            map->collision_count--;
            break;
        }
        iterator_prev = iterator_prev->next;
        iterator = iterator->next;
    }
}

// operations

const char SL_COLLECTIONS_TYPE_HASHMAP = 0;

ItemValueOperations ITEM_VALUE_HASHMAP_DEFAULT_OPERATIONS = {
    .freeFunction = HashMapFree,
    .printFunction = HashMapPrint,
    .toStringFunction = HashMapToString,
    .duplicateFunction = HashMapDuplicate,
    .equivalenceFunction = HashMapEquivalence,
    .hashFunction = HashMapHash};

// testing for internal
extern void TestHashMapStatic() {}
