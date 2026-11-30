#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/util.h>
#include <sys/_types/_u_int32_t.h>

#include "./collections.h"

extern Item *ItemInit(void *value, const void *type_id,
                      ItemValueOperations *value_ops)

{
    if (value == NULL)
    {
        return NULL;
    }
    Item *this = malloc(sizeof(Item));
    this->value = value;
    // if (value_ops->freeFunction == NULL)
    // {
    //     value_ops->freeFunction = free;
    // }

    // I guess these are not mandatory?
    // if (value_ops->printFunction == NULL)
    // {
    //     // value_ops->printFunction = DefaultPrint;
    // }
    // if (value_ops->toStringFunction == NULL)
    // {
    //     // value_ops->toStringFunction = DefaultToString;
    // }
    // if (value_ops->duplicateFunction == NULL)
    // {
    //     // value_ops->duplicateFunction = DefaultDuplicate;
    // }

    this->value_ops = value_ops;
    this->type_id = type_id;
    return this;
}

extern void ItemFree(Item *item)
{
    if (item != NULL)
    {
        if (item->value != NULL)
        {
            if (item->value_ops != NULL &&
                item->value_ops->freeFunction != NULL)
            {
                item->value_ops->freeFunction(item->value);
            }
        }
        free(item);
    }
}

extern char *ItemToString(Item *item)
{
    if (item != NULL && item->value_ops != NULL &&
        item->value_ops->toStringFunction != NULL)
    {
        return item->value_ops->toStringFunction(item->value);
    }
    return NULL;
}

extern void ItemPrint(Item *item)
{
    if (item != NULL && item->value != NULL && item->value_ops != NULL &&
        item->value_ops->printFunction != NULL)
    {
        item->value_ops->printFunction(item->value);
    }
}

extern Item *ItemDuplicate(Item *item)
{
    if (item != NULL && item->value_ops != NULL &&
        item->value_ops->duplicateFunction != NULL)
    {
        return ItemInit(item->value_ops->duplicateFunction(item->value),
                        item->type_id, item->value_ops);
    }
    return NULL;
}

// TODO, returning -1 for error is not good
extern u_int32_t ItemHash(Item *item)
{
    if (item != NULL && item->value != NULL && item->value_ops != NULL &&
        item->value_ops->hashFunction != NULL)
    {
        return item->value_ops->hashFunction(item->value);
    }
    return -1;
}

extern bool ItemEquivalence(Item *item1, Item *item2)
{
    if (item1 == NULL || item2 == NULL)
    {
        return false;
    }
    if (!ITEM_TYPES_MATCH(item1, item2))
    {
        return false;
    }
    if (item1->value_ops->equivalenceFunction !=
        item2->value_ops->equivalenceFunction)
    {
        return false;
    }
    // do we want to check if all the value_ops are the same?

    if (item1->value_ops != NULL &&
        item1->value_ops->equivalenceFunction != NULL)
    {
        return item1->value_ops->equivalenceFunction(item1->value,
                                                     item2->value);
    }
    return false;
}
