#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class cGeneralPoint;
class cStateActDodgeAction;
class cpJob06;
class cpKeyCommand;
class cpLockOnTargetManager;
class cpOmBath;
class cpOmElfSW;
class cpOmHeal;
class sGeneralPoint;

// Declarations
class cGeneralPointPtr;
template <typename T> class cGpPtr;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;

class cGeneralPointPtr
{
    friend class cStateActDodgeAction;
    friend class cpJob06;
    friend class cpKeyCommand;
    friend class cpLockOnTargetManager;
    friend class cpOmBath;
    friend class cpOmElfSW;
    friend class cpOmHeal;
    friend class sGeneralPoint;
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

inline cGeneralPointPtr::operator const cGeneralPoint *() const {
    return this->mpPtr;
}

inline cGeneralPoint* cGeneralPointPtr::get() {
    return this->mpPtr;
}
