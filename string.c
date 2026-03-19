#include "string.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * PART 1: CORE OPERATIONS
 * ============================================================================ */

/**
 * Create a new String from a C-string (or empty if NULL).
 * Allocates both the String structure and internal data array.
 */
String* string_create(const char *initial) {
    // TODO: Allocate String structure with malloc
    // TODO: Check if malloc failed
    
    // TODO: Determine initial capacity (at least 16, or 2*strlen(initial))
    // TODO: Allocate data array with malloc or calloc
    // TODO: Check if allocation failed (free String and return NULL)
    
    // TODO: If initial is not NULL:
    //       - Copy initial string to data using strcpy
    //       - Set length to strlen(initial)
    // TODO: Otherwise (initial is NULL):
    //       - Set data[0] = '\0'
    //       - Set length to 0
    
    // TODO: Set capacity
    // TODO: Return the String
    
    return NULL;
}

/**
 * Free all memory associated with a String (both data and structure).
 */
void string_free(String *str) {
    // TODO: Check if str is NULL (if so, just return)
    
    // TODO: Free the data array
    // TODO: Free the String structure
}

/**
 * Get pointer to the internal C-string (read-only).
 */
char* string_cstr(String *str) {
    // TODO: Check if str is NULL, return NULL if so
    
    // TODO: Return pointer to data
    
    return NULL;
}

/**
 * Get the current length of the string (excluding null terminator).
 */
size_t string_length(String *str) {
    // TODO: Check if str is NULL, return 0 if so
    
    // TODO: Return length
    
    return 0;
}

/**
 * Append text to the end of the string.
 * Automatically grows capacity if needed.
 */
int string_append(String *str, const char *text) {
    // TODO: Validate inputs (check for NULL)
    
    // TODO: If text is empty, return success
    
    // TODO: Calculate new length (current length + text length)
    // TODO: Ensure capacity is sufficient using realloc (or string_reserve if implemented)
    //       If new_length + 1 > capacity, double capacity until sufficient
    // TODO: Check if realloc/reserve failed
    
    // TODO: Copy text to end of data (use strcpy or strcat)
    // TODO: Update length
    // TODO: Ensure null terminator is in place
    
    return 0;
}


/* ============================================================================
 * OPTIONAL HELPER FUNCTION (Recommended)
 * ============================================================================
 * After implementing string_append, you may notice that string_insert will
 * need similar capacity-checking and realloc logic. To avoid code duplication,
 * consider implementing this helper function. Alternatively, you can handle
 * capacity management directly in string_append and string_insert.
 * ============================================================================ */

/**
 * Ensure string has at least the specified capacity.
 * Grows data array if needed, does nothing if capacity is already sufficient.
 * This helper avoids duplicating realloc logic in string_append and string_insert.
 */
int string_reserve(String *str, size_t new_capacity) {
    // TODO: Check if str is NULL
    
    // TODO: If current capacity already >= new_capacity, return success
    
    // TODO: Use realloc to grow data array to new_capacity
    // TODO: Check if realloc failed (returns NULL)
    // TODO: Update str->data and str->capacity
    
    return 0;
}


/* ============================================================================
 * PART 2: MODIFICATION OPERATIONS
 * ============================================================================ */

/**
 * Insert text at specified position, shifting existing characters right.
 */
int string_insert(String *str, size_t pos, const char *text) {
    // TODO: Validate inputs
    
    // TODO: If text is empty, return success
    
    // TODO: If pos > length, set pos = length (append to end)
    
    // TODO: Calculate text_len and new total length
    // TODO: Ensure capacity using realloc (or string_reserve if implemented)
    //       If new_length + 1 > capacity, double capacity until sufficient
    // TODO: Check if realloc/reserve failed
    
    // TODO: Shift existing characters right using memmove
    //       memmove(dest, src, count) - safe for overlapping memory
    //       Move from [pos] to [pos + text_len]
    
    // TODO: Copy text into the gap using memcpy
    
    // TODO: Update length
    
    return 0;
}

/**
 * Remove substring from start position for specified length.
 * Shifts remaining characters left.
 */
int string_remove(String *str, size_t start, size_t length) {
    // TODO: Validate inputs
    
    // TODO: If start >= str->length or length == 0, return success (nothing to remove)
    
    // TODO: Adjust length if it extends beyond string end
    
    // TODO: Shift characters left using memmove
    //       Move from [start + length] to [start]
    //       Don't forget to include the null terminator
    
    // TODO: Update str->length
    
    return 0;
}

/**
 * Clear string content (set length to 0 but keep allocated memory).
 */
void string_clear(String *str) {
    // TODO: Check if str is NULL
    
    // TODO: Set length to 0
    // TODO: Set data[0] = '\0'
}

/**
 * Create a new String by concatenating two strings.
 */
String* string_concat(String *s1, String *s2) {
    // TODO: Validate inputs
    
    // TODO: Create a new empty String
    // TODO: Check if creation failed
    
    // TODO: Append s1's data
    // TODO: Check if append failed (free result and return NULL)
    
    // TODO: Append s2's data
    // TODO: Check if append failed (free result and return NULL)
    
    // TODO: Return the result
    
    return NULL;
}

/**
 * Compare two strings lexicographically.
 * Returns 0 if equal, <0 if s1 < s2, >0 if s1 > s2.
 */
int string_compare(String *s1, String *s2) {
    // TODO: Handle NULL cases
    //       - If both NULL, return 0
    //       - If s1 NULL, return -1
    //       - If s2 NULL, return 1
    
    // TODO: Use strcmp on the data arrays
    
    return 0;
}


/* ============================================================================
 * PART 3: ADVANCED OPERATIONS
 * ============================================================================ */

/**
 * Find first occurrence of substring.
 * Returns index of first match, or -1 if not found.
 */
int string_find(String *str, const char *needle) {
    // TODO: Validate inputs
    
    // TODO: Use strstr to find needle in str->data
    // TODO: If not found, return -1
    
    // TODO: Calculate and return the index (pointer arithmetic)
    
    return -1;
}

/**
 * Extract substring starting at specified position with given length.
 * Creates and returns a new String.
 */
String* string_substring(String *str, size_t start, size_t length) {
    // TODO: Validate inputs
    
    // TODO: If start >= str->length, return empty string
    
    // TODO: Adjust length if it extends beyond string end
    
    // TODO: Create a temporary buffer (malloc)
    // TODO: Check if allocation failed
    
    // TODO: Copy substring using memcpy
    // TODO: Add null terminator
    
    // TODO: Create String from buffer
    // TODO: Free the buffer
    
    // TODO: Return the result
    
    return NULL;
}

/**
 * Split string by delimiter into array of Strings.
 * Sets count to number of tokens, returns array of String pointers.
 */
String** string_split(String *str, const char *delimiter, int *count) {
    // TODO: Validate inputs
    
    // TODO: Make a working copy of str->data (malloc + strcpy)
    // TODO: Check if allocation failed
    
    // TODO: First pass: use strtok to count tokens
    //       Save count in a variable
    
    // TODO: If no tokens found, set *count = 0, free copy, return NULL
    
    // TODO: Allocate array of String pointers
    // TODO: Check if allocation failed (free copy and return NULL)
    
    // TODO: Make another copy for second pass (strcpy)
    
    // TODO: Second pass: use strtok to extract tokens
    //       For each token:
    //       - Create String with string_create
    //       - Check if creation failed (cleanup and return NULL)
    //       - Store in result array
    
    // TODO: Free the working copy
    // TODO: Set *count to the number of tokens
    // TODO: Return the array
    
    return NULL;
}

/**
 * Join array of strings with separator.
 * Creates and returns a new String.
 */
String* string_join(String **strings, int count, const char *separator) {
    // TODO: Validate inputs
    
    // TODO: Create empty result String
    // TODO: Check if creation failed
    
    // TODO: Loop through strings array:
    //       - Append each string's data
    //       - Check if append failed (cleanup)
    //       - If not last string, append separator
    
    // TODO: Return result
    
    return NULL;
}

/**
 * Remove leading and trailing whitespace from string (modifies in place).
 */
void string_trim(String *str) {
    // TODO: Validate inputs
    // TODO: If string is empty, return
    
    // TODO: Find first non-whitespace character (use isspace)
    
    // TODO: If entire string is whitespace:
    //       - Use string_clear
    //       - Return
    
    // TODO: Find last non-whitespace character (scan backwards)
    
    // TODO: Calculate new length
    
    // TODO: If start > 0, shift text to beginning using memmove
    
    // TODO: Update length and add null terminator
}
