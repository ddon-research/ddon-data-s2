// Reconstructed from the game's DWARF debug information.
#include <new>
#include <libime/ime_keycode.h>
#include "cInputTextKeyboardHook.h"
#include "../../generated/shared/ime_types.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cInputTextKeyboardHook::cInputTextKeyboardHook() {
}

cInputTextKeyboardHook::~cInputTextKeyboardHook() {
}

bool cInputTextKeyboardHook::onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode) {
    return false;
}

bool cInputTextKeyboardHook::OnKeyEvent(cInputTextKeyboardHook* keyboardHook, const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus) {
    bool is_stop = false;
    if ((keyboardHook != nullptr && keyboardHook->onKeyEvent(*srcKeycode)) || srcKeycode->keycode == SCE_IME_KEYCODE_TAB) {
        *outKeycode = 0;
        *outStatus &= ~1;
        is_stop = true;
    }
    return is_stop;
}

void nInputTextKeyboardHook::Keycode::init() {
    keyType = 0;
    modifierFlags = 0;
}

bool nInputTextKeyboardHook::Keycode::isValid() const {
    return keyType != 0;
}

