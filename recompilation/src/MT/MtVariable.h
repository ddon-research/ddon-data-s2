#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
class MtVariable;

// Type aliases from DWARF
using f32 = float;
using s32 = int;
using u32 = unsigned int;

class MtVariable
{
public:
    enum Type
    {
        UINT = 0,
        INT = 1,
        FLOAT = 2,
        FORCEWORD = -1,
    };
public:
    MtVariable();
    MtVariable(u32 ui);
    MtVariable(s32);
    MtVariable(f32 ff);
    MtVariable(Type type);
    ~MtVariable();
    Type getType() const;
    void setType(Type type);
    MtVariable& operator=(u32 ui);
    MtVariable& operator=(s32 ii);
    MtVariable& operator=(f32 ff);
    operator unsigned int() const;
    operator int() const;
    operator float() const;
    MtVariable operator+(const MtVariable& res) const;
    MtVariable operator-(const MtVariable& res) const;
    MtVariable operator*(const MtVariable& res) const;
    MtVariable operator/(const MtVariable& res) const;
    u32 getUint() const;
    void setUint(u32);
    s32 getInt() const;
    void setInt(s32);
    f32 getFloat() const;
    void setFloat(f32);
private:
    Type mType;  // offset: 0x0
    union
    {
    public:
        u32 mUint;  // offset: 0x0
        s32 mInt;  // offset: 0x0
        f32 mFloat;  // offset: 0x0
    };  // offset: 0x4
};

inline MtVariable::MtVariable() {
}

inline MtVariable::MtVariable(u32 ui) : mType(UINT) {
    mUint = ui;
}

inline MtVariable::MtVariable(f32 ff) : mType(FLOAT) {
    // unproven
    mFloat = ff;
}

inline MtVariable::MtVariable(MtVariable::Type type) {
    // unproven
    mType = type;
    mUint = 0;
}

inline u32 MtVariable::getUint() const {
    if (mType == UINT) {
        return mUint;
    }
    if (mType == INT) {
        return mInt;
    }
    if (mType == FLOAT) {
        return mFloat;
    }
    return mUint;
}

inline MtVariable::operator float() const {
    // unproven
    switch (mType) {
    case FLOAT:
        return mFloat;
    case INT:
        return static_cast<f32>(mInt);
    case UINT:
        return static_cast<f32>(mUint);
    }
    return static_cast<f32>(mUint);
}

inline MtVariable::operator int() const {
    // unproven
    switch (mType) {
    case FLOAT:
        return static_cast<s32>(mFloat);
    case INT:
        return mInt;
    case UINT:
        return static_cast<s32>(mUint);
    }
    return mInt;
}

inline MtVariable::operator unsigned int() const {
    // unproven
    switch (mType) {
    case FLOAT:
        return static_cast<u32>(mFloat);
    case INT:
        return static_cast<u32>(mInt);
    case UINT:
        return mUint;
    }
    return mUint;
}

inline MtVariable MtVariable::operator*(const MtVariable& res) const {
    // unproven
    MtVariable ret(*this);
    if (mType == UINT) {
        ret.mUint *= static_cast<u32>(res);
    }
    if (mType == INT) {
        ret.mInt *= static_cast<s32>(res);
    }
    if (mType == FLOAT) {
        ret.mFloat *= static_cast<f32>(res);
    }
    return ret;
}

inline MtVariable MtVariable::operator+(const MtVariable& res) const {
    // unproven
    MtVariable ret(*this);
    if (mType == UINT) {
        ret.mUint += static_cast<u32>(res);
    }
    if (mType == INT) {
        ret.mInt += static_cast<s32>(res);
    }
    if (mType == FLOAT) {
        ret.mFloat += static_cast<f32>(res);
    }
    return ret;
}

inline MtVariable MtVariable::operator-(const MtVariable& res) const {
    // unproven
    MtVariable ret(*this);
    if (mType == UINT) {
        ret.mUint -= static_cast<u32>(res);
    }
    if (mType == INT) {
        ret.mInt -= static_cast<s32>(res);
    }
    if (mType == FLOAT) {
        ret.mFloat -= static_cast<f32>(res);
    }
    return ret;
}

inline MtVariable MtVariable::operator/(const MtVariable& res) const {
    // unproven
    MtVariable ret(*this);
    if (mType == UINT) {
        ret.mUint /= static_cast<u32>(res);
    }
    if (mType == INT) {
        ret.mInt /= static_cast<s32>(res);
    }
    if (mType == FLOAT) {
        ret.mFloat /= static_cast<f32>(res);
    }
    return ret;
}

inline MtVariable::~MtVariable() {
    // unproven
}
