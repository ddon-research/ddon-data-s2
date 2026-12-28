#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cGeneralPoint;
class cHmFreeMagic;
class cHumanCustomDodgeBeforeBase;
class cJob06ProminentSphereControlSphere;
class cJob06ProminentSpherePreShot;
class cJob06ProminentSphereShot;
class cJob07Custom07DivineCounter01;
class cJob07Custom12CaelumMitte;
class cPlActWpnMagicBow;
class cStateActDodgeAction;
class cpJob06;
class cpKeyCommand;
class cpLockOnTargetManager;
class cpOmBath;
class cpOmElfSW;
class cpOmHeal;
class cpPawnThink;
class sGeneralPoint;
class uShlSpeed;

// Declarations
class cGeneralPointPtr;
template <typename T> class cGpPtr;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;

class cGeneralPointPtr
{
    friend class cHmFreeMagic;
    friend class cHumanCustomDodgeBeforeBase;
    friend class cJob06ProminentSphereControlSphere;
    friend class cJob06ProminentSpherePreShot;
    friend class cJob06ProminentSphereShot;
    friend class cJob07Custom07DivineCounter01;
    friend class cJob07Custom12CaelumMitte;
    friend class cPlActWpnMagicBow;
    friend class cStateActDodgeAction;
    friend class cpJob06;
    friend class cpKeyCommand;
    friend class cpLockOnTargetManager;
    friend class cpOmBath;
    friend class cpOmElfSW;
    friend class cpOmHeal;
    friend class cpPawnThink;
    friend class sGeneralPoint;
    friend class uShlSpeed;
public:
    cGeneralPointPtr();
    cGeneralPointPtr(const cGeneralPointPtr& src);
    ~cGeneralPointPtr();
    void releaseGpPtr();
    cGeneralPoint* operator=(cGeneralPoint* p);
    cGeneralPoint* operator=(const cGeneralPointPtr& ptr);
    operator cGeneralPoint *();
    operator const cGeneralPoint *() const;
    cGeneralPoint* get();
    const cGeneralPoint* get() const;
    bool operator==(const cGeneralPoint* p) const;
    bool operator!=(const cGeneralPoint* p) const;
    bool operator==(const cGeneralPointPtr&) const;
    bool operator!=(const cGeneralPointPtr& p) const;
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
protected:
    cGeneralPoint* mpPtr;  // offset: 0x0
    s32 mRefIdx;  // offset: 0x8
};

template <typename T>
class cGpPtr : protected cGeneralPointPtr
{
    friend class cPlActWpnMagicBow;
    friend class cpLockOnTargetManager;
public:
    T* operator=(T* p);
    T* get();
    T* get() const;
    bool operator==(T* p) const;
private:
    T* getPtr() const;
    void setPtr(T* ptr);
};

inline cGeneralPointPtr::operator cGeneralPoint *() {
    return this->mpPtr;
}

inline cGeneralPointPtr::operator const cGeneralPoint *() const {
    return this->mpPtr;
}

inline cGeneralPoint* cGeneralPointPtr::get() {
    return this->mpPtr;
}

template <typename T>
inline T* cGpPtr<T>::get() const {
    return getPtr();
}

template <typename T>
inline T* cGpPtr<T>::get() {
    return getPtr();
}

template <typename T>
inline T* cGpPtr<T>::getPtr() const {
    return static_cast<T*>(mpPtr);
}

template <typename T>
inline T* cGpPtr<T>::operator=(T* p) {
    setPtr(p);
    return p;
}

template <typename T>
inline bool cGpPtr<T>::operator==(T* p) const {
    return getPtr() == p;
}

template <typename T>
inline void cGpPtr<T>::setPtr(T* ptr) {
    mpPtr = const_cast<cGeneralPoint*>(static_cast<const cGeneralPoint*>(ptr));
}

inline const cGeneralPoint* cGeneralPointPtr::get() const {
    return mpPtr;
}

inline bool cGeneralPointPtr::operator!=(const cGeneralPoint* p) const {
    // unproven
    return mpPtr != p;
}

inline bool cGeneralPointPtr::operator!=(const cGeneralPointPtr& p) const {
    return mpPtr != p.mpPtr;
}

inline cGeneralPoint* cGeneralPointPtr::operator=(cGeneralPoint* p) {
    if (this->mRefIdx >= 0) {
        this->mpPtr = p;
    }
    return p;
}

inline cGeneralPoint* cGeneralPointPtr::operator=(const cGeneralPointPtr& ptr) {
    // unproven
    if (mRefIdx >= 0) {
        mpPtr = ptr.mpPtr;
    }
    return mpPtr;
}
