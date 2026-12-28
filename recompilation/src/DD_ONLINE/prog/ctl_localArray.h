#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
class _localArrayBase;
class _localArrayContainer;
template <typename T, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE> class localArray;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class _localArrayBase
{
public:
    _localArrayBase(const _localArrayContainer& container);
protected:
    _localArrayBase();
    void* getBuffer();
    u32 getSizeBuffer();
protected:
    void* mpBuffer;  // offset: 0x0
    size_t mSizeBuffer;  // offset: 0x8
};

class _localArrayContainer
{
    friend class _localArrayBase;
public:
    _localArrayContainer(void* pBuffer, size_t sizeBuffer);
private:
    void* getBuffer() const;
    size_t getSizeBuffer() const;
private:
    void* mpBuffer;  // offset: 0x0
    size_t mSizeBuffer;  // offset: 0x8
};

template <typename T, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
class localArray : public _localArrayBase
{
public:
    localArray(const _localArrayContainer& container);
    void fill(u8 value);
    T& operator[](size_t index);
protected:
    void validate();
protected:
    size_t mElementNum;  // offset: 0x10
};

inline _localArrayBase::_localArrayBase() {
}

template <typename T, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline T& localArray<T, WARN_SIZE, ERR_SIZE>::operator[](size_t index) {
    return static_cast<T*>(mpBuffer)[index];
}

template <typename T, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline localArray<T, WARN_SIZE, ERR_SIZE>::localArray(const _localArrayContainer& container) : _localArrayBase(container) {
    const u32 size = 8;
    mElementNum = getSizeBuffer() / size;
}

template <typename T, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline void localArray<T, WARN_SIZE, ERR_SIZE>::fill(u8 value) {
    memset(getBuffer(), value, getSizeBuffer());
}

inline _localArrayBase::_localArrayBase(const _localArrayContainer& container) {
    mpBuffer = container.getBuffer();
    mSizeBuffer = container.getSizeBuffer();
}

inline void* _localArrayBase::getBuffer() {
    // unproven
    return mpBuffer;
}

inline u32 _localArrayBase::getSizeBuffer() {
    // unproven
    return static_cast<u32>(mSizeBuffer);
}

inline _localArrayContainer::_localArrayContainer(void* pBuffer, size_t sizeBuffer) {
    // unproven
    mpBuffer = pBuffer;
    mSizeBuffer = sizeBuffer;
}

inline void* _localArrayContainer::getBuffer() const {
    // unproven
    return mpBuffer;
}

inline size_t _localArrayContainer::getSizeBuffer() const {
    // unproven
    return mSizeBuffer;
}
