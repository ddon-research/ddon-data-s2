#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cResource;

// Declarations
class cResPtrBase;
template <typename T> class res_ptr;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;

class cResPtrBase
{
public:
    cResPtrBase();
    ~cResPtrBase();
protected:
    void setPtr(cResource* & pDst, cResource* pRes);
    void setNative(cResource* & pDst, cResource* pRes);
    void toNative(cResource* & pDst);
    void toIntermediate(cResource* & pDst);
    void saveAs(cResource* pRes, MT_CTSTR path);
    void releasePtr(cResource* & pRes);
};

template <typename T>
class res_ptr : public cResPtrBase
{
public:
    res_ptr();
    ~res_ptr();
    void setPtr(res_ptr<T>& src);
    void setPtr(T* src);
    void releasePtr();
    T* getResPtr();
    res_ptr<T>& operator=(res_ptr<T>& src);
    res_ptr<T>& operator=(T* pRes);
    bool operator!=(res_ptr<T>& src);
    bool isResUsage() const;
    const T* getResPtr() const;
    bool isNull() const;
    res_ptr(T* src);
public:
    T* mpPtr;  // offset: 0x0
};

inline cResPtrBase::cResPtrBase() {
}

template <typename T>
inline T* res_ptr<T>::getResPtr() {
    return mpPtr;
}

template <typename T>
inline bool res_ptr<T>::isNull() const {
    return mpPtr == nullptr;
}

template <typename T>
inline bool res_ptr<T>::isResUsage() const {
    const T* p_res = mpPtr;
    if (p_res != nullptr) {
        return p_res->isUsage();
    }
    return false;
}

template <typename T>
inline bool res_ptr<T>::operator!=(res_ptr<T>& src) {
    // unproven
    return mpPtr != src.mpPtr;
}

template <typename T>
inline const T* res_ptr<T>::getResPtr() const {
    return mpPtr;
}

template <typename T>
inline res_ptr<T>::res_ptr() {
    mpPtr = nullptr;
}

template <typename T>
inline void res_ptr<T>::setPtr(T* src) {
    cResPtrBase::setPtr(reinterpret_cast<cResource*&>(mpPtr), reinterpret_cast<cResource*>(src));
}

template <typename T>
inline res_ptr<T>::res_ptr(T* src) {
    mpPtr = nullptr;
    setPtr(src);
}

template <typename T>
inline res_ptr<T>& res_ptr<T>::operator=(T* pRes) {
    setPtr(pRes);
    return *this;
}

template <typename T>
inline res_ptr<T>& res_ptr<T>::operator=(res_ptr<T>& src) {
    // unproven
    setPtr(src);
    return *this;
}

template <typename T>
inline void res_ptr<T>::releasePtr() {
    cResPtrBase::releasePtr(reinterpret_cast<cResource*&>(mpPtr));
}

template <typename T>
inline void res_ptr<T>::setPtr(res_ptr<T>& src) {
    // unproven
    setPtr(src.mpPtr);
}

template <typename T>
inline res_ptr<T>::~res_ptr() {
    releasePtr();
}

inline cResPtrBase::~cResPtrBase() {
    // unproven
}
