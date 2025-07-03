#ifndef lcthw_List_h
#define lcthw_List_h

#include <stdlib.h>

struct ListNode;

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
    void *value;
} ListNode;

typedef struct List {
    int count;
    ListNode *first;
    ListNode *last;
} List;

List *List_create();
List *List_copy(List *list);
List *List_joint(List *list_left, List *list_right);
//List *List_split(List *list, void *value);
void List_destroy(List *list);
void List_clear(List *list);
void List_clear_destroy(List *list);

void List_my_destroy(List *list);
void List_my_clear(List *list);
void List_my_clear_destroy(List *list);


#define List_count(A) ((A)->count)
#define List_first(A) ((A)->first != NULL ? (A)->first->value : NULL)
#define List_last(A) ((A)->last != NULL ? (A)->last->value : NULL)

void List_push(List *list, void *value);
void *List_pop(List *list);

void List_unshift(List *list, void *value);
void *List_shift(List *list);

void *List_remove(List *list, ListNode *node);

#define LIST_FOREACH2(L, L1, S, M, V, V1, node, node1) ListNode *node = NULL; ListNode *node1 = NULL;\
    ListNode *V = NULL; ListNode *V1 = NULL;\
    for(V = node = L->S, V1 = node1 = L1->S;\
	node != NULL && node1 != NULL; V = node = node->M, V1 = node1 = node1->M)

#define LIST_FOREACH(L, S, M, V, node) ListNode *node = NULL;\
    ListNode *V = NULL;\
    for(V = node = L->S; node != NULL; V = node = node->M)

#endif
