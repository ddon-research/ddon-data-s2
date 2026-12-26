// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIVariable.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIVarFloat::getDTI() const {
    return cGUIVarFloat::DTI;
}

void* cGUIVarFloat::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIVarFloat::cGUIVarFloat() {
    mValue = 0.0f;
    mOldValue = 0.0f;
    mInitValue = 0.0f;
    mMaxValue = 100000.0f;
    mMinValue = 0.0f;
}

MtUI* cGUIVarFloat::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIVarFloat::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Id", &mId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LoopValue", reinterpret_cast<MT_MFUNC>(&::cGUIVariable::isLoopValue), reinterpret_cast<MT_MFUNC>(&::cGUIVariable::setLoopValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MinValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::getMin), reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::setMin), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "MaxValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::getMax), reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::setMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Value", reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::get), reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::setValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "OldValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::getOld), reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::setOld), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "InitValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::getInit), reinterpret_cast<MT_MFUNC>(&::cGUIVarFloat::setInit), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

s32 cGUIVarFloat::getS32() const {
    return static_cast<int>(mValue);
}

void cGUIVarFloat::set(f32 value, bool forceUpdate) {
    if (isLoopValue()) {
        if (value < mMinValue) {
            value = mMaxValue + value - mMinValue + 1.0f;
        } else if (value > mMaxValue) {
            value = mMinValue + value - mMaxValue - 1.0f;
        }
    } else {
        value = (mMinValue > value) ? mMinValue : value;
        value = (mMaxValue < value) ? mMaxValue : value;
    }
    if (mValue != value || forceUpdate) {
        mOldValue = mValue;
        mValue = value;
        setUpdateFlag(true);
    }
}

static auto ddon_emit_0x01b73940 __attribute__((used)) = &cGUIVarFloat::get;

void cGUIVarFloat::setOld(f32 value) {
}

static auto ddon_emit_0x01b73950 __attribute__((used)) = &cGUIVarFloat::getOld;

static auto ddon_emit_0x01b73980 __attribute__((used)) = &cGUIVarFloat::setInit;

static auto ddon_emit_0x01b73970 __attribute__((used)) = &cGUIVarFloat::getInit;

static auto ddon_emit_0x01b73930 __attribute__((used)) = &cGUIVarFloat::setMax;

static auto ddon_emit_0x01b73920 __attribute__((used)) = &cGUIVarFloat::getMax;

static auto ddon_emit_0x01b73910 __attribute__((used)) = &cGUIVarFloat::setMin;

static auto ddon_emit_0x01b73900 __attribute__((used)) = &cGUIVarFloat::getMin;

void cGUIVarFloat::setValue(f32 value) {
    if ((mAttr & 2u) != 0) {
        if (mMinValue > value) {
            value = mMaxValue + value - mMinValue + 1.0f;
        } else if (value > mMaxValue) {
            value = mMinValue + value - mMaxValue + -1.0f;
        }
    } else {
        value = mMinValue > value ? mMinValue : value;
        value = mMaxValue < value ? mMaxValue : value;
    }
    if (mValue != value) {
        mOldValue = mValue;
        mValue = value;
    }
}

MtObject* cGUIVarFloat::MyDTI::newInstance() const {
    return new (16u) cGUIVarFloat;
}

const MtDTI& cGUIVarInt::getDTI() const {
    return cGUIVarInt::DTI;
}

void* cGUIVarInt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIVarInt::cGUIVarInt() {
    mValue = 0;
    mOldValue = 0;
    mInitValue = 0;
    mMaxValue = 100000;
    mMinValue = 0;
}

MtUI* cGUIVarInt::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIVarInt::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Id", &mId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LoopValue", reinterpret_cast<MT_MFUNC>(&::cGUIVariable::isLoopValue), reinterpret_cast<MT_MFUNC>(&::cGUIVariable::setLoopValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "MinValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::getMin), reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::setMin), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "MaxValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::getMax), reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::setMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Value", reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::get), reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::setValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "OldValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::getOld), reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::setOld), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "InitValue", reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::getInit), reinterpret_cast<MT_MFUNC>(&::cGUIVarInt::setInit), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void cGUIVarInt::createEventProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "increment", static_cast<MT_MFUNC>(&::cGUIVarInt::incrementForProperty), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "decrement", static_cast<MT_MFUNC>(&::cGUIVarInt::decrementForProperty), 10u);
}

const MT_CTSTR* cGUIVarInt::getEventPropertyTooltip() {
    static const MT_CTSTR tooltip[2] = {
        "現在の値を＋１する",
        "現在の値を－１する",
    };
    return tooltip;
}

s32 cGUIVarInt::getS32() const {
    return mValue;
}

void cGUIVarInt::set(s32 value, bool forceUpdate) {
    if (isLoopValue()) {
        if (value < mMinValue) {
            value = mMaxValue + value - mMinValue + 1;
        } else if (value > mMaxValue) {
            value = mMinValue + value - mMaxValue - 1;
        }
    } else {
        value = (mMinValue > value) ? mMinValue : value;
        value = (mMaxValue < value) ? mMaxValue : value;
    }
    if (mValue != value || forceUpdate) {
        mOldValue = mValue;
        mValue = value;
        setUpdateFlag(true);
    }
}

static auto ddon_emit_0x01b73800 __attribute__((used)) = &cGUIVarInt::get;

void cGUIVarInt::setOld(s32 value) {
}

static auto ddon_emit_0x01b73810 __attribute__((used)) = &cGUIVarInt::getOld;

static auto ddon_emit_0x01b73840 __attribute__((used)) = &cGUIVarInt::setInit;

static auto ddon_emit_0x01b73830 __attribute__((used)) = &cGUIVarInt::getInit;

static auto ddon_emit_0x01b737f0 __attribute__((used)) = &cGUIVarInt::setMax;

static auto ddon_emit_0x01b737e0 __attribute__((used)) = &cGUIVarInt::getMax;

static auto ddon_emit_0x01b737d0 __attribute__((used)) = &cGUIVarInt::setMin;

static auto ddon_emit_0x01b737c0 __attribute__((used)) = &cGUIVarInt::getMin;

void cGUIVarInt::setValue(s32 value) {
    if ((mAttr & 2u) != 0) {
        if (mMinValue > value) {
            value = mMaxValue + (value + 1 - mMinValue);
        } else if (mMaxValue < value) {
            value = value + mMinValue - 1 - mMaxValue;
        }
    } else {
        if (mMinValue >= value) {
            value = mMinValue;
        }
        if (mMaxValue <= value) {
            value = mMaxValue;
        }
    }
    if (mValue != value) {
        mOldValue = mValue;
        mValue = value;
    }
}

void cGUIVarInt::incrementForProperty() {
    set(mValue + 1, false);
}

void cGUIVarInt::decrementForProperty() {
    s32 t0 = mValue - 1;
    if ((mAttr & 2u) != 0) {
        if (mMinValue > t0) {
            t0 = mMaxValue + (t0 + 1 - mMinValue);
        } else if (mMaxValue < t0) {
            t0 = t0 + mMinValue - 1 - mMaxValue;
        }
    } else {
        if (mMinValue >= t0) {
            t0 = mMinValue;
        }
        if (mMaxValue <= t0) {
            t0 = mMaxValue;
        }
    }
    if (mValue != t0) {
        mOldValue = mValue;
        mValue = t0;
        mUpdate = 1;
    }
}

MtObject* cGUIVarInt::MyDTI::newInstance() const {
    return new (16u) cGUIVarInt;
}

cGUIVariable::~cGUIVariable() {
}

void cGUIVariable::createEventProperty(MtPropertyList& s) {
}

const MT_CTSTR* cGUIVariable::getEventPropertyTooltip() {
    return nullptr;
}

static auto ddon_emit_0x01b73790 __attribute__((used)) = &cGUIVariable::setLoopValue;

MtObject* cGUIVariable::MyDTI::newInstance() const {
    return nullptr;
}

cGUIVarFloat::~cGUIVarFloat() {
}

cGUIVarInt::~cGUIVarInt() {
}

inline cGUIVariable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIVariable::MyDTI cGUIVariable::DTI("cGUIVariable", &::MtObject::DTI, 24ul, 0u, 1u);

inline cGUIVarInt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIVarInt::MyDTI cGUIVarInt::DTI("cGUIVarInt", &::cGUIVariable::DTI, 48ul, 0u, 0u);

inline cGUIVarFloat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIVarFloat::MyDTI cGUIVarFloat::DTI("cGUIVarFloat", &::cGUIVariable::DTI, 48ul, 0u, 0u);

inline cGUIVariable::cGUIVariable() {
    mId = 0xffffffff;
    mAttr = 0;
    mUpdate = 0;
    mpName = nullptr;
}

