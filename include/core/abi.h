#pragma once

/* Shared C11 ABI primitives. Public data is deliberately fixed-width and
 * layout-tested; no compiler C++ ABI, STL, exceptions or RTTI crosses a
 * module boundary. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define ABI_MAJOR_SHIFT 16U
#define ABI_MINOR_SHIFT 8U
#define ABI_MAJOR_MASK 0xFFFF0000U
#define ABI_MINOR_MASK 0x0000FF00U
#define ABI_PATCH_MASK 0x000000FFU
#define ABI_MAKE_VERSION(major, minor, patch) \
    (((uint32_t)(major) << ABI_MAJOR_SHIFT) | ((uint32_t)(minor) << ABI_MINOR_SHIFT) | (uint32_t)(patch))

typedef struct abi_header
{
    uint32_t abi_version;
    uint32_t struct_size;
} abi_header_t;

typedef enum abi_status
{
    ABI_STATUS_OK = 0,
    ABI_STATUS_INVALID_ARGUMENT = 1,
    ABI_STATUS_INVALID_STATE = 2,
    ABI_STATUS_OUT_OF_MEMORY = 3,
    ABI_STATUS_BUFFER_TOO_SMALL = 4,
    ABI_STATUS_NOT_FOUND = 5,
    ABI_STATUS_IO_ERROR = 6,
    ABI_STATUS_UNSUPPORTED = 7,
    ABI_STATUS_CORRUPT_DATA = 8,
    ABI_STATUS_INTERNAL_ERROR = 9,
    ABI_STATUS_CANCELLED = 10
} abi_status_t;

typedef struct abi_handle
{
    uint32_t index;
    uint32_t generation;
} abi_handle_t;

typedef struct abi_allocator
{
    abi_header_t header;
    void* userdata;
    void* (*allocate)(void* userdata, size_t size, size_t alignment);
    void* (*reallocate)(void* userdata, void* ptr, size_t size, size_t alignment);
    void (*release)(void* userdata, void* ptr);
} abi_allocator_t;

typedef enum abi_severity
{
    ABI_SEVERITY_TRACE = 0,
    ABI_SEVERITY_DEBUG = 1,
    ABI_SEVERITY_INFO = 2,
    ABI_SEVERITY_WARN = 3,
    ABI_SEVERITY_ERROR = 4
} abi_severity_t;

typedef struct abi_diagnostic_record
{
    abi_header_t header;
    abi_severity_t severity;
    abi_status_t status;
    uint32_t module_id;
    uint32_t source_line;
    uint64_t correlation_id;
    const char* message;
    const char* source_file;
} abi_diagnostic_record_t;

typedef void (*abi_diagnostic_report_fn)(void* userdata, const abi_diagnostic_record_t* record);

typedef struct abi_diagnostic_sink
{
    abi_header_t header;
    void* userdata;
    abi_diagnostic_report_fn report;
} abi_diagnostic_sink_t;

static inline uint32_t abi_version_major(uint32_t version)
{
    return (version & ABI_MAJOR_MASK) >> ABI_MAJOR_SHIFT;
}

static inline uint32_t abi_version_minor(uint32_t version)
{
    return (version & ABI_MINOR_MASK) >> ABI_MINOR_SHIFT;
}

static inline uint32_t abi_version_patch(uint32_t version)
{
    return version & ABI_PATCH_MASK;
}

/* A consumer accepts records with the same major version and at least the
 * minimum compiled size. Newer minors append fields; unknown trailing bytes
 * are ignored. */
static inline int abi_header_compatible(const abi_header_t* header, uint32_t expected_version,
                                        uint32_t minimum_size)
{
    if (header == NULL)
    {
        return 0;
    }
    return abi_version_major(header->abi_version) == abi_version_major(expected_version) &&
           header->struct_size >= minimum_size && header->struct_size >= sizeof(abi_header_t);
}

static inline void abi_diagnostic_emit(const abi_diagnostic_sink_t* sink,
                                       const abi_diagnostic_record_t* record)
{
    if (sink != NULL && sink->report != NULL && record != NULL)
    {
        sink->report(sink->userdata, record);
    }
}

#ifdef __cplusplus
}
#endif
