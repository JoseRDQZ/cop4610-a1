Name: Jose Rodriguez
PID: 6492614
Course: COP 4610 UO2
FIU Email: jrodr1621@fiu.edu

Description of Implementation:
- Implemented five data structures: Stack, Circular Queue, Circular Linked List, Min-Heap, and Bitmap.
- Each data structure is implemented in its own .c file and defined in ds_header.h.
- The driver.c file reads commands from TESTCASES.txt and calls the appropriate data structure functions.
- The program outputs formatted responses that are compared against EXPECTED_OUTPUT.txt.
- Stack: supports push, pop, peek, empty/full checks, and listing elements.
- Circular Queue: supports enqueue, dequeue, peek, empty/full checks, and listing elements.
- Circular Linked List: supports insert, delete, search, iterate, and free.
- Min-Heap: supports insert, extract min, peek, decrease key, remove element, empty check, and listing elements.
- Bitmap: supports init, set, clear, test, find first zero, find next set, print, empty check, and size.
- All data structures handle edge cases (empty/full lists, single-node deletes, wrap-around queue, heap overflow).
- The Makefile builds the program into an executable named "kernelDS".
- Code is written in standard C17 and compiled with strict warning flags.
