// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIFontFilter.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "nGUI.h"
#include "rGUIFont.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void cGUIFontFilter::usage() {
}

cGUIFontFilter::~cGUIFontFilter() {
}

void cGUIFontFilter::calcBufferSize(nGUI::MTAG::DRAW& dw) {
    // Approximate from the ELF
    u32 t0 = dw.totalCharNum;
    u32 t1 = getDrawCharCount();
    dw.totalVertexNum = (t0 * t1) * 4u;
    dw.totalIndexNum = ((t0 * t1) * 6u) + 0xFFFEu;
}

bool cGUIFontFilter::isValid() const {
    return true;
}

__attribute__((weak)) void cGUIFontFilter::updateDrawMTagDraw(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    DDON_STUB("cGUIFontFilter::updateDrawMTagDraw")
    /* stub */
}

__attribute__((weak)) void cGUIFontFilter::updateDrawMTagLine(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

__attribute__((weak)) void cGUIFontFilter::beginDraw(nGUI::Draw& drawObj) {
}

__attribute__((weak)) void cGUIFontFilter::endDraw(nGUI::Draw& drawObj) {
}

__attribute__((weak)) void cGUIFontFilter::executeDrawLine(nGUI::Draw& drawObj, nGUI::MTAG* pDrawMTag) {
}

bool cGUIFontFilter::isDrawFont() const {
    return true;
}

bool cGUIFontFilter::isChangeLine() const {
    return false;
}

u32 cGUIFontFilter::getDrawCharCount() const {
    return 1;
}

inline cGUIFontFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIFontFilter::MyDTI cGUIFontFilter::DTI("cGUIFontFilter", &::MtObject::DTI, 16ul, 0u, 1u);

MtObject* cGUIFontFilter::MyDTI::newInstance() const {
    return nullptr;
}

