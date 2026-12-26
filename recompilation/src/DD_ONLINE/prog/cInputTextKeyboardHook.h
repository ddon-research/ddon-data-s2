#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct SceImeKeycode;

// Declarations
class cInputTextKeyboardHook;
namespace nInputTextKeyboardHook { struct Keycode; }

// Type aliases from DWARF
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using u16 = unsigned short;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;

class cInputTextKeyboardHook
{
public:
    cInputTextKeyboardHook();
    virtual ~cInputTextKeyboardHook();
    virtual bool onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode);  // vtable slot 2
    bool onKeyEvent(const SceImeKeycode& imeKeycode);
    static bool OnKeyEvent(cInputTextKeyboardHook* keyboardHook, const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus);
};

namespace nInputTextKeyboardHook {
    struct Keycode
    {
    public:
        void init();
        bool isValid() const;
        bool isShift() const;
        bool isCtrl() const;
        bool isAlt() const;
    public:
        u16 keyType;  // offset: 0x0
        u16 modifierFlags;  // offset: 0x2
    };
}  // namespace nInputTextKeyboardHook

// Included after the classes: the generic bodies below need these complete.
#include "../../generated/shared/ime_types.h"

#include <libime/ime_keycode.h>
inline bool cInputTextKeyboardHook::onKeyEvent(const SceImeKeycode& imeKeycode) {
    const uint32_t key_code_status = imeKeycode.status;
    const uint32_t mask_shift = 0x2200;
    const uint32_t mask_ctrl = 0x1100;
    if (!(key_code_status & 1) || (key_code_status & mask_shift) || (key_code_status & mask_ctrl)) {
        return false;
    }
    u16 key_type = 0;
    const uint32_t mask_alt = 0x4400;
    if (key_code_status & mask_alt) {
        switch (imeKeycode.keycode) {
        case SCE_IME_KEYCODE_LEFTARROW:
            key_type = 0x25;
            break;
        case SCE_IME_KEYCODE_UPARROW:
            key_type = 0x26;
            break;
        case SCE_IME_KEYCODE_RIGHTARROW:
            key_type = 0x27;
            break;
        case SCE_IME_KEYCODE_DOWNARROW:
            key_type = 0x28;
            break;
        default:
            if (imeKeycode.keycode >= SCE_IME_KEYCODE_A && imeKeycode.keycode <= SCE_IME_KEYCODE_Z) {
                key_type = imeKeycode.keycode - SCE_IME_KEYCODE_A + 'A';
            }
            break;
        }
    } else {
        if (imeKeycode.keycode == SCE_IME_KEYCODE_TAB) {
            key_type = '\t';
        }
    }
    if (key_type == 0) {
        return false;
    }
    u16 modifier_flags = 0;
    if (key_code_status & mask_alt) {
        modifier_flags |= 4;
    }
    nInputTextKeyboardHook::Keycode keycode = {key_type, modifier_flags};
    return onKeyEvent(keycode);
}
