#include "core/abi.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct allocator_state
{
    int allocations;
    int failures;
    int releases;
} allocator_state_t;

static void* test_allocate(void* userdata, size_t size, size_t alignment)
{
    allocator_state_t* state = (allocator_state_t*)userdata;
    state->allocations++;
    if (state->failures > 0)
    {
        state->failures--;
        return NULL;
    }
    (void)size;
    (void)alignment;
    return (void*)0x1000;
}

static void* test_reallocate(void* userdata, void* ptr, size_t size, size_t alignment)
{
    (void)userdata;
    (void)size;
    (void)alignment;
    return ptr;
}

static void test_release(void* userdata, void* ptr)
{
    allocator_state_t* state = (allocator_state_t*)userdata;
    state->releases++;
    (void)ptr;
}

typedef struct sink_state
{
    int reports;
    abi_status_t last_status;
    abi_severity_t last_severity;
    uint32_t last_module;
} sink_state_t;

static void record_diagnostic(void* userdata, const abi_diagnostic_record_t* record)
{
    sink_state_t* state = (sink_state_t*)userdata;
    state->reports++;
    state->last_status = record->status;
    state->last_severity = record->severity;
    state->last_module = record->module_id;
}

int main(void)
{
    allocator_state_t alloc_state = {0, 1, 0};
    abi_allocator_t allocator = {0};
    allocator.header.abi_version = ABI_MAKE_VERSION(1, 0, 0);
    allocator.header.struct_size = (uint32_t)sizeof(allocator);
    allocator.userdata = &alloc_state;
    allocator.allocate = test_allocate;
    allocator.reallocate = test_reallocate;
    allocator.release = test_release;

    assert(abi_header_compatible(&allocator.header, ABI_MAKE_VERSION(1, 0, 0), sizeof(allocator)));
    void* first = allocator.allocate(allocator.userdata, 64, 8);
    assert(first == NULL);
    assert(alloc_state.allocations == 1 && alloc_state.failures == 0);
    void* second = allocator.allocate(allocator.userdata, 64, 8);
    assert(second != NULL);
    assert(alloc_state.allocations == 2 && alloc_state.failures == 0);
    allocator.release(allocator.userdata, second);
    assert(alloc_state.releases == 1);

    sink_state_t sink_state = {0, ABI_STATUS_OK, ABI_SEVERITY_TRACE, 0};
    abi_diagnostic_sink_t sink = {0};
    sink.header.abi_version = ABI_MAKE_VERSION(1, 0, 0);
    sink.header.struct_size = (uint32_t)sizeof(sink);
    sink.userdata = &sink_state;
    sink.report = record_diagnostic;

    abi_diagnostic_record_t record = {0};
    record.header.abi_version = ABI_MAKE_VERSION(1, 0, 0);
    record.header.struct_size = (uint32_t)sizeof(record);
    record.severity = ABI_SEVERITY_ERROR;
    record.status = ABI_STATUS_OUT_OF_MEMORY;
    record.module_id = 42;
    record.message = "injected failure";
    abi_diagnostic_emit(&sink, &record);
    assert(sink_state.reports == 1);
    assert(sink_state.last_status == ABI_STATUS_OUT_OF_MEMORY);
    assert(sink_state.last_severity == ABI_SEVERITY_ERROR);
    assert(sink_state.last_module == 42);

    abi_diagnostic_emit(NULL, &record);
    abi_diagnostic_emit(&sink, NULL);
    assert(sink_state.reports == 1);

    printf("CORE_CONTRACT_OK alloc_failures=1 allocs=%d releases=%d diagnostics=%d\n",
           alloc_state.allocations, alloc_state.releases, sink_state.reports);
    return 0;
}
