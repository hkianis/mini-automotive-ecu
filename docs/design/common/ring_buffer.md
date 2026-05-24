# Ring Buffer Design

## 1. Purpose

The Ring Buffer module provides a fixed-size FIFO buffer for storing and retrieving data elements in insertion order. It is intended for embedded software where deterministic execution time, bounded memory use, and avoidance of dynamic allocation are required.

This design implements the mandatory behavior defined in the high-level requirements and makes explicit the design decisions that were left open at the requirements stage.

---

## 2. Scope

### 2.1 In Scope

The first version of the module provides:

- Initialization using caller-provided storage
- Storage and retrieval of generic fixed-size elements
- FIFO behavior
- Full and empty detection
- Capacity, size, and free-space queries
- Reset behavior
- Explicit status-code-based error handling
- Deterministic single-element operations
- Reentrancy across independent ring buffer instances

### 2.2 Out of Scope

The first version does not provide:

- Dynamic memory allocation
- Dynamic resizing
- Built-in thread or interrupt synchronization
- Overwrite-on-full behavior
- Bulk read or write operations
- DMA-specific behavior
- Multi-producer or multi-consumer lock-free behavior
- Persistent storage, serialization, or file I/O

---

## 3. Design Decisions

| Decision | Selected Design | Rationale |
|---|---|---|
| Full-buffer behavior | Reject new writes when full | Prevents silent loss of unread data and keeps behavior explicit. |
| Storage ownership | Caller provides storage memory | Avoids dynamic allocation and lets the integrator control memory placement. |
| Stored data model | Generic fixed-size elements | Reuses the same module for different element types while preserving deterministic behavior. |
| Bulk operations in v1 | Not included | Keeps the first implementation small and easier to test. |
| Buffer structure visibility | Hidden from the public header | The public header exposes only an opaque/aligned handle. Internal attributes are defined only in the private header. |
| Concurrency | No internal synchronization | Keeps the core module portable and small; the caller provides protection when one instance is shared across contexts. |
| State tracking | Use `count` in addition to `read_index` and `write_index` | Allows use of the full configured capacity and makes empty/full detection explicit. |

---

## 4. Requirements Traceability

| Requirement ID | Design Coverage |
|---|---|
| REQ-RB-001 | Initialization configures storage, capacity, element size, indexes, and count. |
| REQ-RB-002 | `rb_write()` copies one element into the current write position and advances the write index. |
| REQ-RB-003 | `rb_read()` copies one element from the current read position and advances the read index. |
| REQ-RB-004 | FIFO ordering is preserved by separate circular read and write indexes. |
| REQ-RB-005 | Full state is detected using `count == capacity`; writes are rejected when full. |
| REQ-RB-006 | Empty state is detected using `count == 0`; reads fail without modifying output data. |
| REQ-RB-007 | `rb_capacity()` returns the configured capacity. |
| REQ-RB-008 | `rb_size()` returns the current number of stored elements. |
| REQ-RB-009 | `rb_free_space()` returns `capacity - count`. |
| REQ-RB-010 | `rb_reset()` resets indexes and count without erasing storage. |
| REQ-RB-011 | Read and write indexes use circular wrap-around. |
| REQ-RB-012 | Explicit status codes cover invalid and failed operations. |
| REQ-RB-013 | Pointer validation and bounded index arithmetic prevent null dereference and out-of-range access. |
| REQ-RB-019 | All basic operations execute in O(1) time. |
| REQ-RB-020 | No dynamic allocation is used. |
| REQ-RB-021 | Metadata is limited to storage pointer, capacity, element size, indexes, and count. |
| REQ-RB-022 | The design uses standard C constructs only. |
| REQ-RB-023 | The design avoids undefined behavior and supports MISRA-oriented implementation practices. |
| REQ-RB-024 | Independent ring buffer instances are reentrant. |
| REQ-RB-025 | Concurrency assumptions are documented; synchronization is caller-owned. |
| REQ-RB-026 | A clear public API is provided through the header file. |
| REQ-RB-027 | A dedicated status-code type is defined. |
| REQ-RB-028 | The ring buffer attributes shall be private to the module. |
| REQ-RB-029 | Data is copied into and out of storage. |
| REQ-RB-030 | Input data may go out of scope after a successful write. |
| REQ-RB-031 | Byte-wise copying is used for generic elements. |
| REQ-RB-032 | Unit tests shall cover all mandatory operations. |
| REQ-RB-033 | Edge-case tests shall cover all listed boundary conditions. |

| Requirement | Test Function |
|---|---|
| REQ-RB-001 | test_rb_init |
| REQ-RB-002 | test_rb_write_single_data |
| REQ-RB-003 | test_rb_read_single_data |
| REQ-RB-004 | test_rb_fifo_ordering |
| REQ-RB-005 | test_rb_full_detection, test_rb_writing_to_full_buffer |
| REQ-RB-006 | test_rb_empty_detection, test_rb_reading_from_empty_buffer |
| REQ-RB-007 | test_rb_capacity_size_queries |
| REQ-RB-008 | test_rb_size |
| REQ-RB-009 | test_rb_free_space |
| REQ-RB-010 | test_rb_reset_behavior |
| REQ-RB-011 | test_rb_repeated_wrap_around_operations |
| REQ-RB-012 | test_rb_null_pointers, test_rb_invalid_argument_handling |
| REQ-RB-013 | sanitizer build, boundary tests |
| REQ-RB-028 | compile-level check: internal attributes not accessible from public header |
| REQ-RB-029 | test_rb_fifo_ordering_with_custom_struct |
| REQ-RB-032 | all unit tests |
| REQ-RB-033 | edge-case tests |

---

## 5. High-Level Design

The module uses a caller-provided contiguous storage region interpreted as an array of fixed-size elements.

Each ring buffer instance stores:

- A pointer to the storage region
- The total element capacity
- The configured element size
- The next read index
- The next write index
- The current number of stored elements

The write index always identifies the next free element slot.  
The read index always identifies the oldest unread element slot.  
The count determines whether the buffer is empty or full.

```text
Empty state:
read_index = 0
write_index = 0
count = 0

After three successful writes:
storage:      [A] [B] [C] [ ] [ ]
read_index -> 0
write_index -> 3
count = 3
```

When an index reaches `capacity - 1`, the next advance wraps it to `0`.

---

## 6. Public Interface

### 6.1 Public Types

```c
typedef union
{
    max_align_t align;
    uint8_t storage[RING_BUFFER_STRUCT_SIZE];
} ring_buffer_t;
```

### 6.2 Public API

```c
rb_status_t rb_init(
   ring_buffer_t *rb,
   void *storage,
   size_t capacity,
   size_t element_size);

rb_status_t rb_write(
   ring_buffer_t *rb, 
   const void * data);

rb_status_t rb_read(
   ring_buffer_t *rb, 
   void *data
);

bool rb_is_empty(
   const ring_buffer_t *rb);

bool rb_is_full(
   const ring_buffer_t *rb);

size_t rb_size(
   const ring_buffer_t *rb);

size_t rb_capacity(
   const ring_buffer_t *rb);

size_t rb_free_space(
   const ring_buffer_t *rb);

rb_status_t rb_reset(
   ring_buffer_t *rb);
```

### 6.3 API Behavior Summary

| API | Behavior |
|---|---|
| `rb_init()` | Validates arguments and initializes an empty ring buffer instance. |
| `rb_write()` | Copies one configured-size element into the buffer if space exists. |
| `rb_read()` | Copies the oldest unread element out of the buffer if data exists. |
| `rb_is_empty()` | Returns whether the current stored element count is zero. |
| `rb_is_full()` | Returns whether the current stored element count equals capacity. |
| `rb_size()` | Returns the number of currently stored elements. |
| `rb_capacity()` | Returns the total configured element capacity. |
| `rb_free_space()` | Returns the number of additional elements that can be written. |
| `rb_reset()` | Restores the empty state without erasing storage memory. |

---

## 7. Internal Data Design

### 7.1 State Members

| Member | Description |
|---|---|
| `storage` | Pointer to caller-provided storage memory. Treated internally as byte-addressable memory. |
| `capacity` | Maximum number of elements that can be stored. |
| `element_size` | Size in bytes of one element. |
| `read_index` | Index of the next element to be read. |
| `write_index` | Index of the next location to be written. |
| `count` | Number of currently stored elements. |

### 7.2 State Invariants

The following conditions shall always remain true after successful initialization:

- `storage != NULL`
- `capacity > 0`
- `element_size > 0`
- `read_index < capacity`
- `write_index < capacity`
- `count <= capacity`
- Empty state: `count == 0`
- Full state: `count == capacity`

The implementation shall not access any memory outside:

```text
storage[0] ... storage[(capacity * element_size) - 1]
```

---

## 8. Functional Design

### 8.1 Initialization

`rb_init()` prepares one ring buffer instance for use.

#### Input Validation

Initialization shall fail with an explicit status code if:

- `rb == NULL`
- `storage == NULL`
- `capacity == 0`
- `element_size == 0`

#### Successful Initialization

On success, the function shall:

1. Store the provided storage pointer.
2. Store the configured capacity.
3. Store the configured element size.
4. Set `read_index` to `0`.
5. Set `write_index` to `0`.
6. Set `count` to `0`.
7. Return `RB_OK`.

After initialization, the ring buffer is empty.

---

### 8.2 Write Operation

`rb_write()` stores one complete element.

#### Preconditions

- The ring buffer shall be initialized.
- `rb` shall not be `NULL`.
- `data` shall not be `NULL`.
- The buffer shall not be full.

#### Algorithm

1. Validate pointers.
2. If the buffer is full, return `RB_ERROR_FULL`.
3. Calculate the destination byte address:

   ```text
   storage + (write_index * element_size)
   ```

4. Copy exactly `element_size` bytes from `data` to the destination.
5. Advance `write_index` circularly:

   ```text
   write_index = (write_index + 1) % capacity
   ```

6. Increment `count`.
7. Return `RB_OK`.

#### Failure Behavior

If the write fails, the module shall not modify stored data, indexes, or count.

---

### 8.3 Read Operation

`rb_read()` retrieves one complete element.

#### Preconditions

- The ring buffer shall be initialized.
- `rb` shall not be `NULL`.
- `data` shall not be `NULL`.
- The buffer shall not be empty.

#### Algorithm

1. Validate pointers.
2. If the buffer is empty, return `RB_ERROR_EMPTY`.
3. Calculate the source byte address:

   ```text
   storage + (read_index * element_size)
   ```

4. Copy exactly `element_size` bytes from the source to `data`.
5. Advance `read_index` circularly:

   ```text
   read_index = (read_index + 1) % capacity
   ```

6. Decrement `count`.
7. Return `RB_OK`.

#### Failure Behavior

If the read fails because the buffer is empty, the output memory referenced by `data` shall remain unchanged.

---

### 8.4 State Query Operations

| Function | Logic |
|---|---|
| `rb_is_empty()` | `count == 0` |
| `rb_is_full()` | `count == capacity` |
| `rb_size()` | `count` |
| `rb_capacity()` | `capacity` |
| `rb_free_space()` | `capacity - count` |

Query operations shall not modify module state.

---

### 8.5 Reset Operation

`rb_reset()` clears the logical state of the ring buffer.

On reset:

1. `read_index` shall be set to `0`.
2. `write_index` shall be set to `0`.
3. `count` shall be set to `0`.

Previously stored bytes may remain in memory, but they are no longer considered valid buffer contents.

---

## 9. Error Handling

### 9.1 Status Codes

| Status Code | Meaning |
|---|---|
| `RB_OK` | Operation completed successfully. |
| `RB_ERROR_CORRUPTED` | Buffer is courrupted. |
| `RB_ERROR_NULL_POINTER` | A required pointer argument was `NULL`. |
| `RB_ERROR_INVALID_ARGUMENT` | A non-pointer argument was invalid, such as zero capacity or zero element size during initialization. |
| `RB_ERROR_FULL` | A write was attempted while the buffer was full. |
| `RB_ERROR_EMPTY` | A read was attempted while the buffer was empty. |

### 9.2 Invalid Handle Behavior

The design requires pointer validation before dereferencing any pointer.  
For query functions, an invalid, uninitialized, or corrupted handle shall be treated the same as a safe empty/zero state: `rb_is_empty()` returns `true`, `rb_is_full()` returns `false`, and numeric queries return `0`. Recommended first-version behavior:

- `rb_is_empty(NULL)` returns `true`
- `rb_is_full(NULL)` returns `false`
- `rb_size(NULL)` returns `0`
- `rb_capacity(NULL)` returns `0`
- `rb_free_space(NULL)` returns `0`

This recommendation avoids undefined behavior, but the final policy shall be kept consistent across the API and unit tests.

---

## 10. Concurrency and Reentrancy

### 10.1 Reentrancy

The module is reentrant when different ring buffer instances are used independently because no global mutable state is required.

### 10.2 Shared Instance Access

The module does not provide internal synchronization for access to the same instance.

If one instance is accessed from:

- Multiple tasks
- Multiple threads
- Main context and interrupt context

then the caller shall provide appropriate protection.

This first-version design does not claim lock-free single-producer/single-consumer safety.

---

## 11. Timing and Memory Characteristics

### 11.1 Time Complexity

| Operation | Complexity |
|---|---|
| Initialization | O(1) |
| Single-element write | O(1) |
| Single-element read | O(1) |
| Empty/full query | O(1) |
| Size/capacity/free-space query | O(1) |
| Reset | O(1) |

The byte-copy operation itself copies exactly `element_size` bytes; therefore the control-flow cost is constant with respect to the number of stored elements.

### 11.2 Memory Usage

Per ring buffer instance, the metadata overhead is:

```text
sizeof(void *) +
5 * sizeof(size_t)
```

plus the external storage region supplied by the caller:

```text
capacity * element_size bytes
```

No dynamic memory allocation is used by the core module.

---

## 12. Data Handling

### 12.1 Copy Semantics

The module copies data into storage during write and out of storage during read.

After a successful write, the caller does not need to keep the original input object valid.

### 12.2 Alignment

Because the module supports generic elements and receives storage as `void *`, element transfers shall be implemented using byte-wise copying such as `memcpy()` rather than direct typed dereferencing. This avoids unaligned access issues in the generic implementation.

---

## 13. Boundary Conditions

The implementation and tests shall cover:

- Capacity equal to one
- Write to an empty buffer
- Read from a full buffer
- Repeated writes until full
- Repeated reads until empty
- Multiple wrap-around cycles
- Alternating read and write operations
- Reset after partial use
- Reset after full state
- Invalid initialization parameters
- Null input and output pointers

---

## 14. Test Design Considerations

### 14.1 Mandatory Unit Tests

| Test Area | Expected Verification |
|---|---|
| Initialization | Valid initialization creates an empty buffer. Invalid initialization returns explicit errors. |
| Write/read | One written element can be read back correctly. |
| FIFO behavior | Multiple elements are read in the same order as written. |
| Full detection | Buffer reports full at capacity and rejects additional writes. |
| Empty detection | Buffer reports empty after all data is read and rejects extra reads. |
| Wrap-around | Indexes wrap correctly and FIFO ordering remains correct. |
| Reset | Reset restores empty state and initial indexes. |
| Queries | Capacity, size, and free-space values remain consistent after operations. |
| Invalid arguments | Null pointers and zero configuration values are handled explicitly. |

### 14.2 Optional Feature Tests

The following tests are not required for the first version because the corresponding features are not included:

- Peek behavior
- Bulk read
- Bulk write
- Partial transfer policy
- Overwrite mode

---

## 15. Alternatives Considered

| Alternative | Reason Not Selected for v1 |
|---|---|
| Overwrite oldest item when full | Can silently discard unread data; not suitable as the default behavior for a reusable low-level module. |
| Byte-only buffer | Simpler, but less reusable than generic fixed-size elements. |
| Internal static storage | Limits flexibility and makes one storage policy mandatory for all users. |
| Opaque structure | Better encapsulation, but requires either dynamic allocation or an implementation-specific fixed object layout strategy; unnecessary for this small first version. |
| Head/tail only with one unused slot | Reduces usable capacity by one or requires an additional full flag; using `count` is clearer and uses the full configured capacity. |
| Built-in synchronization | Adds platform dependence and overhead; synchronization needs vary by integration context. |

---

## 16. Implementation Constraints

The implementation shall:

- Use standard C constructs only
- Avoid dynamic memory allocation
- Avoid null-pointer dereference
- Avoid out-of-bounds access
- Avoid signed integer overflow
- Use unsigned or size-based indexing
- Prefer explicit status codes over hidden failure behavior
- Keep helper functions file-local where practical
- Be written in a MISRA-aware style where practical

---

## 17. Future Extensions

The design can be extended later with:

- `rb_peek()`
- Bulk read and write APIs
- Optional overwrite mode
- Opaque-handle variant
- Specialized byte-buffer wrapper
- Explicit single-producer/single-consumer synchronization policy
- Compile-time configuration variants

These extensions shall be added only with corresponding requirements and tests.

---

## 18. Open Items

The following items should be finalized during implementation and documented consistently in the API:

1. The exact null-pointer policy for query functions returning `bool` or `size_t`
2. Whether `rb_reset(NULL)` shall be a no-op or changed to return a status code
3. Whether multiplication overflow in `capacity * element_size` shall be explicitly checked during initialization

Recommended answer for item 3: yes, check it during initialization if the implementation uses the product for address calculations.
