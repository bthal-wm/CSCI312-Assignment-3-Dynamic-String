# Assignment 3: Dynamic String Library
## CSCI 312 - Principles of Programming Languages

**Due Date:** As described in Github Classroom  
**Weight:** 10% of final grade  
**Policy:** Individual work

---

## What You'll Build

A **custom string library in C** that provides automatic memory management for strings, similar to `std::string` in C++ or Python strings. Your library will handle dynamic growth, provide common string operations, and manage all memory internally.

**Focus:** Master malloc/realloc/free patterns through practical string operations.

---

## Learning Goals

✓ Master dynamic memory allocation and deallocation  
✓ Implement automatic growth strategies with realloc  
✓ Work extensively with pointers and pointer arithmetic  
✓ Handle nested memory structures (array of strings)  
✓ Practice defensive programming and error handling  
✓ Build a reusable library with a clean API

---

## Assignment Breakdown

| Part | Points | What to Build |
|------|--------|---------------|
| **1** | 25 | Core operations: create, free, append, get |
| **2** | 25 | Modification: insert, remove, clear, concat |
| **3** | 20 | Advanced: find, substring, split, join |
| **4** | 15 | Memory management: proper realloc, no leaks, error handling |
| **5** | 15 | AI-generated unit tests |

---

## The String Structure

```c
typedef struct {
    char *data;        // Dynamically allocated character array
    size_t length;     // Current string length (excluding \0)
    size_t capacity;   // Total allocated space
} String;
```

**Key Concept:** Maintain `capacity >= length + 1` (for null terminator). When capacity is exhausted, **double it** using realloc.

---

## Required Functions (15 required + 1 optional)

### Part 1: Core Operations (25 points)

```c
String* string_create(const char *initial);
// Create new string from C-string, allocate with initial capacity of 16 or length*2

void string_free(String *str);
// Free both data array and String structure

char* string_cstr(String *str);
// Return pointer to internal C-string (read-only access)

size_t string_length(String *str);
// Return current length

int string_append(String *str, const char *text);
// Add text to end, realloc if needed, return 0 on success, -1 on error
```

### Part 2: Modification Operations (25 points)

```c
int string_insert(String *str, size_t pos, const char *text);
// Insert text at position, shift existing chars right

int string_remove(String *str, size_t start, size_t length);
// Remove substring from start for length chars, shift left

void string_clear(String *str);
// Empty string but keep allocated memory

String* string_concat(String *s1, String *s2);
// Create new string combining s1 and s2

int string_compare(String *s1, String *s2);
// Return 0 if equal, <0 if s1<s2, >0 if s1>s2
```

### Part 3: Advanced Operations (20 points)

```c
int string_find(String *str, const char *needle);
// Return index of first occurrence, -1 if not found

String* string_substring(String *str, size_t start, size_t length);
// Extract substring, create new String

String** string_split(String *str, const char *delimiter, int *count);
// Split by delimiter, return array of String pointers, set count

String* string_join(String **strings, int count, const char *separator);
// Join array of strings with separator

void string_trim(String *str);
// Remove leading and trailing whitespace (modify in place)
```

### Optional Helper Function (Recommended)

```c
int string_reserve(String *str, size_t new_capacity);
// Ensure capacity is at least new_capacity, realloc if needed
// Useful for avoiding code duplication in string_append and string_insert
// Can be implemented after string_append to refactor realloc logic
```

---

## Memory Management Strategy

### Growth Pattern (Doubling)

```c
// When capacity is full:
if (str->length + extra_needed >= str->capacity) {
    size_t new_capacity = str->capacity * 2;
    while (new_capacity < str->length + extra_needed + 1) {
        new_capacity *= 2;
    }
    char *new_data = realloc(str->data, new_capacity);
    if (new_data == NULL) return -1;  // ERROR
    str->data = new_data;
    str->capacity = new_capacity;
}
```

### Critical Rules

1. **Always check malloc/realloc** for NULL return
2. **Free on errors** - clean up any allocated memory before returning error
3. **Null terminate** - ensure `data[length] = '\0'` always
4. **Validate inputs** - check for NULL pointers, invalid indices
5. **Use memmove** for overlapping memory (insert/remove operations)

---

## Example Usage

```c
int main() {
    // Create and append
    String *s = string_create("Hello");
    string_append(s, " World");
    printf("%s\n", string_cstr(s));  // "Hello World"
    
    // Insert
    string_insert(s, 5, " Beautiful");
    printf("%s\n", string_cstr(s));  // "Hello Beautiful World"
    
    // Find and remove
    int pos = string_find(s, "Beautiful ");
    if (pos >= 0) {
        string_remove(s, pos, 10);  // Remove "Beautiful "
    }
    printf("%s\n", string_cstr(s));  // "Hello World"
    
    // Split
    int count;
    String **words = string_split(s, " ", &count);
    printf("Words: %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("  [%d]: %s\n", i, string_cstr(words[i]));
        string_free(words[i]);
    }
    free(words);
    
    // Cleanup
    string_free(s);
    return 0;
}
```

---

## Project Files

```
assignment_3_dynamic_string/
├── string.h           # ✅ PROVIDED - String API (don't modify)
├── string.c           # ⚠️ TODO - Implement 15 required functions (string_reserve is optional)
└── Makefile           # ✅ PROVIDED
```

**What you'll submit:**
- `string.h`, `string.c`, `Makefile` (your implementation)
- `test_string.c` (AI-generated unit tests)
- `AI_USAGE.txt` (documentation of your AI workflow)

---

## Grading Rubric (100 points)

### Part 1: Core Operations (25 points)
- `string_create()` with proper allocation: 7 pts
- `string_free()` with complete cleanup: 5 pts
- `string_append()` with realloc: 8 pts
- `string_cstr()` and `string_length()`: 5 pts

### Part 2: Modification (25 points)
- `string_insert()` with memmove: 7 pts
- `string_remove()` with proper shifting: 7 pts
- `string_concat()`: 5 pts
- `string_clear()` and `string_compare()`: 6 pts

### Part 3: Advanced (20 points)
- `string_find()`: 4 pts
- `string_substring()`: 4 pts
- `string_split()` with array allocation: 8 pts
- `string_join()` and `string_trim()`: 4 pts

### Part 4: Memory Management (15 points)
- All malloc/realloc checked for NULL: 5 pts
- No memory leaks: 5 pts
- Proper cleanup on errors: 3 pts
- Code compiles without warnings: 2 pts

### Part 5: AI-Generated Unit Tests (15 points)
- Comprehensive unit tests (test_string.c): 12 pts
- AI_USAGE.txt with thoughtful reflection: 3 pts

**Total: 100 points**

---

## Implementation Tips

### Tip 1: Implement core operations first
Start with the simple functions (create, free, cstr, length) before moving to functions that grow capacity.

### Tip 2: Consider a helper for realloc logic (optional)
After implementing `string_append`, you may notice `string_insert` needs similar capacity-checking logic. The `string_reserve()` helper can avoid code duplication, but you can also handle realloc directly in each function.

### Tip 3: Use memmove for insert/remove
`memmove()` is safer than `memcpy()` when memory regions overlap.

### Tip 4: Split requires dynamic counting
First pass: count delimiters to know array size. Second pass: extract substrings.

### Tip 5: Test incrementally
Don't implement all functions at once. Test each function immediately after writing it.

---

## Using AI to Generate Unit Tests

**Important:** Complete your implementation FIRST, then use AI to generate comprehensive tests.

### Step 1: Generate Test Suite with AI

Once your `string.c` is fully implemented, use AI to create a thorough test suite:

**Example Prompt for ChatGPT/Claude/Copilot:**

```
I have implemented a dynamic string library in C with the following API:
[paste your string.h file]

Please create a comprehensive unit test file called test_string.c that includes:

1. Tests for all 15 required functions covering...

2. Use this test macro style:
#define TEST(name, condition) \\
    do { \\
        if (!(condition)) { \\
            fprintf(stderr, "FAIL: %s\\n", name); \\
            return 1; \\
        } else { \\
            printf("PASS: %s\\n", name); \\
        } \\
    } while(0)

3. Include a main() function that...

4. Test memory management...
```

**NOTE: The AI prompt is up to your creativity - be specific about what you want.**

### Step 2: Review and Validate

**What to do with AI-generated tests:**

1. ✅ **Save** as `test_string.c` in your project folder
2. ✅ **Read through** each test - make sure you understand what it checks
3. ✅ **Compile** with address sanitizer:
   ```bash
   gcc -Wall -Wextra -g -fsanitize=address -std=c99 -o test_string test_string.c string.c
   ```
4. ✅ **Run** the tests:
   ```bash
   ./test_string
   ```
5. ✅ **Fix failures** in YOUR `string.c` implementation (not the tests)
6. ✅ **Verify** all tests pass before submission

### Step 3: Document Your Process

Create `AI_USAGE.txt` documenting:
- What prompt you used
- What the AI generated
- What you had to modify or fix
- What edge cases the AI found that you hadn't considered
- Your reflection on using AI for testing

**Template available in `AI_USAGE_TEMPLATE.txt`**

---

## Critical Rules for AI Usage

⚠️ **DO NOT use AI to write or modify your string.c implementation**  
⚠️ **Core implementation must be YOUR work** (done before using AI)  
✅ **AI is ONLY for generating test_string.c** (after implementation complete)  
✅ **You must understand every test** AI generates  
✅ **You are responsible** for correctness of AI-generated tests

---

## Compilation and Testing

```bash
# Compile your implementation with tests
gcc -Wall -Wextra -g -fsanitize=address -std=c99 -o test_string test_string.c string.c

# Run the test suite
./test_string

# Expected output: All tests pass, no memory leaks
```

---

## Submission

**Requirements:**
- ✅ Complete `string.c` implementation BEFORE using AI
- ✅ All 15 required functions must be implemented (string_reserve is optional)
- ✅ Test suite must compile without warnings
- ✅ All tests must pass
- ✅ No memory leaks (verified with address sanitizer)
- ✅ You must be able to explain your code and the tests

---

## Common Pitfalls

1. **Not null-terminating** - Always set `data[length] = '\0'`
2. **Off-by-one in capacity** - Need space for null terminator
3. **Using memcpy instead of memmove** - Causes corruption in insert/remove
4. **Not checking realloc return** - Program crashes on large strings
5. **Leaking in split** - Must free both the array AND each String inside
6. **Integer overflow** - Check that `start + length` doesn't exceed string length

---

## FAQ

**Q: What initial capacity should string_create use?**  
A: Start with 16 or max(16, initial_length * 2). Small enough to test growth.

**Q: How do I handle empty strings?**  
A: Still allocate data (at least 1 byte for '\0'). Length = 0, capacity >= 1.

**Q: Should string_cstr allocate new memory?**  
A: No! Just return pointer to internal data. This is read-only access.

**Q: For split, who frees the array?**  
A: Caller must free each String with string_free(), then free the array itself.

---

---

## Academic Integrity

All code must be your own work. DO NOT share code. Do not use AI to generate the implementation.

---


**Good luck! This library will be useful in future C projects!**
