// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nGraphComponent.h"
#include "../MT/MtCRC.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtOscillator.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtVariable.h"
#include "cDraw.h"
#include "cResource.h"
#include "nDrawResource.h"
#include "rTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nGraphComponent::Add::getDTI() const {
    return nGraphComponent::Add::DTI;
}

nGraphComponent::Add::~Add() {
}

void nGraphComponent::Add::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    MtVariable aa(0.0f);
    MtVariable bb(0.0f);
    if (mInputA.getEdge() != nullptr) {
        mInputA.getEdge()->move(delta_time);
        aa = mInputA.getEdge()->getResult();
    }
    if (mInputB.getEdge() != nullptr) {
        mInputB.getEdge()->move(delta_time);
        bb = mInputB.getEdge()->getResult();
    }
    mValue = aa + bb;
    if (mOutput.getEdge() != nullptr) {
        mOutput.getEdge()->setResult(mValue);
    }
}

void nGraphComponent::Add::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Add::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Add::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 1u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Add::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Add::createPortList() {
    mPortList.add(&mInputA, "mInputA", ::MtCRC::getCRC("mInputA", 0xFFFFFFFFu));
    mPortList.add(&mInputB, "mInputB", ::MtCRC::getCRC("mInputB", 0xFFFFFFFFu));
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Add::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Add(MtVariable::UINT);
}

nGraphComponent::BaseMap::~BaseMap() {
    if (mpBaseMap != nullptr) {
        mpBaseMap->release();
        mpBaseMap = nullptr;
    }
}

nGraphComponent::Color::~Color() {
}

nGraphComponent::Div::~Div() {
}

nGraphComponent::Filter::~Filter() {
}

nGraphComponent::Mul::~Mul() {
}

nGraphComponent::Oscillator::~Oscillator() {
}

nGraphComponent::Sub::~Sub() {
}

nGraphComponent::Variable::~Variable() {
}

const MtDTI& nGraphComponent::Base::getDTI() const {
    return nGraphComponent::Base::DTI;
}

nGraphComponent::Base::~Base() {
    if (mListAttr.mpList != nullptr) {
        mListAttr.mpList->detachComponent(this);
    }
}

MtUI* nGraphComponent::Base::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Base::createProperty(MtPropertyList& prop_list) {
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mType", &mType, 1u, 0u);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mObjectListID", &mObjectListID, 1u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Base::createGraphUI() {
    return nullptr;
}

MtObject* nGraphComponent::Base::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& nGraphComponent::BaseMap::getDTI() const {
    return nGraphComponent::BaseMap::DTI;
}

void nGraphComponent::BaseMap::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    if (mInFunc.mpEdge == nullptr) {
        return;
    }
    mInFunc.mpEdge->move(delta_time);
}

__attribute__((weak)) void nGraphComponent::BaseMap::draw(cDraw* p_draw) {
    DDON_STUB("nGraphComponent::BaseMap::draw")
    /* stub */
}

MtUI* nGraphComponent::BaseMap::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::BaseMap::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mpBaseMap", "resource", static_cast<void*>(&mpBaseMap), 0u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::BaseMap::createGraphUI() {
    return nullptr;
}

void nGraphComponent::BaseMap::createPortList() {
    mPortList.add(&mInFunc, "mInFunc", ::MtCRC::getCRC("mInFunc", 0xFFFFFFFFu));
    mPortList.add(&mOutFunc, "mOutFunc", ::MtCRC::getCRC("mOutFunc", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::BaseMap::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::BaseMap;
}

const MtDTI& nGraphComponent::Color::getDTI() const {
    return nGraphComponent::Color::DTI;
}

nGraphComponent::Color::Color() : nGraphComponent::Base(NODE), mColor(MtColor::Black), mInputR(Port::INPUT), mInputG(Port::INPUT), mInputB(Port::INPUT), mInputA(Port::INPUT), mOutput(Port::OUTPUT) {
    createPortList();
}

__attribute__((weak)) void nGraphComponent::Color::move(f32 delta_time) {
    DDON_STUB("nGraphComponent::Color::move")
    /* stub */
}

void nGraphComponent::Color::draw(cDraw* p_draw) {
    if (!mEnable) {
        return;
    }
    if (mInputR.mpEdge != nullptr) {
        mInputR.mpEdge->draw(p_draw);
    }
    if (mInputG.mpEdge != nullptr) {
        mInputG.mpEdge->draw(p_draw);
    }
    if (mInputB.mpEdge != nullptr) {
        mInputB.mpEdge->draw(p_draw);
    }
    if (mInputA.mpEdge == nullptr) {
        return;
    }
    mInputA.mpEdge->draw(p_draw);
}

MtUI* nGraphComponent::Color::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Color::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Color::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Color::createPortList() {
    mPortList.add(&mInputR, "mInputR", ::MtCRC::getCRC("mInputR", 0xFFFFFFFFu));
    mPortList.add(&mInputG, "mInputG", ::MtCRC::getCRC("mInputG", 0xFFFFFFFFu));
    mPortList.add(&mInputB, "mInputB", ::MtCRC::getCRC("mInputB", 0xFFFFFFFFu));
    mPortList.add(&mInputA, "mInputA", ::MtCRC::getCRC("mInputA", 0xFFFFFFFFu));
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Color::MyDTI::newInstance() const {
    return new (16u) ::nGraphComponent::Color;
}

const MtDTI& nGraphComponent::Div::getDTI() const {
    return nGraphComponent::Div::DTI;
}

void nGraphComponent::Div::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    MtVariable aa(0.0f);
    MtVariable bb(1.0f);
    if (mInputA.getEdge() != nullptr) {
        mInputA.getEdge()->move(delta_time);
        aa = mInputA.getEdge()->getResult();
    }
    if (mInputB.getEdge() != nullptr) {
        mInputB.getEdge()->move(delta_time);
        bb = mInputB.getEdge()->getResult();
    }
    mValue = aa / bb;
    if (mOutput.getEdge() != nullptr) {
        mOutput.getEdge()->setResult(mValue);
    }
}

void nGraphComponent::Div::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Div::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Div::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 3u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Div::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Div::createPortList() {
    mPortList.add(&mInputA, "mInputA", ::MtCRC::getCRC("mInputA", 0xFFFFFFFFu));
    mPortList.add(&mInputB, "mInputB", ::MtCRC::getCRC("mInputB", 0xFFFFFFFFu));
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Div::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Div(MtVariable::UINT);
}

const MtDTI& nGraphComponent::Edge::getDTI() const {
    return nGraphComponent::Edge::DTI;
}

void nGraphComponent::Edge::move(f32 delta_time) {
    if (mpObject1 == nullptr) {
        return;
    }
    mpObject1->move(delta_time);
}

void nGraphComponent::Edge::draw(cDraw* p_draw) {
    if (mpObject1 == nullptr) {
        return;
    }
    mpObject1->draw(p_draw);
}

MtUI* nGraphComponent::Edge::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Edge::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
}

nGraphComponent::UIEntity* nGraphComponent::Edge::createGraphUI() {
    return nullptr;
}

__attribute__((weak)) MtObject* nGraphComponent::Edge::MyDTI::newInstance() const {
    DDON_STUB("nGraphComponent::Edge::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nGraphComponent::Filter::getDTI() const {
    return nGraphComponent::Filter::DTI;
}

void nGraphComponent::Filter::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    if (mInputColor.mpEdge != nullptr) {
        mInputColor.mpEdge->move(delta_time);
    }
    if (mFunction.mpEdge == nullptr) {
        return;
    }
    mFunction.mpEdge->move(delta_time);
}

__attribute__((weak)) void nGraphComponent::Filter::draw(cDraw* p_draw) {
    DDON_STUB("nGraphComponent::Filter::draw")
    /* stub */
}

MtUI* nGraphComponent::Filter::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Filter::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Filter::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Filter::createPortList() {
    mPortList.add(&mInputColor, "mInputColor", ::MtCRC::getCRC("mInputColor", 0xFFFFFFFFu));
    mPortList.add(&mFunction, "mFunction", ::MtCRC::getCRC("mFunction", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Filter::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Filter;
}

void nGraphComponent::List::destroyAll() {
    // Approximate from the ELF
    if (mpFirst != nullptr) {
        for (nGraphComponent::Base* temp = mpFirst;;) {
            nGraphComponent::Base* t0 = temp->mListAttr.mpNext;
            delete temp;
            if (t0 != nullptr) {
                temp = t0;
            } else {
                break;
            }
        }
    }
    mNumOfComponent = 0;
    mpOutput = nullptr;
    mpLast = nullptr;
    mpFirst = nullptr;
}

void nGraphComponent::List::rebuildListID() {
    if (mpFirst != nullptr) {
        nGraphComponent::Base* pc = mpFirst;
        for (unsigned int i0_1 = 1;;) {
            pc->mObjectListID = i0_1;
            if (pc->mListAttr.mpNext != nullptr) {
                pc = pc->mListAttr.mpNext;
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
}

nGraphComponent::Base* nGraphComponent::List::createComponent(const MtDTI& dti) {
    nGraphComponent::Base* pc = static_cast<nGraphComponent::Base*>(dti.newInstance());
    pc->mListAttr.mpList = this;
    nGraphComponent::Base* t0 = mpLast;
    if (t0 != nullptr) {
        t0->mListAttr.mpNext = pc;
        pc->mListAttr.mpPrev = t0;
        mpLast = pc;
        mNumOfComponent = mNumOfComponent + 1u;
        if (mpOutput == nullptr) {
            if (pc->mType == 2) {
                mpOutput = mpLast;
                return mpOutput;
            }
        }
        return mpLast;
    } else {
        mpLast = pc;
        mpFirst = mpLast;
        mNumOfComponent = mNumOfComponent + 1u;
        if (mpOutput == nullptr) {
            if (pc->mType == 2) {
                mpOutput = mpFirst;
                return mpOutput;
            }
        }
        return mpFirst;
    }
}

const MtDTI& nGraphComponent::Mul::getDTI() const {
    return nGraphComponent::Mul::DTI;
}

void nGraphComponent::Mul::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    MtVariable aa(0.0f);
    MtVariable bb(0.0f);
    if (mInputA.getEdge() != nullptr) {
        mInputA.getEdge()->move(delta_time);
        aa = mInputA.getEdge()->getResult();
    }
    if (mInputB.getEdge() != nullptr) {
        mInputB.getEdge()->move(delta_time);
        bb = mInputB.getEdge()->getResult();
    }
    mValue = aa * bb;
    if (mOutput.getEdge() != nullptr) {
        mOutput.getEdge()->setResult(mValue);
    }
}

void nGraphComponent::Mul::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Mul::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Mul::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 3u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Mul::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Mul::createPortList() {
    mPortList.add(&mInputA, "mInputA", ::MtCRC::getCRC("mInputA", 0xFFFFFFFFu));
    mPortList.add(&mInputB, "mInputB", ::MtCRC::getCRC("mInputB", 0xFFFFFFFFu));
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Mul::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Mul(MtVariable::UINT);
}

const MtDTI& nGraphComponent::Oscillator::getDTI() const {
    return nGraphComponent::Oscillator::DTI;
}

__attribute__((weak)) void nGraphComponent::Oscillator::move(f32 delta_time) {
    DDON_STUB("nGraphComponent::Oscillator::move")
    /* stub */
}

void nGraphComponent::Oscillator::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Oscillator::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Oscillator::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mOscillator", &mOscillator, 0u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Oscillator::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Oscillator::createPortList() {
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

__attribute__((weak)) MtObject* nGraphComponent::Oscillator::MyDTI::newInstance() const {
    DDON_STUB("nGraphComponent::Oscillator::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void nGraphComponent::PortList::add(nGraphComponent::Port* p_port, MT_CTSTR name, u32 crc) {
    DDON_STUB("nGraphComponent::PortList::add")
    /* stub */
}

const MtDTI& nGraphComponent::Sub::getDTI() const {
    return nGraphComponent::Sub::DTI;
}

void nGraphComponent::Sub::move(f32 delta_time) {
    if (!mEnable) {
        return;
    }
    MtVariable aa(0.0f);
    MtVariable bb(0.0f);
    if (mInputA.getEdge() != nullptr) {
        mInputA.getEdge()->move(delta_time);
        aa = mInputA.getEdge()->getResult();
    }
    if (mInputB.getEdge() != nullptr) {
        mInputB.getEdge()->move(delta_time);
        bb = mInputB.getEdge()->getResult();
    }
    mValue = aa - bb;
    if (mOutput.getEdge() != nullptr) {
        mOutput.getEdge()->setResult(mValue);
    }
}

void nGraphComponent::Sub::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Sub::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Sub::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 3u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Sub::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Sub::createPortList() {
    mPortList.add(&mInputA, "mInputA", ::MtCRC::getCRC("mInputA", 0xFFFFFFFFu));
    mPortList.add(&mInputB, "mInputB", ::MtCRC::getCRC("mInputB", 0xFFFFFFFFu));
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Sub::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Sub(MtVariable::UINT);
}

const MtDTI& nGraphComponent::Variable::getDTI() const {
    return nGraphComponent::Variable::DTI;
}

__attribute__((weak)) void nGraphComponent::Variable::move(f32 delta_time) {
    DDON_STUB("nGraphComponent::Variable::move")
    /* stub */
}

void nGraphComponent::Variable::draw(cDraw* p_draw) {
}

MtUI* nGraphComponent::Variable::createUI(MtProperty& prop) {
    return nullptr;
}

void nGraphComponent::Variable::createProperty(MtPropertyList& prop_list) {
    this->::nGraphComponent::Base::createProperty(prop_list);
    prop_list << ::MtProperty(static_cast<MtObject*>(this), "mValue", &mValue, 0u, 0u);
}

nGraphComponent::UIEntity* nGraphComponent::Variable::createGraphUI() {
    return nullptr;
}

void nGraphComponent::Variable::createPortList() {
    mPortList.add(&mOutput, "mOutput", ::MtCRC::getCRC("mOutput", 0xFFFFFFFFu));
}

MtObject* nGraphComponent::Variable::MyDTI::newInstance() const {
    return new (16u) nGraphComponent::Variable(MtVariable::UINT);
}

inline nGraphComponent::Base::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Base::MyDTI nGraphComponent::Base::DTI("nGraphComponent::Base", &::MtObject::DTI, 64ul, 0u, 1u);

inline nGraphComponent::Edge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Edge::MyDTI nGraphComponent::Edge::DTI("nGraphComponent::Edge", &::nGraphComponent::Base::DTI, 104ul, 0u, 0u);

inline nGraphComponent::Filter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Filter::MyDTI nGraphComponent::Filter::DTI("nGraphComponent::Filter", &::nGraphComponent::Base::DTI, 144ul, 0u, 0u);

inline nGraphComponent::Color::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Color::MyDTI nGraphComponent::Color::DTI("nGraphComponent::Color", &::nGraphComponent::Base::DTI, 264ul, 0u, 0u);

inline nGraphComponent::Variable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Variable::MyDTI nGraphComponent::Variable::DTI("nGraphComponent::Variable", &::nGraphComponent::Base::DTI, 112ul, 0u, 0u);

inline nGraphComponent::Add::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Add::MyDTI nGraphComponent::Add::DTI("nGraphComponent::Add", &::nGraphComponent::Base::DTI, 192ul, 0u, 0u);

inline nGraphComponent::Sub::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Sub::MyDTI nGraphComponent::Sub::DTI("nGraphComponent::Sub", &::nGraphComponent::Base::DTI, 192ul, 0u, 0u);

inline nGraphComponent::Mul::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Mul::MyDTI nGraphComponent::Mul::DTI("nGraphComponent::Mul", &::nGraphComponent::Base::DTI, 192ul, 0u, 0u);

inline nGraphComponent::Div::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Div::MyDTI nGraphComponent::Div::DTI("nGraphComponent::Div", &::nGraphComponent::Base::DTI, 192ul, 0u, 0u);

inline nGraphComponent::Oscillator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::Oscillator::MyDTI nGraphComponent::Oscillator::DTI("nGraphComponent::Oscillator", &::nGraphComponent::Base::DTI, 168ul, 0u, 0u);

inline nGraphComponent::BaseMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nGraphComponent::BaseMap::MyDTI nGraphComponent::BaseMap::DTI("nGraphComponent::BaseMap", &::nGraphComponent::Base::DTI, 152ul, 0u, 0u);

inline nGraphComponent::Add::Add(MtVariable::Type type) : nGraphComponent::Base(OPERATOR), mValue(type), mInputA(Port::INPUT), mInputB(Port::INPUT), mOutput(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Add::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Add::DTI)->memAlloc(sz, align, ::nGraphComponent::Add::DTI.getID());
}

inline void nGraphComponent::Base::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(nGraphComponent::Base::DTI)->memFree(p_addr);
}

inline nGraphComponent::BaseMap::BaseMap() : nGraphComponent::Base(FUNCTION), mpBaseMap(nullptr), mInFunc(Port::INPUT), mOutFunc(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::BaseMap::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::BaseMap::DTI)->memAlloc(sz, align, ::nGraphComponent::BaseMap::DTI.getID());
}

inline nGraphComponent::Div::Div(MtVariable::Type type) : nGraphComponent::Base(OPERATOR), mValue(type), mInputA(Port::INPUT), mInputB(Port::INPUT), mOutput(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Div::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Div::DTI)->memAlloc(sz, align, ::nGraphComponent::Div::DTI.getID());
}

inline void nGraphComponent::Edge::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(nGraphComponent::Edge::DTI)->memFree(p_addr);
}

inline nGraphComponent::Filter::Filter() : nGraphComponent::Base(OUTPUT), mColor(MtColor::Black), mInputColor(Port::INPUT), mFunction(Port::INPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Filter::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Filter::DTI)->memAlloc(sz, align, ::nGraphComponent::Filter::DTI.getID());
}

inline void nGraphComponent::List::detachComponent(nGraphComponent::Base* p_component) {
    // unproven
    if (p_component != nullptr) {
        if (mpFirst == p_component) {
            if (mpLast == p_component) {
                mpLast = nullptr;
                mpFirst = nullptr;
                p_component->mListAttr.mpNext = nullptr;
                p_component->mListAttr.mpPrev = nullptr;
            } else {
                mpFirst = p_component->mListAttr.mpNext;
                mpFirst->mListAttr.mpPrev = nullptr;
                p_component->mListAttr.mpNext = nullptr;
                p_component->mListAttr.mpPrev = nullptr;
            }
        } else {
            if (mpLast == p_component) {
                mpLast = p_component->mListAttr.mpPrev;
                mpLast->mListAttr.mpNext = nullptr;
                p_component->mListAttr.mpNext = nullptr;
                p_component->mListAttr.mpPrev = nullptr;
            } else {
                nGraphComponent::Base* pp = p_component->mListAttr.mpPrev;
                nGraphComponent::Base* pn = p_component->mListAttr.mpNext;
                pp->mListAttr.mpNext = pn;
                pn->mListAttr.mpPrev = pp;
                p_component->mListAttr.mpNext = nullptr;
                p_component->mListAttr.mpPrev = nullptr;
            }
        }
        mNumOfComponent--;
        if (mpOutput == p_component) {
            rebuildOutput();
        }
    }
}

inline void nGraphComponent::List::rebuildOutput() {
    // unproven
    nGraphComponent::Base* pc = mpFirst;
    mpOutput = nullptr;
    while (pc != nullptr) {
        if (pc->getType() == nGraphComponent::Base::OUTPUT) {
            mpOutput = pc;
            break;
        }
        pc = pc->mListAttr.mpNext;
    }
}

inline nGraphComponent::Mul::Mul(MtVariable::Type type) : nGraphComponent::Base(OPERATOR), mValue(type), mInputA(Port::INPUT), mInputB(Port::INPUT), mOutput(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Mul::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Mul::DTI)->memAlloc(sz, align, ::nGraphComponent::Mul::DTI.getID());
}

inline nGraphComponent::Sub::Sub(MtVariable::Type type) : nGraphComponent::Base(OPERATOR), mValue(type), mInputA(Port::INPUT), mInputB(Port::INPUT), mOutput(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Sub::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Sub::DTI)->memAlloc(sz, align, ::nGraphComponent::Sub::DTI.getID());
}

inline nGraphComponent::Variable::Variable(MtVariable::Type type) : nGraphComponent::Base(VALUE), mValue(type), mOutput(Port::OUTPUT) {
    // unproven
    createPortList();
}

inline void* nGraphComponent::Variable::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Variable::DTI)->memAlloc(sz, align, ::nGraphComponent::Variable::DTI.getID());
}

