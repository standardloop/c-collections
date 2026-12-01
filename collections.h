/**
 * @file collections.h
 * @headerfile collections.h <standardloop/collections.h>
 * @brief A C library for data structures such as lists and hashmaps.
 */

#ifndef STANDARDLOOP_COLLECTIONS_H
#define STANDARDLOOP_COLLECTIONS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ————————— ITEM START —————————
/**
 * @brief A function that will be a part of the Item struct, it determines how
 * the Item will be freed.
 */
typedef void(ItemValueFreeFunction)(void *);
/**
 * @brief A function that will be a part of the Item struct, it determines how
 * the Item will be printed, mainly for debugging.
 */
typedef void(ItemValuePrintFunction)(void *);

/**
 * @brief A function that will be a part of the Item struct, it determines how
 * the Item can be converted to a string.
 */
typedef char *(ItemValueToStringFunction)(void *);

typedef void *(ItemValueReplicateFunction)(void *);

typedef bool(ItemValueEquivalenceFunction)(void *, void *);

typedef u_int32_t(ItemValueHashFunction)(void *);

typedef struct
{
    /** A function to free the value. */
    ItemValueFreeFunction *freeFunction;
    /** A function to print the value. */
    ItemValuePrintFunction *printFunction;
    /** A function to turn the value. */
    ItemValueToStringFunction *toStringFunction;
    /** A function deep replicate a value of an item. */
    ItemValueReplicateFunction *duplicateFunction;
    /** A function to hash the structure */
    ItemValueHashFunction *hashFunction;
    /** A function to check for  equivalency*/
    ItemValueEquivalenceFunction *equivalenceFunction;
} ItemValueOperations;

extern const char SL_COLLECTIONS_TYPE_NULL;

/**
 * @brief The Item struct, contains a value of any kind, and a function to free
 * the value and print the value.
 */
typedef struct
{
    /** The value itself. */
    void *value;
    /** What type is the value, by using const char memory addresses. */
    const void *type_id;
    /** Common Operations to be performed on the value. */
    ItemValueOperations *value_ops;
} Item;

/**
 * @brief Initializes the Item.
 * @param value The value to put into the Item.
 * @param value_ops A struct containing operations that can be performed on the
 * value of the Item.
 * @return The initialized Item
 */
extern Item *ItemInit(void *value, const void *type_id,
                      ItemValueOperations *value_ops);

#define ITEM_TYPES_MATCH(item1, item2) ((item1)->type_id == (item2)->type_id)

/**
 * @brief Frees an Item
 * @param item The Item to free.
 */
extern void ItemFree(Item *item);

/**
 * @brief Prints an Item
 * @param item The Item to print.
 */
extern void ItemPrint(Item *item);

/**
 * @brief Converts and Item to a String, uses the ItemToStringFunction.
 * @param item The Item to convert to string.
 * @return a string representation of the item.
 */
extern char *ItemToString(Item *item);

extern Item *ItemDuplicate(Item *item);

extern u_int32_t ItemHash(Item *item);

extern bool ItemEquivalence(Item *item1, Item *item2);

/// @cond INTERNAL
extern void TestItem();
/// @endcond

// ————————— ITEM END —————————

// ————————— INT START —————————
extern ItemValueOperations ItemValueIntOperations;
extern const char SL_COLLECTIONS_TYPE_INT;

extern void IntPrint(void *value);
extern char *IntToString(void *num);
extern void *IntDuplicate(void *original);
extern u_int32_t IntHash(void *integer);
extern bool IntEquivalence(void *int1, void *int2);
extern int *IntInit(int value);
// typedef int SLInt32;

/// @cond INTERNAL
extern void TestInt();
/// @endcond
// ————————— INT END —————————

// ————————— STRING START —————————
extern ItemValueOperations ItemValueStringOperations;
extern const char SL_COLLECTIONS_TYPE_STRING;

extern void StringPrint(void *value);
extern char *StringToString(void *str);
extern void *StringDuplicate(void *original);
extern u_int32_t StringHash(void *str);
extern bool StringEquivalence(void *s1, void *s2);
extern char *StringInit(char *value);

/// @cond INTERNAL
extern void TestString();
/// @endcond
// ————————— STRING END —————————

// ————————— DOUBLE START —————————
extern ItemValueOperations ItemValueDoubleOperations;
extern const char SL_COLLECTIONS_TYPE_DOUBLE;

extern void DoublePrint(void *value);
extern char *DoubleToString(void *d);
extern void *DoubleDuplicate(void *original);
extern u_int32_t DoubleHash(void *d);
extern bool DoubleEquivalence(void *d1, void *d2);
extern double *DoubleInit(double value);

/// @cond INTERNAL
extern void TestDouble();
/// @endcond
// ————————— DOUBLE END —————————

// ————————— BOOL START —————————
extern ItemValueOperations ItemValueBoolOperations;
extern const char SL_COLLECTIONS_TYPE_BOOL;

extern void BoolPrint(void *value);
extern char *BoolToString(void *b);
extern void *BoolDuplicate(void *original);
extern u_int32_t BoolHash(void *b);
extern bool BoolEquivalence(void *b1, void *b2);
extern bool *BoolInit(bool value);

/// @cond INTERNAL
extern void TestBool();
/// @endcond
// ————————— BOOL END —————————

// ————————— NULL START —————————
extern ItemValueOperations ItemValueNullOperations;
extern const char SL_COLLECTIONS_TYPE_NULL;

extern void NullPrint(void *value);
extern char *NullToString(void *n);
extern void *NullDuplicate(void *original);
extern u_int32_t NullHash(void *n);
extern bool NullEquivalence(void *n1, void *n2);
extern void *NullInit();

/// @cond INTERNAL
extern void TestNull();
/// @endcond
// ————————— NULL END —————————

// ————————— LIST START —————————
/**
 * @brief The List struct, contains a header for size, capacity, and resizing
 * multiple and then a List of Items.
 */
typedef struct
{
    /** The current size of the List. */
    u_int32_t size;
    /** The capacity of the List, can be expanded. */
    u_int32_t capacity;
    /** The resizing multiple of the List, if the list is at capacity, what
     * multiple to resize it */
    u_int8_t resize_multiple;
    /** The list of Items. */
    Item **items;
} List;

/**
 * @brief Initializes a List.
 * @param initial_capacity How large for the List to start as.
 * @param resize_multiple What multiple to resize the list after it reaches
 * capacity.
 * @return The initialized List.
 */
extern List *ListInit(u_int32_t initial_capacity, u_int8_t resize_multiple);

/**
 * @brief Frees the List and all the Items in the List
 * @param list The List to free.
 */
extern void ListFree(void *list); // void * to fit ItemFreeFunction definition

extern void ListPrint(void *list); // void * to fit ItemPrintFunction definition

extern char *ListToString(void *list);

extern void *ListDuplicate(void *list);

extern bool ListEquivalence(void *list1, void *list2);

extern u_int32_t ListHash(void *list);

/**
 * @brief Initializes a List with sane defaults, see ListInit for more
 * customization.
 * @return The initialized List.
 */
extern List *ListInitDefault(void);
// /**
//  * @brief Fully clones and replicates a list
//  * @param The List to clone.
//  * @return The cloned list.
//  */
// extern List *ListReplicate(List *);

// extern char *ListToString(List *);

/**
 * @brief Add an Item to the front of the List.
 * @param list The List to add an Item to.
 * @param item The Item to add to the List.
 */
extern void ListAddFirst(List *list, Item *item);

/**
 * @brief Add an Item to the last available spot of the List.
 * @param list The List to add an Item to.
 * @param item The Item to add to the List.
 */
extern void ListAddLast(List *list, Item *item);

/**
 * @brief Add an Item to a specific index of the list.
 * @param list The List to add an Item to.
 * @param item The Item to add to the List.
 * @param index The index of the List to place the Item into.
 */
extern void ListAddAtIndex(List *list, Item *item, u_int32_t index);

/**
 * @brief Remove an Item at a specific index.
 * @param list The List to remove an Item from.
 * @param index The index of the List to remove the Item from.
 * @param free Do you want to free the Item as well.
 */
extern void ListRemoveAtIndex(List *list, u_int32_t index, bool free);

/**
 * @brief Remove the first Item from a List.
 * @param list The List to remove an Item from.
 */
extern void ListRemoveFirst(List *list);

/**
 * @brief Remove the last Item from a List.
 * @param list The List to remove an Item from.
 */
extern void ListRemoveLast(List *list);

/**
 * @brief Get an Item from a List at a specific Index.
 * @param list The List to get an Item from.
 * @param index The index at which to get an Item from.
 * @return The Item from the List at a specific Index.
 */
extern Item *ListGetAtIndex(List *list, u_int32_t index);

/**
 * @brief Get the first Item from a List
 * @param list The List to get an Item from.
 * @return The first Item from the specified List.
 */
extern Item *ListGetFirst(List *list);

// TODO, reconsider this if having stack and queue
/**
 * @brief Get and remove an Item from a List
 * @param list The List to get an Item from.
 * @param index The index at which to get an Item from.
 * @return The Item from the List.
 */
extern Item *ListPopAtIndex(List *list, u_int32_t index);

/**
 * @brief Pop the First Item from a List
 * @param list The List to get an Item from.
 * @return The Item from the List.
 */
extern Item *ListPopFirst(List *list);

/**
 * @brief Print info of the List (current size, etc...).
 * @param list The List to print info of.
 */
extern void ListPrintInfo(List *list);

extern ItemValueOperations ItemValueListOperations;
extern const char SL_COLLECTIONS_TYPE_LIST;

/// @cond INTERNAL
extern void TestList();
/// @endcond
// ————————— LIST END —————————

// ————————— HASHMAP START —————————
/**
 * @brief A Function that takes key and a capacity and hashes the key to return
 * an index.
 */
typedef u_int32_t(HashFunction)(char *, u_int32_t);

/**
 * @brief The HashMap Item struct. Contains the key, the value, and a next field
 * for collisions
 */
typedef struct hashMapItem
{
    /** The key for a hashed value. */
    char *key;
    /** the item hashed to the key. */
    Item *item;
    /** If a collision occurs, the next field - linked list for collisions. */
    struct hashMapItem *next;
} HashMapItem;

/**
 * @brief Initializes as HashMapItem.
 * @param key The string key of HashMapItem.
 * @param item The corresponding value to the hashed key.
 * @return The Initialized HashMapItem.
 */
extern HashMapItem *HashMapItemInit(char *key, Item *item);

extern HashMapItem *HashMapItemDuplicate(HashMapItem *hashmap_item);

/**
 * @brief Frees a HashMapItem, can optional deep free by freeing the Item as
 * well.
 * @param hashmap_item The HashMapItem to free.
 * @param deep If true, will free the Item in the HashMapItem.
 */
extern void HashMapItemFree(HashMapItem *hashmap_item, bool deep);

/**
 * @brief Prints a HashMapItem
 * @param hashmap_item The HashMapItem to print.
 */
extern void HashMapItemPrint(HashMapItem *hashmap_item);

/**
 * @brief The HashMap struct, contains a header for size, capacity, and resizing
 * multiple. Has a list of entries and a pointer to a hashing function.
 */
typedef struct
{
    /** The current size (number of entries) of the HashMap. */
    u_int32_t size;
    /** How large the HashMap can get before it needs to be resized. */
    u_int32_t capacity;
    /** If the HashMap needs to be resized, what should the resizing multiple be
     */
    u_int8_t resize_multiple;
    /** How many collisions have occured.
     */
    u_int32_t collision_count;
    /** The List entries in the HashMap.
     */
    HashMapItem **entries;
    /** The function this HashMap uses to Hash strings.
     */
    HashFunction *hashFunction;
    /** Should only lowercase be considered, for example "THIS" and "this" are
     * both hashed to the same value.
     */
    bool force_lowercase;
} HashMap;

/**
 * @brief Get a HashMapItem based on a key.
 * @param map The HashMap to look into.
 * @param key the key to use to look up the item.
 * @return The HashMapItem from the HashMap (if found).
 */
extern HashMapItem *HashMapGet(HashMap *map, char *key);

/**
 * @brief Initialize a fresh HashMap
 * @param initial_capacity The starting capacity of the HashMap.
 * @param resize_multiple What resizing multiple to use when the HashMap is at
 * capacity.
 * @param hashFunction A pointer to a function for hashing string to an index.
 * @param force_lowercase Do we want to force lowercase conversion for all keys.
 * @return The initialized HashMap.
 */
extern HashMap *HashMapInit(u_int32_t initial_capacity,
                            u_int8_t resize_multiple,
                            HashFunction *hashFunction, bool force_lowercase);

/**
 * @brief Initialize a fresh HashMap with sane defaults, see HashMapInit for
 * more customization.
 * @return The initialized HashMap.
 */
extern HashMap *HashMapInitDefault(void);

/**
 * @brief Frees a HashMap
 * @param map The HashMap that should be freed.
 */
extern void HashMapFree(void *map);

extern void HashMapPrint(void *map);

extern char *HashMapToString(void *map);

extern void *HashMapDuplicate(void *map);

extern bool HashMapEquivalence(void *map1, void *map2);

extern u_int32_t HashMapHash(void *map);

/**
 * @brief Insert a HashMapItem into a HashMap
 * @param map The HashMap that should be inserted into.
 * @param entry The HashMapItem entry to be inserted into the HashMap.
 */
extern void HashMapInsert(HashMap *map, HashMapItem *entry);

/**
 * @brief Remove a HashMapItem from a HashMap
 * @param map The HashMap that will have a HashMapItem removed from.
 * @param key The key of the HashMapItem to be removed.
 */
extern void HashMapRemove(HashMap *map, char *key);

/**
 * @brief Get a value directly from a lookup instead of receiving HashMapItem
 * then unwrapping to Item, then unwarapping to value
 * @param map The HashMap to look into.
 * @param key The lookup key.
 * @return The direct void * value.
 */
extern void *HashMapGetValueDirect(HashMap *map, char *key);

extern ItemValueOperations ItemValueHashMapOperations;
extern const char SL_COLLECTIONS_TYPE_HASHMAP;

/// @cond INTERNAL
extern void TestHashMap();
extern void DEBUGTestDefaultHashFunction();
/// @endcond
// ————————— HASHMAP END —————————

// ————————— STACK START —————————
typedef struct
{
    List *list;
    int64_t top;
} Stack;

extern Stack *StackInit(u_int32_t initial_capacity, u_int8_t resize_multiple);
extern Stack *StackInitDefault(void);
extern void StackFree(void *s);
extern void StackPush(Stack *s, Item *i);
extern Item *StackPop(Stack *s);
extern Item *StackPeek(Stack *s);
extern u_int32_t StackSize(Stack *s);
extern void StackPrint(void *s);
extern char *StackToString(void *s);
u_int32_t StackHash(void *s);
bool StackEquivalence(void *s1, void *s2);
extern void *StackDuplicate(void *s);

extern ItemValueOperations ItemValueStackOperations;
extern const char SL_COLLECTIONS_TYPE_STACK;

/// @cond INTERNAL
extern void TestStack();
/// @endcond
// ————————— STACK END —————————

// ————————— LINKEDLIST START —————————
typedef struct linkedListNode
{
    struct linkedListNode *next;
    Item *item;
} LinkedListNode;

extern LinkedListNode *LinkedListNodeInit(Item *item);
extern void AllLinkedListNodesFree(LinkedListNode *head);
extern void LinkedListNodeFree(LinkedListNode *node);

typedef struct
{
    LinkedListNode *head;
    u_int32_t size;
} LinkedList;

extern LinkedList *LinkedListInit();
extern void LinkedListPrint(void *list);
extern char *LinkedListToString(void *list);
extern void *LinkedListDuplicate(void *list);
extern bool IsLinkedListEmpty(LinkedList *list);
extern void LinkedListPrint(void *list);
extern u_int32_t LinkedListHash(void *list);
extern void LinkedListAddToFront(LinkedList *list, Item *item);
extern void LinkedListAddToBack(LinkedList *list, Item *item);
extern void LinkedListAddAtIndex(LinkedList *list, Item *item, u_int64_t index);
extern void LinkedListFree(void *list);
extern void LinkedListDeleteAtIndex(LinkedList *list, u_int64_t index);
extern void LinkedListDeleteBack(LinkedList *list);
extern void LinkedListDeleteFront(LinkedList *list);
extern bool LinkedListEquivalence(void *list1, void *list2);

extern ItemValueOperations ItemValueLinkedListOperations;
extern const char SL_COLLECTIONS_TYPE_LINKED_LIST;

/// @cond INTERNAL
extern void TestLinkedList();
/// @endcond
// ————————— LINKEDLIST END —————————

// ————————— COMPLEX HASHMAP START —————————
typedef struct complexHashMapItem
{
    /** The key for a hashed value. */
    Item *key;
    /** the item hashed to the key. */
    Item *value;
    /** If a collision occurs, the next field - linked list for collisions. */
    struct complexHashMapItem *next;
} ComplexHashMapItem;

typedef struct
{
    /** The current size (number of entries) of the HashMap. */
    u_int32_t size;
    /** How large the HashMap can get before it needs to be resized. */
    u_int32_t capacity;
    /** If the HashMap needs to be resized, what should the resizing multiple be
     */
    u_int8_t resize_multiple;
    /** How many collisions have occured.
     */
    u_int32_t collision_count;
    /** The List entries in the HashMap.
     */
    ComplexHashMapItem **entries;
    /** WIP only string keys
     */
    bool is_complex;
    /** The function this HashMap uses to Hash strings, only used if is_complex
     * is false
     */
    ItemValueOperations *key_operations;

} ComplexHashMap;

extern ComplexHashMap *ComplexHashMapInit(u_int32_t initial_capacity,
                                          u_int8_t resize_multiple);

extern ComplexHashMap *ComplexHashMapInitDefault(void);

extern u_int32_t ComplexHashMapSize(ComplexHashMap *map);

extern void ComplexHashMapFree(void *map);

extern u_int32_t ComplexHashMapHash(void *map);

extern char *ComplexHashMapToString(void *map);

extern void ComplexHashMapPrint(void *map);

extern bool ComplexHashMapEquivalence(void *map1, void *map2);

extern Item *ComplexHashMapGet(ComplexHashMap *map, Item *key);

extern void ComplexHashMapInsert(ComplexHashMap *map, Item *key, Item *value);

extern void ComplexHashMapRemove(ComplexHashMap *map, Item *key);

extern void *ComplexHashMapDuplicate(void *map);

extern ItemValueOperations ItemValueComplexHashMapOperations;
extern const char SL_COLLECTIONS_TYPE_COMPLEX_HASHMAP;

/// @cond INTERNAL
extern void TestComplexHashMap();
/// @endcond
// ————————— COMPLEX HASHMAP END —————————

// ————————— QUEUE START —————————
typedef struct
{
    u_int64_t size;
    LinkedListNode *head;
    LinkedListNode *tail;
} Queue;

extern Queue *QueueInit(void);
extern void QueueEnqueue(Queue *q, Item *i);
extern Item *QueueDequeue(Queue *q);
extern u_int64_t QueueSize(Queue *q);
extern void QueueFree(void *q);
extern void QueuePrint(void *q);
extern char *QueueToString(void *q);

u_int32_t QueueHash(void *q);
bool QueueEquivalence(void *q1, void *q2);
extern void *QueueDuplicate(void *q);

extern ItemValueOperations ItemValueQueueOperations;
extern const char SL_COLLECTIONS_TYPE_QUEUE;

/// @cond INTERNAL
extern void TestQueue();
/// @endcond
// ————————— QUEUE END —————————

#endif
