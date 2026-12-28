// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nPhysicsSort.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::Sort::SortRadix(u32* __restrict key, uintptr* __restrict address, u32* __restrict key_shelter, uintptr* __restrict address_shelter, const u32 num) {
    u32 num_element[16];
    u32 bucket_offset[16];
    u32* current_key = key;
    uintptr* current_address = address;
    u32* next_key = key_shelter;
    uintptr* next_address = address_shelter;
    for (u32 i = 0; i < 8; i++) {
        const u32 shift = i * 4;
        memset(num_element, 0, sizeof(num_element));
        for (u32 j = 0; j < num; j++) {
            const u32 radix = (current_key[j] >> shift) & 0xf;
            num_element[radix]++;
        }
        bucket_offset[0] = 0;
        for (u32 j = 1, k = 0; j < 16; j++, k++) {
            bucket_offset[j] = bucket_offset[k] + num_element[k];
        }
        memset(num_element, 0, sizeof(num_element));
        for (u32 j = 0; j < num; j++) {
            const u32 radix = (current_key[j] >> shift) & 0xf;
            const u32 output_index = bucket_offset[radix] + num_element[radix]++;
            next_key[output_index] = current_key[j];
            next_address[output_index] = current_address[j];
        }
        u32* temporary = current_key;
        current_key = next_key;
        next_key = temporary;
        uintptr* temporary_address = current_address;
        current_address = next_address;
        next_address = temporary_address;
    }
}

