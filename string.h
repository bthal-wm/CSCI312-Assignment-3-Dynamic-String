#ifndef STRING_H
#define STRING_H

#include <stddef.h>

/**
 * Dynamic String structure
 * 
 * Maintains a dynamically allocated character array with automatic growth.
 * Always keeps a null terminator at data[length].
 */
typedef struct {
    char *data;        // Dynamically allocated character array
    size_t length;     // Current string length (excluding null terminator)
    size_t capacity;   // Total allocated capacity (including space for \0)
} String;


/* ============================================================================
 * PART 1: CORE OPERATIONS (30 points)
 * ============================================================================ */

/**
 * Create a new String from a C-string
 * 
 * @param initial Initial C-string content (can be NULL for empty string)
 * @return New String pointer, or NULL on allocation failure
 * 
 * Memory: Allocates String struct and data array
 * Initial capacity should be at least 16 or 2*strlen(initial), whichever is larger
 */
String* string_create(const char *initial);

/**
 * Free all memory associated with a String
 * 
 * @param str String to free (safe to pass NULL)
 * 
 * Must free both data array and String structure
 */
void string_free(String *str);

/**
 * Get C-string representation (read-only)
 * 
 * @param str String to access
 * @return Pointer to internal null-terminated character array, or NULL if str is NULL
 * 
 * WARNING: Do NOT modify the returned pointer. Do NOT free it.
 */
char* string_cstr(String *str);

/**
 * Get current length of string
 * 
 * @param str String to query
 * @return Length (number of characters, excluding null terminator), or 0 if NULL
 */
size_t string_length(String *str);

/**
 * Append text to end of string
 * 
 * @param str String to modify
 * @param text Text to append
 * @return 0 on success, -1 on error (NULL input or allocation failure)
 * 
 * Automatically grows capacity if needed using realloc
 */
int string_append(String *str, const char *text);


/* ============================================================================
 * PART 2: MODIFICATION OPERATIONS (30 points)
 * ============================================================================ */

/**
 * Insert text at specified position
 * 
 * @param str String to modify
 * @param pos Position to insert at (0 = beginning)
 * @param text Text to insert
 * @return 0 on success, -1 on error
 * 
 * Shifts existing characters to the right. If pos > length, appends to end.
 * Use memmove to handle overlapping memory safely.
 */
int string_insert(String *str, size_t pos, const char *text);

/**
 * Remove substring from string
 * 
 * @param str String to modify
 * @param start Starting position
 * @param length Number of characters to remove
 * @return 0 on success, -1 on error
 * 
 * Shifts remaining characters left. If start+length exceeds string length,
 * removes to end of string.
 */
int string_remove(String *str, size_t start, size_t length);

/**
 * Clear string content (set length to 0)
 * 
 * @param str String to clear
 * 
 * Keeps allocated memory (capacity unchanged), just resets length to 0
 */
void string_clear(String *str);

/**
 * Concatenate two strings into a new string
 * 
 * @param s1 First string
 * @param s2 Second string
 * @return New String containing s1 + s2, or NULL on error
 * 
 * Creates new String, does not modify s1 or s2
 */
String* string_concat(String *s1, String *s2);

/**
 * Compare two strings lexicographically
 * 
 * @param s1 First string
 * @param s2 Second string
 * @return 0 if equal, <0 if s1 < s2, >0 if s1 > s2
 * 
 * Uses strcmp logic on internal data
 */
int string_compare(String *s1, String *s2);


/* ============================================================================
 * PART 3: ADVANCED OPERATIONS (25 points)
 * ============================================================================ */

/**
 * Find first occurrence of substring
 * 
 * @param str String to search in
 * @param needle Substring to find
 * @return Index of first occurrence, or -1 if not found
 */
int string_find(String *str, const char *needle);

/**
 * Extract substring
 * 
 * @param str Source string
 * @param start Starting position
 * @param length Number of characters to extract
 * @return New String containing substring, or NULL on error
 * 
 * If start+length exceeds string length, extracts to end of string
 */
String* string_substring(String *str, size_t start, size_t length);

/**
 * Split string by delimiter
 * 
 * @param str String to split
 * @param delimiter Delimiter string (e.g., " " or ",")
 * @param count Output parameter: number of resulting strings
 * @return Array of String pointers, or NULL on error
 * 
 * Example: "a,b,c" split by "," returns array of 3 Strings: ["a", "b", "c"]
 * Caller must free each String AND the array itself
 */
String** string_split(String *str, const char *delimiter, int *count);

/**
 * Join array of strings with separator
 * 
 * @param strings Array of String pointers
 * @param count Number of strings in array
 * @param separator Separator string (e.g., ", ")
 * @return New String with all strings joined, or NULL on error
 * 
 * Example: ["a", "b", "c"] with ", " returns "a, b, c"
 */
String* string_join(String **strings, int count, const char *separator);

/**
 * Remove leading and trailing whitespace (in place)
 * 
 * @param str String to trim
 * 
 * Modifies string by removing spaces, tabs, newlines from beginning and end
 */
void string_trim(String *str);


/* ============================================================================
 * HELPER FUNCTION (recommended)
 * ============================================================================ */

/**
 * Ensure string has at least the specified capacity
 * 
 * @param str String to resize
 * @param new_capacity Minimum required capacity
 * @return 0 on success, -1 on allocation failure
 * 
 * If current capacity >= new_capacity, does nothing.
 * Otherwise, uses realloc to grow the data array.
 * This helper function simplifies other implementations.
 */
int string_reserve(String *str, size_t new_capacity);

#endif // STRING_H
