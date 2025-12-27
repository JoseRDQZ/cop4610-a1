// Circular Linked List - Implementation file
// See ds_header.h for structure and prototype definitions

#include "ds_header.h"

/******************************************************************
  👍 STUDENT IMPLEMENTATION - Students implement these 7 functions
  (I keep last->next == head. I cover single-node edge cases.)
******************************************************************/

//------------------------------------------------------------------//
/**
 * create_node - Allocate and initialize a new node
 * @param data: Value to store in the new node
 * @return: Pointer to the newly created node, EXIT application otherwise
 */
Node* create_node(int data) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) { fprintf(stderr, "Memory allocation failed\n"); exit(EXIT_FAILURE); }
    n->data = data;
    n->next = n;     // standalone circular node
    return n;
}

//------------------------------------------------------------------//

/**
 * is_list_empty - Check if the list is empty
 * @param head: Pointer to head of list
 * @return: 1 if empty, 0 otherwise
 */
int is_list_empty(Node* head) {
    return (head == NULL) ? 1 : 0;
}

//------------------------------------------------------------------//
/**
 * insert_node - Insert node into circular list
 * @param head: Current head of list
 * @param new_node: Node to insert
 * @return: New head of the list
 */
Node* insert_node(Node* head, Node* new_node) {
    if (!new_node) return head;
    if (!head) return new_node;

    Node* cur = head;
    while (cur->next != head) cur = cur->next;
    cur->next = new_node;
    new_node->next = head;
    return head;
}

//------------------------------------------------------------------//

/**
 * delete_node - Delete a node by key
 * @param head: Head of list
 * @param key: Data value to remove
 * @return: New head of the list if it originally had two or more nodes.
 *          Returns NULL if the list was empty or had only one node (which is deleted).
 */
Node* delete_node(Node* head, int key) {
    if (!head) return NULL;

    // Single-node case
    if (head->next == head) {
        if (head->data == key) { free(head); return NULL; }
        return head;
    }

    Node* cur = head;
    Node* prev = NULL;

    do {
        if (cur->data == key) {
            if (prev) prev->next = cur->next;
            else {
                // deleting the head, need to fix last->next
                Node* last = head;
                while (last->next != head) last = last->next;
                last->next = cur->next;
                head = cur->next;
            }
            free(cur);
            return head;
        }
        prev = cur;
        cur = cur->next;
    } while (cur != head);

    return head;
}

//------------------------------------------------------------------//

/**
 * search_node - Search for a node by key
 * @param head: Head of list
 * @param key: Data value to find
 * @return: Pointer to matching node or NULL if key not found or list is empty
 */
Node* search_node(Node* head, int key) {
    if (!head) return NULL;
    Node* cur = head;
    do {
        if (cur->data == key) return cur;
        cur = cur->next;
    } while (cur != head);
    return NULL;
}

//------------------------------------------------------------------//

/**
 * iterate_list - Traverse and print all nodes
 * @param head: Head of list
 * @return: -1 if list is empty, 0 otherwise
 */
int iterate_list(Node* head) {
    if (!head) return -1;
    Node* cur = head;
    int first = 1;
    do {
        if (!first) printf(" ");
        printf("%d", cur->data);
        first = 0;
        cur = cur->next;
    } while (cur != head);
    printf("\n");
    return 0;
}

//------------------------------------------------------------------//

/**
 * free_list - Frees all nodes in a circular linked list
 * @param head: Head of list
 * @return: -1 if list is already empty, 0 if memory was successfully freed
 */
int free_list(Node* head) {
    if (!head) return -1;
    Node* cur = head->next;
    while (cur != head) {
        Node* nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    free(head);
    return 0;
}

//------------------------------------------------------------------//

