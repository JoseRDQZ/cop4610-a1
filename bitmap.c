// Bitmap Data Structure - Skeleton file
// See ds_header.h for structure and prototype definitions
// Used in: page frame tracking, CPU masks, process scheduling

#include "ds_header.h"
#include <stdio.h>   // for printf in print_bitmap

// Global bitmap storage (defined in header file)
unsigned char bitmap_data[MAX_BITMAP_BYTES] = {0};
int current_bitmap_size = 0;

/******************************************************************
    ⚠️PROVIDED IMPLEMENTATION -Students dont implement this!
******************************************************************/
/**
 * init_bitmap - Initialize bitmap with specified size
 * @param size: Number of bits in the bitmap (1 to MAX_BITMAP_BITS)
 * 
 * PROVIDED IMPLEMENTATION - No need to implement this function
 * This function is provided to help students focus on core bit manipulation concepts
 */
void init_bitmap(int size) {
    // Validate input: must be positive and within limits
    if (size <= 0 || size > MAX_BITMAP_BITS) {
        return;  // Invalid size - good error handling practice
    }
    
    current_bitmap_size = size;
    
    // KEY CONCEPT: Calculate bytes needed for 'size' bits
    // Why ceiling division? Example: 9 bits needs 2 bytes, not 1
    // Formula: (size + 7) / 8 rounds up: 9+7=16, 16/8=2 bytes
    int bytes_needed = (size + 7) / 8;
    
    // Clear all bytes to ensure clean state
    // Why unsigned char? Guarantees 8 bits, no sign extension issues
    for (int i = 0; i < bytes_needed; i++) {
        bitmap_data[i] = 0;  // Initialize to all zeros
    }
}

/******************************************************************
  👍STUDENT IMPLEMENTATION -Students implement these 8 functions
(I validate indices against current_bitmap_size and then update
   or read the correct byte using n/8 and bit offset n%8.)
*****************************************************************/

//------------------------------------------------------------------//

/**
 * set_bit – Set bit n to 1
 * @param n: Bit index to set (0-based)
 */
void set_bit(int n) {
    if (n < 0 || n >= current_bitmap_size) return;
    bitmap_data[n / 8] |= (unsigned char)(1u << (n % 8));
}

//------------------------------------------------------------------//

/**
 * clear_bit – Clear bit n to 0
 * @param n: Bit index to clear (0-based)
 */
void clear_bit(int n) {
    if (n < 0 || n >= current_bitmap_size) return;
    bitmap_data[n / 8] &= (unsigned char)~(1u << (n % 8));
}

//------------------------------------------------------------------//

/**
 * test_bit – Test if bit n is set
 * @param n: Bit index to test (0-based)
 * @return: 1 if set, 0 if clear, -1 if invalid index
 */
int test_bit(int n) {
    if (n < 0 || n >= current_bitmap_size) return -1;
    return ((bitmap_data[n / 8] & (unsigned char)(1u << (n % 8))) != 0) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * find_first_zero_bit – Find first unset bit
 * @return: Index of first zero bit, or -1 if all bits are set
 */
int find_first_zero_bit(void) {
    for (int i = 0; i < current_bitmap_size; ++i) {
        int t = test_bit(i);
        if (t == 0) return i;      // first clear bit
    }
    return -1;
}

//------------------------------------------------------------------//

/**
 * find_next_set_bit – Find next set bit after position start
 * @param start: Starting position to search from
 * @return: Index of next set bit, or -1 if none found
 */
int find_next_set_bit(int start) {
    int i = start + 1;
    if (i < 0) i = 0;
    for (; i < current_bitmap_size; ++i) {
        if (test_bit(i) == 1) return i;
    }
    return -1;
}

//------------------------------------------------------------------//

/**
 * print_bitmap – Print bitmap in binary format (MSB to LSB in each byte)
 * Format: Print only the bits, space between bytes, no newlines
 */
void print_bitmap(void) {
    if (current_bitmap_size <= 0) return;

    int total_bits  = current_bitmap_size;
    int total_bytes = (total_bits + 7) / 8;

    // Print most-significant BYTE first; within each byte print MSB->LSB (7..0).
    for (int b = total_bytes - 1; b >= 0; --b) {
        for (int bit = 7; bit >= 0; --bit) {
            int global_index = b * 8 + (7 - bit);
            if (global_index >= total_bits) continue;

            unsigned char mask = (unsigned char)(1u << bit);
            unsigned char set  = (bitmap_data[b] & mask) ? 1u : 0u;
            printf("%u", (unsigned)set);
        }
        if (b > 0) printf(" ");
    }
    // No newline here; caller prints it.
}

//------------------------------------------------------------------//

/**
 * is_bitmap_empty – Check if all bits are 0
 * @return: 1 if all bits are 0, 0 if any bit is set
 */
int is_bitmap_empty(void) {
    int total_bits = current_bitmap_size;
    if (total_bits <= 0) return 1;

    int full_bytes = total_bits / 8;
    int rem_bits   = total_bits % 8;

    // any nonzero in fully-covered bytes means not empty
    for (int i = 0; i < full_bytes; ++i) {
        if (bitmap_data[i] != 0) return 0;
    }

    if (rem_bits > 0) {
        // mask only the valid low rem_bits in the last byte (bits 0..rem_bits-1)
        unsigned char mask = (unsigned char)((1u << rem_bits) - 1u);
        if ((bitmap_data[full_bytes] & mask) != 0) return 0;
    }
    return 1;
}

//------------------------------------------------------------------//

/**
 * bitmap_size – Get current bitmap size (# of valid bits)
 * @return: Number of bits in the current bitmap
 */
int bitmap_size(void) {
    return current_bitmap_size;
}

//------------------------------------------------------------------//

