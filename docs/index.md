# API Reference

## Namespaces

| Name            | Description |
| --------------- | ----------- |
| [`test`](#test) |             |

## Classes

| Name                                          | Description                                                                                                                                             |
| --------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`Item`](#item)                               | The [Item](#item) struct, contains a value of any kind, and a function to free the value and print the value.                                           |
| [`List`](#list)                               | The [List](#list) struct, contains a header for size, capacity, and resizing multiple and then a [List](#list) of Items.                                |
| [`Queue`](#queue)                             |                                                                                                                                                         |
| [`Stack`](#stack)                             |                                                                                                                                                         |
| [`HashMap`](#hashmap)                         | The [HashMap](#hashmap) struct, contains a header for size, capacity, and resizing multiple. Has a list of entries and a pointer to a hashing function. |
| [`LinkedList`](#linkedlist)                   |                                                                                                                                                         |
| [`HashMapItem`](#hashmapitem)                 | The [HashMap](#hashmap)[Item](#item) struct. Contains the key, the value, and a next field for collisions.                                              |
| [`ComplexHashMap`](#complexhashmap)           |                                                                                                                                                         |
| [`LinkedListNode`](#linkedlistnode)           |                                                                                                                                                         |
| [`ComplexHashMapItem`](#complexhashmapitem)   |                                                                                                                                                         |
| [`ItemValueOperations`](#itemvalueoperations) |                                                                                                                                                         |

## Macros

---

### ITEM_TYPES_MATCH

```cpp
#define ITEM_TYPES_MATCH(item1, item2) ((item1)->type_id == (item2)->type_id)
```

## Typedefs

---

### ItemValueFreeFunction

```cpp
using ItemValueFreeFunction = void
```

A function that will be a part of the [Item](#item) struct, it determines how the [Item](#item) will be freed.

---

### ItemValuePrintFunction

```cpp
using ItemValuePrintFunction = void
```

A function that will be a part of the [Item](#item) struct, it determines how the [Item](#item) will be printed, mainly for debugging.

---

### ItemValueToStringFunction

```cpp
using ItemValueToStringFunction = char *
```

A function that will be a part of the [Item](#item) struct, it determines how the [Item](#item) can be converted to a string.

---

### ItemValueReplicateFunction

```cpp
using ItemValueReplicateFunction = void *
```

---

### ItemValueEquivalenceFunction

```cpp
using ItemValueEquivalenceFunction = bool
```

---

### ItemValueHashFunction

```cpp
using ItemValueHashFunction = u_int32_t
```

---

### HashFunction

```cpp
using HashFunction = u_int32_t
```

A Function that takes key and a capacity and hashes the key to return an index.

## Functions

---

### ItemInit

```cpp
Item * ItemInit(void * value, const void * type_id, ItemValueOperations * value_ops)
```

Initializes the [Item](#item).

#### Returns

The initialized [Item](#item)

#### Parameters

| Parameter   | Type                    | Description                                                                             |
| ----------- | ----------------------- | --------------------------------------------------------------------------------------- |
| `value`     | `void *`                | The value to put into the [Item](#item).                                                |
| `value_ops` | `ItemValueOperations *` | A struct containing operations that can be performed on the value of the [Item](#item). |

---

### ItemFree

```cpp
void ItemFree(Item * item)
```

Frees an [Item](#item).

#### Parameters

| Parameter | Type              | Description                |
| --------- | ----------------- | -------------------------- |
| `item`    | [`Item`](#item) * | The [Item](#item) to free. |

---

### ItemPrint

```cpp
void ItemPrint(Item * item)
```

Prints an [Item](#item).

#### Parameters

| Parameter | Type              | Description                 |
| --------- | ----------------- | --------------------------- |
| `item`    | [`Item`](#item) * | The [Item](#item) to print. |

---

### ItemToString

```cpp
char * ItemToString(Item * item)
```

Converts and [Item](#item) to a String, uses the ItemToStringFunction.

#### Returns

a string representation of the item.

#### Parameters

| Parameter | Type              | Description                             |
| --------- | ----------------- | --------------------------------------- |
| `item`    | [`Item`](#item) * | The [Item](#item) to convert to string. |

---

### ItemDuplicate

```cpp
Item * ItemDuplicate(Item * item)
```

---

### ItemHash

```cpp
u_int32_t ItemHash(Item * item)
```

---

### ItemEquivalence

```cpp
bool ItemEquivalence(Item * item1, Item * item2)
```

---

### IntPrint

```cpp
void IntPrint(void * value)
```

---

### IntToString

```cpp
char * IntToString(void * num)
```

---

### IntDuplicate

```cpp
void * IntDuplicate(void * original)
```

---

### IntHash

```cpp
u_int32_t IntHash(void * integer)
```

---

### IntEquivalence

```cpp
bool IntEquivalence(void * int1, void * int2)
```

---

### IntInit

```cpp
int * IntInit(int value)
```

---

### StringPrint

```cpp
void StringPrint(void * value)
```

---

### StringToString

```cpp
char * StringToString(void * str)
```

---

### StringDuplicate

```cpp
void * StringDuplicate(void * original)
```

---

### StringHash

```cpp
u_int32_t StringHash(void * str)
```

---

### StringEquivalence

```cpp
bool StringEquivalence(void * s1, void * s2)
```

---

### StringInit

```cpp
char * StringInit(char * value)
```

---

### DoublePrint

```cpp
void DoublePrint(void * value)
```

---

### DoubleToString

```cpp
char * DoubleToString(void * d)
```

---

### DoubleDuplicate

```cpp
void * DoubleDuplicate(void * original)
```

---

### DoubleHash

```cpp
u_int32_t DoubleHash(void * d)
```

---

### DoubleEquivalence

```cpp
bool DoubleEquivalence(void * d1, void * d2)
```

---

### DoubleInit

```cpp
double * DoubleInit(double value)
```

---

### BoolPrint

```cpp
void BoolPrint(void * value)
```

---

### BoolToString

```cpp
char * BoolToString(void * b)
```

---

### BoolDuplicate

```cpp
void * BoolDuplicate(void * original)
```

---

### BoolHash

```cpp
u_int32_t BoolHash(void * b)
```

---

### BoolEquivalence

```cpp
bool BoolEquivalence(void * b1, void * b2)
```

---

### BoolInit

```cpp
bool * BoolInit(bool value)
```

---

### NullPrint

```cpp
void NullPrint(void * value)
```

---

### NullToString

```cpp
char * NullToString(void * n)
```

---

### NullDuplicate

```cpp
void * NullDuplicate(void * original)
```

---

### NullHash

```cpp
u_int32_t NullHash(void * n)
```

---

### NullEquivalence

```cpp
bool NullEquivalence(void * n1, void * n2)
```

---

### NullInit

```cpp
void * NullInit()
```

---

### ListInit

```cpp
List * ListInit(u_int32_t initial_capacity, u_int8_t resize_multiple)
```

Initializes a [List](#list).

#### Returns

The initialized [List](#list).

#### Parameters

| Parameter          | Type        | Description                                                 |
| ------------------ | ----------- | ----------------------------------------------------------- |
| `initial_capacity` | `u_int32_t` | How large for the [List](#list) to start as.                |
| `resize_multiple`  | `u_int8_t`  | What multiple to resize the list after it reaches capacity. |

---

### ListFree

```cpp
void ListFree(void * list)
```

Frees the [List](#list) and all the Items in the [List](#list).

#### Parameters

| Parameter | Type     | Description                |
| --------- | -------- | -------------------------- |
| `list`    | `void *` | The [List](#list) to free. |

---

### ListPrint

```cpp
void ListPrint(void * list)
```

---

### ListToString

```cpp
char * ListToString(void * list)
```

---

### ListDuplicate

```cpp
void * ListDuplicate(void * list)
```

---

### ListEquivalence

```cpp
bool ListEquivalence(void * list1, void * list2)
```

---

### ListHash

```cpp
u_int32_t ListHash(void * list)
```

---

### ListInitDefault

```cpp
List * ListInitDefault(void)
```

Initializes a [List](#list) with sane defaults, see ListInit for more customization.

#### Returns

The initialized [List](#list).

---

### ListAddFirst

```cpp
void ListAddFirst(List * list, Item * item)
```

Add an [Item](#item) to the front of the [List](#list).

#### Parameters

| Parameter | Type              | Description                                    |
| --------- | ----------------- | ---------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to add an [Item](#item) to.  |
| `item`    | [`Item`](#item) * | The [Item](#item) to add to the [List](#list). |

---

### ListAddLast

```cpp
void ListAddLast(List * list, Item * item)
```

Add an [Item](#item) to the last available spot of the [List](#list).

#### Parameters

| Parameter | Type              | Description                                    |
| --------- | ----------------- | ---------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to add an [Item](#item) to.  |
| `item`    | [`Item`](#item) * | The [Item](#item) to add to the [List](#list). |

---

### ListAddAtIndex

```cpp
void ListAddAtIndex(List * list, Item * item, u_int32_t index)
```

Add an [Item](#item) to a specific index of the list.

#### Parameters

| Parameter | Type              | Description                                                     |
| --------- | ----------------- | --------------------------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to add an [Item](#item) to.                   |
| `item`    | [`Item`](#item) * | The [Item](#item) to add to the [List](#list).                  |
| `index`   | `u_int32_t`       | The index of the [List](#list) to place the [Item](#item) into. |

---

### ListRemoveAtIndex

```cpp
void ListRemoveAtIndex(List * list, u_int32_t index, bool free)
```

Remove an [Item](#item) at a specific index.

#### Parameters

| Parameter | Type              | Description                                                      |
| --------- | ----------------- | ---------------------------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to remove an [Item](#item) from.               |
| `index`   | `u_int32_t`       | The index of the [List](#list) to remove the [Item](#item) from. |
| `free`    | `bool`            | Do you want to free the [Item](#item) as well.                   |

---

### ListRemoveFirst

```cpp
void ListRemoveFirst(List * list)
```

Remove the first [Item](#item) from a [List](#list).

#### Parameters

| Parameter | Type              | Description                                        |
| --------- | ----------------- | -------------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to remove an [Item](#item) from. |

---

### ListRemoveLast

```cpp
void ListRemoveLast(List * list)
```

Remove the last [Item](#item) from a [List](#list).

#### Parameters

| Parameter | Type              | Description                                        |
| --------- | ----------------- | -------------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to remove an [Item](#item) from. |

---

### ListGetAtIndex

```cpp
Item * ListGetAtIndex(List * list, u_int32_t index)
```

Get an [Item](#item) from a [List](#list) at a specific Index.

#### Returns

The [Item](#item) from the [List](#list) at a specific Index.

#### Parameters

| Parameter | Type              | Description                                      |
| --------- | ----------------- | ------------------------------------------------ |
| `list`    | [`List`](#list) * | The [List](#list) to get an [Item](#item) from.  |
| `index`   | `u_int32_t`       | The index at which to get an [Item](#item) from. |

---

### ListGetFirst

```cpp
Item * ListGetFirst(List * list)
```

Get the first [Item](#item) from a [List](#list).

#### Returns

The first [Item](#item) from the specified [List](#list).

#### Parameters

| Parameter | Type              | Description                                     |
| --------- | ----------------- | ----------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to get an [Item](#item) from. |

---

### ListPopAtIndex

```cpp
Item * ListPopAtIndex(List * list, u_int32_t index)
```

Get and remove an [Item](#item) from a [List](#list).

#### Returns

The [Item](#item) from the [List](#list).

#### Parameters

| Parameter | Type              | Description                                      |
| --------- | ----------------- | ------------------------------------------------ |
| `list`    | [`List`](#list) * | The [List](#list) to get an [Item](#item) from.  |
| `index`   | `u_int32_t`       | The index at which to get an [Item](#item) from. |

---

### ListPopFirst

```cpp
Item * ListPopFirst(List * list)
```

Pop the First [Item](#item) from a [List](#list).

#### Returns

The [Item](#item) from the [List](#list).

#### Parameters

| Parameter | Type              | Description                                     |
| --------- | ----------------- | ----------------------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to get an [Item](#item) from. |

---

### ListPrintInfo

```cpp
void ListPrintInfo(List * list)
```

Print info of the [List](#list) (current size, etc...).

#### Parameters

| Parameter | Type              | Description                         |
| --------- | ----------------- | ----------------------------------- |
| `list`    | [`List`](#list) * | The [List](#list) to print info of. |

---

### HashMapItemInit

```cpp
HashMapItem * HashMapItemInit(char * key, Item * item)
```

Initializes as [HashMapItem](#hashmapitem).

#### Returns

The Initialized [HashMapItem](#hashmapitem).

#### Parameters

| Parameter | Type              | Description                                    |
| --------- | ----------------- | ---------------------------------------------- |
| `key`     | `char *`          | The string key of [HashMapItem](#hashmapitem). |
| `item`    | [`Item`](#item) * | The corresponding value to the hashed key.     |

---

### HashMapItemDuplicate

```cpp
HashMapItem * HashMapItemDuplicate(HashMapItem * hashmap_item)
```

---

### HashMapItemFree

```cpp
void HashMapItemFree(HashMapItem * hashmap_item, bool deep)
```

Frees a [HashMapItem](#hashmapitem), can optional deep free by freeing the [Item](#item) as well.

#### Parameters

| Parameter      | Type                            | Description                                                              |
| -------------- | ------------------------------- | ------------------------------------------------------------------------ |
| `hashmap_item` | [`HashMapItem`](#hashmapitem) * | The [HashMapItem](#hashmapitem) to free.                                 |
| `deep`         | `bool`                          | If true, will free the [Item](#item) in the [HashMapItem](#hashmapitem). |

---

### HashMapItemPrint

```cpp
void HashMapItemPrint(HashMapItem * hashmap_item)
```

Prints a [HashMapItem](#hashmapitem).

#### Parameters

| Parameter      | Type                            | Description                               |
| -------------- | ------------------------------- | ----------------------------------------- |
| `hashmap_item` | [`HashMapItem`](#hashmapitem) * | The [HashMapItem](#hashmapitem) to print. |

---

### HashMapGet

```cpp
HashMapItem * HashMapGet(HashMap * map, char * key)
```

Get a [HashMapItem](#hashmapitem) based on a key.

#### Returns

The [HashMapItem](#hashmapitem) from the [HashMap](#hashmap) (if found).

#### Parameters

| Parameter | Type                    | Description                           |
| --------- | ----------------------- | ------------------------------------- |
| `map`     | [`HashMap`](#hashmap) * | The [HashMap](#hashmap) to look into. |
| `key`     | `char *`                | the key to use to look up the item.   |

---

### HashMapInit

```cpp
HashMap * HashMapInit(u_int32_t initial_capacity, u_int8_t resize_multiple, HashFunction * hashFunction, bool force_lowercase)
```

Initialize a fresh [HashMap](#hashmap).

#### Returns

The initialized [HashMap](#hashmap).

#### Parameters

| Parameter          | Type                              | Description                                                                |
| ------------------ | --------------------------------- | -------------------------------------------------------------------------- |
| `initial_capacity` | `u_int32_t`                       | The starting capacity of the [HashMap](#hashmap).                          |
| `resize_multiple`  | `u_int8_t`                        | What resizing multiple to use when the [HashMap](#hashmap) is at capacity. |
| `hashFunction`     | [`HashFunction`](#hashfunction) * | A pointer to a function for hashing string to an index.                    |
| `force_lowercase`  | `bool`                            | Do we want to force lowercase conversion for all keys.                     |

---

### HashMapInitDefault

```cpp
HashMap * HashMapInitDefault(void)
```

Initialize a fresh [HashMap](#hashmap) with sane defaults, see HashMapInit for more customization.

#### Returns

The initialized [HashMap](#hashmap).

---

### HashMapFree

```cpp
void HashMapFree(void * map)
```

Frees a [HashMap](#hashmap).

#### Parameters

| Parameter | Type     | Description                                   |
| --------- | -------- | --------------------------------------------- |
| `map`     | `void *` | The [HashMap](#hashmap) that should be freed. |

---

### HashMapPrint

```cpp
void HashMapPrint(void * map)
```

---

### HashMapToString

```cpp
char * HashMapToString(void * map)
```

---

### HashMapDuplicate

```cpp
void * HashMapDuplicate(void * map)
```

---

### HashMapEquivalence

```cpp
bool HashMapEquivalence(void * map1, void * map2)
```

---

### HashMapHash

```cpp
u_int32_t HashMapHash(void * map)
```

---

### HashMapInsert

```cpp
void HashMapInsert(HashMap * map, HashMapItem * entry)
```

Insert a [HashMapItem](#hashmapitem) into a [HashMap](#hashmap).

#### Parameters

| Parameter | Type                            | Description                                                                        |
| --------- | ------------------------------- | ---------------------------------------------------------------------------------- |
| `map`     | [`HashMap`](#hashmap) *         | The [HashMap](#hashmap) that should be inserted into.                              |
| `entry`   | [`HashMapItem`](#hashmapitem) * | The [HashMapItem](#hashmapitem) entry to be inserted into the [HashMap](#hashmap). |

---

### HashMapRemove

```cpp
void HashMapRemove(HashMap * map, char * key)
```

Remove a [HashMapItem](#hashmapitem) from a [HashMap](#hashmap).

#### Parameters

| Parameter | Type                    | Description                                                                        |
| --------- | ----------------------- | ---------------------------------------------------------------------------------- |
| `map`     | [`HashMap`](#hashmap) * | The [HashMap](#hashmap) that will have a [HashMapItem](#hashmapitem) removed from. |
| `key`     | `char *`                | The key of the [HashMapItem](#hashmapitem) to be removed.                          |

---

### HashMapGetValueDirect

```cpp
void * HashMapGetValueDirect(HashMap * map, char * key)
```

Get a value directly from a lookup instead of receiving [HashMapItem](#hashmapitem) then unwrapping to [Item](#item), then unwarapping to value.

#### Returns

The direct void * value.

#### Parameters

| Parameter | Type                    | Description                           |
| --------- | ----------------------- | ------------------------------------- |
| `map`     | [`HashMap`](#hashmap) * | The [HashMap](#hashmap) to look into. |
| `key`     | `char *`                | The lookup key.                       |

---

### StackInit

```cpp
Stack * StackInit(u_int32_t initial_capacity, u_int8_t resize_multiple)
```

---

### StackInitDefault

```cpp
Stack * StackInitDefault(void)
```

---

### StackFree

```cpp
void StackFree(void * s)
```

---

### StackPush

```cpp
void StackPush(Stack * s, Item * i)
```

---

### StackPop

```cpp
Item * StackPop(Stack * s)
```

---

### StackPeek

```cpp
Item * StackPeek(Stack * s)
```

---

### StackSize

```cpp
u_int32_t StackSize(Stack * s)
```

---

### StackPrint

```cpp
void StackPrint(void * s)
```

---

### StackToString

```cpp
char * StackToString(void * s)
```

---

### StackHash

```cpp
u_int32_t StackHash(void * s)
```

---

### StackEquivalence

```cpp
bool StackEquivalence(void * s1, void * s2)
```

---

### StackDuplicate

```cpp
void * StackDuplicate(void * s)
```

---

### LinkedListNodeInit

```cpp
LinkedListNode * LinkedListNodeInit(Item * item)
```

---

### AllLinkedListNodesFree

```cpp
void AllLinkedListNodesFree(LinkedListNode * head)
```

---

### LinkedListNodeFree

```cpp
void LinkedListNodeFree(LinkedListNode * node)
```

---

### LinkedListInit

```cpp
LinkedList * LinkedListInit()
```

---

### LinkedListPrint

```cpp
void LinkedListPrint(void * list)
```

---

### LinkedListToString

```cpp
char * LinkedListToString(void * list)
```

---

### LinkedListDuplicate

```cpp
void * LinkedListDuplicate(void * list)
```

---

### IsLinkedListEmpty

```cpp
bool IsLinkedListEmpty(LinkedList * list)
```

---

### LinkedListHash

```cpp
u_int32_t LinkedListHash(void * list)
```

---

### LinkedListAddToFront

```cpp
void LinkedListAddToFront(LinkedList * list, Item * item)
```

---

### LinkedListAddToBack

```cpp
void LinkedListAddToBack(LinkedList * list, Item * item)
```

---

### LinkedListAddAtIndex

```cpp
void LinkedListAddAtIndex(LinkedList * list, Item * item, u_int64_t index)
```

---

### LinkedListFree

```cpp
void LinkedListFree(void * list)
```

---

### LinkedListDeleteAtIndex

```cpp
void LinkedListDeleteAtIndex(LinkedList * list, u_int64_t index)
```

---

### LinkedListDeleteBack

```cpp
void LinkedListDeleteBack(LinkedList * list)
```

---

### LinkedListDeleteFront

```cpp
void LinkedListDeleteFront(LinkedList * list)
```

---

### LinkedListEquivalence

```cpp
bool LinkedListEquivalence(void * list1, void * list2)
```

---

### ComplexHashMapInit

```cpp
ComplexHashMap * ComplexHashMapInit(u_int32_t initial_capacity, u_int8_t resize_multiple)
```

---

### ComplexHashMapInitDefault

```cpp
ComplexHashMap * ComplexHashMapInitDefault(void)
```

---

### ComplexHashMapSize

```cpp
u_int32_t ComplexHashMapSize(ComplexHashMap * map)
```

---

### ComplexHashMapFree

```cpp
void ComplexHashMapFree(void * map)
```

---

### ComplexHashMapHash

```cpp
u_int32_t ComplexHashMapHash(void * map)
```

---

### ComplexHashMapToString

```cpp
char * ComplexHashMapToString(void * map)
```

---

### ComplexHashMapPrint

```cpp
void ComplexHashMapPrint(void * map)
```

---

### ComplexHashMapEquivalence

```cpp
bool ComplexHashMapEquivalence(void * map1, void * map2)
```

---

### ComplexHashMapGet

```cpp
Item * ComplexHashMapGet(ComplexHashMap * map, Item * key)
```

---

### ComplexHashMapInsert

```cpp
void ComplexHashMapInsert(ComplexHashMap * map, Item * key, Item * value)
```

---

### ComplexHashMapRemove

```cpp
void ComplexHashMapRemove(ComplexHashMap * map, Item * key)
```

---

### ComplexHashMapDuplicate

```cpp
void * ComplexHashMapDuplicate(void * map)
```

---

### QueueInit

```cpp
Queue * QueueInit(void)
```

---

### QueueEnqueue

```cpp
void QueueEnqueue(Queue * q, Item * i)
```

---

### QueueDequeue

```cpp
Item * QueueDequeue(Queue * q)
```

---

### QueueSize

```cpp
u_int64_t QueueSize(Queue * q)
```

---

### QueueFree

```cpp
void QueueFree(void * q)
```

---

### QueuePrint

```cpp
void QueuePrint(void * q)
```

---

### QueueToString

```cpp
char * QueueToString(void * q)
```

---

### QueueHash

```cpp
u_int32_t QueueHash(void * q)
```

---

### QueueEquivalence

```cpp
bool QueueEquivalence(void * q1, void * q2)
```

---

### QueueDuplicate

```cpp
void * QueueDuplicate(void * q)
```

## Variables

---

### SL_COLLECTIONS_TYPE_NULL

```cpp
const char SL_COLLECTIONS_TYPE_NULL
```

---

### ItemValueIntOperations

```cpp
ItemValueOperations ItemValueIntOperations
```

---

### SL_COLLECTIONS_TYPE_INT

```cpp
const char SL_COLLECTIONS_TYPE_INT
```

---

### ItemValueStringOperations

```cpp
ItemValueOperations ItemValueStringOperations
```

---

### SL_COLLECTIONS_TYPE_STRING

```cpp
const char SL_COLLECTIONS_TYPE_STRING
```

---

### ItemValueDoubleOperations

```cpp
ItemValueOperations ItemValueDoubleOperations
```

---

### SL_COLLECTIONS_TYPE_DOUBLE

```cpp
const char SL_COLLECTIONS_TYPE_DOUBLE
```

---

### ItemValueBoolOperations

```cpp
ItemValueOperations ItemValueBoolOperations
```

---

### SL_COLLECTIONS_TYPE_BOOL

```cpp
const char SL_COLLECTIONS_TYPE_BOOL
```

---

### ItemValueNullOperations

```cpp
ItemValueOperations ItemValueNullOperations
```

---

### ItemValueListOperations

```cpp
ItemValueOperations ItemValueListOperations
```

---

### SL_COLLECTIONS_TYPE_LIST

```cpp
const char SL_COLLECTIONS_TYPE_LIST
```

---

### ItemValueHashMapOperations

```cpp
ItemValueOperations ItemValueHashMapOperations
```

---

### SL_COLLECTIONS_TYPE_HASHMAP

```cpp
const char SL_COLLECTIONS_TYPE_HASHMAP
```

---

### ItemValueStackOperations

```cpp
ItemValueOperations ItemValueStackOperations
```

---

### SL_COLLECTIONS_TYPE_STACK

```cpp
const char SL_COLLECTIONS_TYPE_STACK
```

---

### ItemValueLinkedListOperations

```cpp
ItemValueOperations ItemValueLinkedListOperations
```

---

### SL_COLLECTIONS_TYPE_LINKED_LIST

```cpp
const char SL_COLLECTIONS_TYPE_LINKED_LIST
```

---

### ItemValueComplexHashMapOperations

```cpp
ItemValueOperations ItemValueComplexHashMapOperations
```

---

### SL_COLLECTIONS_TYPE_COMPLEX_HASHMAP

```cpp
const char SL_COLLECTIONS_TYPE_COMPLEX_HASHMAP
```

---

### ItemValueQueueOperations

```cpp
ItemValueOperations ItemValueQueueOperations
```

---

### SL_COLLECTIONS_TYPE_QUEUE

```cpp
const char SL_COLLECTIONS_TYPE_QUEUE
```

## test

### Variables

| Return  | Name                          | Description |
| ------- | ----------------------------- | ----------- |
| `str`   | [`apple`](#apple)             |             |
| `list`  | [`fruits_list`](#fruits_list) |             |
| `tuple` | [`fruits`](#fruits)           |             |

---

#### apple

```cpp
str apple =  "apple"
```

---

#### fruits_list

```cpp
list fruits_list =  [apple, "banana", "cherry"]
```

---

#### fruits

```cpp
tuple fruits =  (fruits_list, "banana", "cherry")
```

## Item

```cpp
#include <standardloop/collections.h>
```

```cpp
struct Item
```

The [Item](#item) struct, contains a value of any kind, and a function to free the value and print the value.

### Public Attributes

| Return                  | Name                      | Description                                                   |
| ----------------------- | ------------------------- | ------------------------------------------------------------- |
| `void *`                | [`value`](#value)         | The value itself.                                             |
| `const void *`          | [`type_id`](#type_id)     | What type is the value, by using const char memory addresses. |
| `ItemValueOperations *` | [`value_ops`](#value_ops) | Common Operations to be performed on the value.               |

---

#### value

```cpp
void * value
```

The value itself.

---

#### type_id

```cpp
const void * type_id
```

What type is the value, by using const char memory addresses.

---

#### value_ops

```cpp
ItemValueOperations * value_ops
```

Common Operations to be performed on the value.

## List

```cpp
#include <standardloop/collections.h>
```

```cpp
struct List
```

The [List](#list) struct, contains a header for size, capacity, and resizing multiple and then a [List](#list) of Items.

### Public Attributes

| Return             | Name                                  | Description                                                                                        |
| ------------------ | ------------------------------------- | -------------------------------------------------------------------------------------------------- |
| `u_int32_t`        | [`size`](#size)                       | The current size of the [List](#list).                                                             |
| `u_int32_t`        | [`capacity`](#capacity)               | The capacity of the [List](#list), can be expanded.                                                |
| `u_int8_t`         | [`resize_multiple`](#resize_multiple) | The resizing multiple of the [List](#list), if the list is at capacity, what multiple to resize it |
| [`Item`](#item) ** | [`items`](#items)                     | The list of Items.                                                                                 |

---

#### size

```cpp
u_int32_t size
```

The current size of the [List](#list).

---

#### capacity

```cpp
u_int32_t capacity
```

The capacity of the [List](#list), can be expanded.

---

#### resize_multiple

```cpp
u_int8_t resize_multiple
```

The resizing multiple of the [List](#list), if the list is at capacity, what multiple to resize it

---

#### items

```cpp
Item ** items
```

Type: [`Item`](#item) **

The list of Items.

## Queue

```cpp
struct Queue
```

### Public Attributes

| Return             | Name              | Description |
| ------------------ | ----------------- | ----------- |
| `u_int64_t`        | [`size`](#size-1) |             |
| `LinkedListNode *` | [`head`](#head)   |             |
| `LinkedListNode *` | [`tail`](#tail)   |             |

---

#### size

```cpp
u_int64_t size
```

---

#### head

```cpp
LinkedListNode * head
```

---

#### tail

```cpp
LinkedListNode * tail
```

## Stack

```cpp
struct Stack
```

### Public Attributes

| Return            | Name              | Description |
| ----------------- | ----------------- | ----------- |
| [`List`](#list) * | [`list`](#list-1) |             |
| `int64_t`         | [`top`](#top)     |             |

---

#### list

```cpp
List * list
```

Type: [`List`](#list) *

---

#### top

```cpp
int64_t top
```

## HashMap

```cpp
#include <standardloop/collections.h>
```

```cpp
struct HashMap
```

The [HashMap](#hashmap) struct, contains a header for size, capacity, and resizing multiple. Has a list of entries and a pointer to a hashing function.

### Public Attributes

| Return                            | Name                                    | Description                                                                                           |
| --------------------------------- | --------------------------------------- | ----------------------------------------------------------------------------------------------------- |
| `u_int32_t`                       | [`size`](#size-2)                       | The current size (number of entries) of the [HashMap](#hashmap).                                      |
| `u_int32_t`                       | [`capacity`](#capacity-1)               | How large the [HashMap](#hashmap) can get before it needs to be resized.                              |
| `u_int8_t`                        | [`resize_multiple`](#resize_multiple-1) | If the [HashMap](#hashmap) needs to be resized, what should the resizing multiple be                  |
| `u_int32_t`                       | [`collision_count`](#collision_count)   | How many collisions have occured.                                                                     |
| [`HashMapItem`](#hashmapitem) **  | [`entries`](#entries)                   | The [List](#list) entries in the [HashMap](#hashmap).                                                 |
| [`HashFunction`](#hashfunction) * | [`hashFunction`](#hashfunction-1)       | The function this [HashMap](#hashmap) uses to Hash strings.                                           |
| `bool`                            | [`force_lowercase`](#force_lowercase)   | Should only lowercase be considered, for example "THIS" and "this" are both hashed to the same value. |

---

#### size

```cpp
u_int32_t size
```

The current size (number of entries) of the [HashMap](#hashmap).

---

#### capacity

```cpp
u_int32_t capacity
```

How large the [HashMap](#hashmap) can get before it needs to be resized.

---

#### resize_multiple

```cpp
u_int8_t resize_multiple
```

If the [HashMap](#hashmap) needs to be resized, what should the resizing multiple be

---

#### collision_count

```cpp
u_int32_t collision_count
```

How many collisions have occured.

---

#### entries

```cpp
HashMapItem ** entries
```

Type: [`HashMapItem`](#hashmapitem) **

The [List](#list) entries in the [HashMap](#hashmap).

---

#### hashFunction

```cpp
HashFunction * hashFunction
```

Type: [`HashFunction`](#hashfunction) *

The function this [HashMap](#hashmap) uses to Hash strings.

---

#### force_lowercase

```cpp
bool force_lowercase
```

Should only lowercase be considered, for example "THIS" and "this" are both hashed to the same value.

## LinkedList

```cpp
struct LinkedList
```

### Public Attributes

| Return             | Name              | Description |
| ------------------ | ----------------- | ----------- |
| `LinkedListNode *` | [`head`](#head-1) |             |
| `u_int32_t`        | [`size`](#size-3) |             |

---

#### head

```cpp
LinkedListNode * head
```

---

#### size

```cpp
u_int32_t size
```

## HashMapItem

```cpp
#include <standardloop/collections.h>
```

```cpp
struct HashMapItem
```

The [HashMap](#hashmap)[Item](#item) struct. Contains the key, the value, and a next field for collisions.

### Public Attributes

| Return                 | Name              | Description                                                         |
| ---------------------- | ----------------- | ------------------------------------------------------------------- |
| `char *`               | [`key`](#key)     | The key for a hashed value.                                         |
| [`Item`](#item) *      | [`item`](#item-1) | the item hashed to the key.                                         |
| `struct hashMapItem *` | [`next`](#next)   | If a collision occurs, the next field - linked list for collisions. |

---

#### key

```cpp
char * key
```

The key for a hashed value.

---

#### item

```cpp
Item * item
```

Type: [`Item`](#item) *

the item hashed to the key.

---

#### next

```cpp
struct hashMapItem * next
```

If a collision occurs, the next field - linked list for collisions.

## ComplexHashMap

```cpp
struct ComplexHashMap
```

### Public Attributes

| Return                  | Name                                    | Description                                                                                  |
| ----------------------- | --------------------------------------- | -------------------------------------------------------------------------------------------- |
| `u_int32_t`             | [`size`](#size-4)                       | The current size (number of entries) of the [HashMap](#hashmap).                             |
| `u_int32_t`             | [`capacity`](#capacity-2)               | How large the [HashMap](#hashmap) can get before it needs to be resized.                     |
| `u_int8_t`              | [`resize_multiple`](#resize_multiple-2) | If the [HashMap](#hashmap) needs to be resized, what should the resizing multiple be         |
| `u_int32_t`             | [`collision_count`](#collision_count-1) | How many collisions have occured.                                                            |
| `ComplexHashMapItem **` | [`entries`](#entries-1)                 | The [List](#list) entries in the [HashMap](#hashmap).                                        |
| `bool`                  | [`is_complex`](#is_complex)             | WIP only string keys                                                                         |
| `ItemValueOperations *` | [`key_operations`](#key_operations)     | The function this [HashMap](#hashmap) uses to Hash strings, only used if is_complex is false |

---

#### size

```cpp
u_int32_t size
```

The current size (number of entries) of the [HashMap](#hashmap).

---

#### capacity

```cpp
u_int32_t capacity
```

How large the [HashMap](#hashmap) can get before it needs to be resized.

---

#### resize_multiple

```cpp
u_int8_t resize_multiple
```

If the [HashMap](#hashmap) needs to be resized, what should the resizing multiple be

---

#### collision_count

```cpp
u_int32_t collision_count
```

How many collisions have occured.

---

#### entries

```cpp
ComplexHashMapItem ** entries
```

The [List](#list) entries in the [HashMap](#hashmap).

---

#### is_complex

```cpp
bool is_complex
```

WIP only string keys

---

#### key_operations

```cpp
ItemValueOperations * key_operations
```

The function this [HashMap](#hashmap) uses to Hash strings, only used if is_complex is false

## LinkedListNode

```cpp
struct LinkedListNode
```

### Public Attributes

| Return                    | Name              | Description |
| ------------------------- | ----------------- | ----------- |
| `struct linkedListNode *` | [`next`](#next-1) |             |
| [`Item`](#item) *         | [`item`](#item-2) |             |

---

#### next

```cpp
struct linkedListNode * next
```

---

#### item

```cpp
Item * item
```

Type: [`Item`](#item) *

## ComplexHashMapItem

```cpp
struct ComplexHashMapItem
```

### Public Attributes

| Return                        | Name                | Description                                                         |
| ----------------------------- | ------------------- | ------------------------------------------------------------------- |
| [`Item`](#item) *             | [`key`](#key-1)     | The key for a hashed value.                                         |
| [`Item`](#item) *             | [`value`](#value-1) | the item hashed to the key.                                         |
| `struct complexHashMapItem *` | [`next`](#next-2)   | If a collision occurs, the next field - linked list for collisions. |

---

#### key

```cpp
Item * key
```

Type: [`Item`](#item) *

The key for a hashed value.

---

#### value

```cpp
Item * value
```

Type: [`Item`](#item) *

the item hashed to the key.

---

#### next

```cpp
struct complexHashMapItem * next
```

If a collision occurs, the next field - linked list for collisions.

## ItemValueOperations

```cpp
struct ItemValueOperations
```

### Public Attributes

| Return                                                      | Name                                          | Description                                   |
| ----------------------------------------------------------- | --------------------------------------------- | --------------------------------------------- |
| [`ItemValueFreeFunction`](#itemvaluefreefunction) *         | [`freeFunction`](#freefunction)               | A function to free the value.                 |
| [`ItemValuePrintFunction`](#itemvalueprintfunction) *       | [`printFunction`](#printfunction)             | A function to print the value.                |
| [`ItemValueToStringFunction`](#itemvaluetostringfunction) * | [`toStringFunction`](#tostringfunction)       | A function to turn the value.                 |
| `ItemValueReplicateFunction *`                              | [`duplicateFunction`](#duplicatefunction)     | A function deep replicate a value of an item. |
| `ItemValueHashFunction *`                                   | [`hashFunction`](#hashfunction-2)             | A function to hash the structure              |
| `ItemValueEquivalenceFunction *`                            | [`equivalenceFunction`](#equivalencefunction) | A function to check for equivalency           |

---

#### freeFunction

```cpp
ItemValueFreeFunction * freeFunction
```

Type: [`ItemValueFreeFunction`](#itemvaluefreefunction) *

A function to free the value.

---

#### printFunction

```cpp
ItemValuePrintFunction * printFunction
```

Type: [`ItemValuePrintFunction`](#itemvalueprintfunction) *

A function to print the value.

---

#### toStringFunction

```cpp
ItemValueToStringFunction * toStringFunction
```

Type: [`ItemValueToStringFunction`](#itemvaluetostringfunction) *

A function to turn the value.

---

#### duplicateFunction

```cpp
ItemValueReplicateFunction * duplicateFunction
```

A function deep replicate a value of an item.

---

#### hashFunction

```cpp
ItemValueHashFunction * hashFunction
```

A function to hash the structure

---

#### equivalenceFunction

```cpp
ItemValueEquivalenceFunction * equivalenceFunction
```

A function to check for equivalency
