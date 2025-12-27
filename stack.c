// Stack implementation (LIFO) - Skeleton file
// See ds_header.h for structure and prototype definitions

#include "ds_header.h"

/******************************************************************
  👍STUDENT IMPLEMENTATION -Students implement these 8 functions
  (I’m using a fixed-size array with a 'top' index. Empty => top = -1.)
******************************************************************/

//------------------------------------------------------------------//

/**
 * init_stack - Initialize a new stack
 * @param Stack: Pointer to the stack structure to initialize
 */
void init_stack(Stack* s) {
    // I mark an empty stack by setting top to -1.
    s->top = -1;
}

//------------------------------------------------------------------//

/**
 * is_stack_empty - Check if the stack is empty
 * @param Stack: Pointer to the stack
 * @return: 1 if stack is empty, 0 otherwise
 */
int is_stack_empty(Stack* stack) {
    return (stack->top < 0) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * is_stack_full - Check if the stack is full
 * @param Stack: Pointer to the stack 
 * @return: 1 if stack is full, 0 otherwise
 */
int is_stack_full(Stack* stack) {
    // I compute capacity from the array size.
    int cap = (int)(sizeof(stack->data) / sizeof(stack->data[0]));
    return (stack->top >= cap - 1) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * push - Push an element onto the stack
 * @param Stack: Pointer to the stack 
 * @param element: Element to push onto the stack
 * @return: -1 if stack is full, 0 otherwise
 */
int push(Stack* stack, int element) {
    if (is_stack_full(stack)) return -1;
    stack->data[++(stack->top)] = element;
    return 0;
}

//------------------------------------------------------------------//

/**
 * pop - Remove and return the top element from the stack
 * @param Stack: Pointer to the stack 
 * @return: Top element if stack is not empty, -1 otherwise
 */
int pop(Stack* stack) {
    if (is_stack_empty(stack)) return -1;
    return stack->data[(stack->top)--];
}

//------------------------------------------------------------------//

/**
 * peek_stack - Return the top element without removing it
 * @param Stack: Pointer to the stack 
 * @return: Top element if stack is not empty, -1 otherwise
 */
int peek_stack(Stack* stack) {
    if (is_stack_empty(stack)) return -1;
    return stack->data[stack->top];
}

//------------------------------------------------------------------//

/**
 * stack_size - Return the number of elements in the stack
 * @param Stack: Pointer to the stack 
 * @return: Number of elements currently in the stack
 */
int stack_size(Stack* stack) {
    return stack->top + 1;
}

//------------------------------------------------------------------//

/**
 * list_stack_size - Prints all elements in the stack from top to bottom
 * @param Stack Pointer to the Stack 
 * @return: -1 if stack is empty, 0 otherwise after listing elements
 */
int list_stack_elements(Stack* stack) {
   if (is_stack_empty(stack)) return -1;
   for (int i = stack->top; i >= 0; --i) {
       printf("%d", stack->data[i]);
       if (i > 0) printf(" ");
   }
   return 0;
}

//------------------------------------------------------------------//

