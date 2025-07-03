#include <lcthw/list.h>
#include <lcthw/dbg.h>

List *List_create() {
    return calloc(1, sizeof(List));
}

List *List_copy(List *list) {
	List *list_copy = List_create();
	check_mem(list_copy);
//create new list
	LIST_FOREACH(list, first, next, cur, node){
		List_push(list_copy, cur->value);
	}
//calloc new space for value copy
	LIST_FOREACH2(list, list_copy, first, next, cur1, cur_copy, node1, node2){
		cur_copy->value = calloc(1, strlen(cur1->value) + 1);
		memset(cur_copy->value, '\0', strlen(cur1->value) + 1);
		strncpy(cur_copy->value, cur1->value, strlen(cur1->value));
	}
	return list_copy;
error:
	return NULL;
}
List *List_joint(List *list_left, List *list_right) {
	list_left->last->next = list_right->first;
	list_right->first->prev = list_left->last;
	list_left->last = list_right->last;
    list_left->count = list_left->count + list_right->count;

	free(list_right);
	return list_left;
}

void List_destroy(List *list) {
    LIST_FOREACH(list, first, next, cur, node) {
        if(cur->prev) {
            free(cur->prev);
        }
    }

    free(list->last);
    free(list);
}

void List_clear(List *list) {
    LIST_FOREACH(list, first, next, cur, node) {
		free(cur->value);
    }

}

void List_clear_destroy(List *list) {
	List_clear(list);
    List_destroy(list);
}


void List_push(List *list, void *value)
{
    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;

    if(list->last == NULL) {
        list->first = node;
        list->last = node;
    } else {
        list->last->next = node;
        node->prev = list->last;
        list->last = node;
    }

    list->count++;

error:
    return;
}

void *List_pop(List *list)
{
    ListNode *node = list->last;
    return node != NULL ? List_remove(list, node) : NULL;
}

void List_unshift(List *list, void *value)
{
    ListNode *node = calloc(1, sizeof(ListNode));
    check_mem(node);

    node->value = value;

    if(list->first == NULL) {
        list->first = node;
        list->last = node;
    } else {
        node->next = list->first;
        list->first->prev = node;
        list->first = node;
    }

    list->count++;

error:
    return;
}

void *List_shift(List *list)
{
    ListNode *node = list->first;
    return node != NULL ? List_remove(list, node) : NULL;
}

void *List_remove(List *list, ListNode *node)
{
    void *result = NULL;

    check(list->first && list->last, "List is empty.");
    check(node, "node can't be NULL");

    if(node == list->first && node == list->last) {
        list->first = NULL;
        list->last = NULL;
    } else if(node == list->first) {
        list->first = node->next;
        check(list->first != NULL, "Invalid list, somehow got a first that is NULL.");
        list->first->prev = NULL;
    } else if (node == list->last) {
        list->last = node->prev;
        check(list->last != NULL, "Invalid list, somehow got a next that is NULL.");
        list->last->next = NULL;
    } else {
        ListNode *after = node->next;
        ListNode *before = node->prev;
        after->prev = before;
        before->next = after;
    }

    list->count--;
    result = node->value;
    free(node);

error:
    return result;
}
