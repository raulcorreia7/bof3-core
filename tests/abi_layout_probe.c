#include "core/abi.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

_Static_assert(sizeof(abi_header_t) == 8, "abi_header_t must stay 8 bytes");
_Static_assert(offsetof(abi_header_t, abi_version) == 0, "abi_version must be first");
_Static_assert(offsetof(abi_header_t, struct_size) == 4, "struct_size must follow version");
_Static_assert(sizeof(abi_status_t) == 4, "abi_status_t must be 32-bit");
_Static_assert(sizeof(abi_handle_t) == 8, "abi_handle_t must stay 8 bytes");
_Static_assert(offsetof(abi_handle_t, generation) == 4, "generation occupies the high half");
_Static_assert(offsetof(abi_diagnostic_record_t, header) == 0, "records start with a header");
_Static_assert(offsetof(abi_allocator_t, header) == 0, "allocator tables start with a header");
_Static_assert(offsetof(abi_diagnostic_sink_t, header) == 0, "sinks start with a header");

int main(void)
{
    const uint32_t version = ABI_MAKE_VERSION(1, 3, 4);
    assert(abi_version_major(version) == 1);
    assert(abi_version_minor(version) == 3);
    assert(abi_version_patch(version) == 4);
    assert(version == 0x00010304U);

    abi_header_t v1 = {ABI_MAKE_VERSION(1, 0, 0), 12};
    abi_header_t v2 = {ABI_MAKE_VERSION(1, 1, 0), 16};
    abi_header_t wrong_major = {ABI_MAKE_VERSION(2, 0, 0), 16};
    abi_header_t too_small = {ABI_MAKE_VERSION(1, 0, 0), 11};

    assert(abi_header_compatible(&v1, version, 12));
    assert(abi_header_compatible(&v2, version, 12));
    assert(!abi_header_compatible(&v1, version, 16));
    assert(!abi_header_compatible(&wrong_major, version, 12));
    assert(!abi_header_compatible(&too_small, version, 12));
    assert(!abi_header_compatible(NULL, version, 12));

    printf("ABI_LAYOUT_OK header=%zu status=%zu handle=%zu allocator=%zu sink=%zu diagnostic=%zu\n",
           sizeof(abi_header_t), sizeof(abi_status_t), sizeof(abi_handle_t), sizeof(abi_allocator_t),
           sizeof(abi_diagnostic_sink_t), sizeof(abi_diagnostic_record_t));
    return 0;
}
