#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "cpLockOn.h"
#include "ctl_typetraits.h"

// Forward declarations
class uDDOModel;
class uHuman;

// Declarations
namespace ctl { namespace detail { class basic_storageArray; } }
template <typename T, long unsigned int ELEMENT_NUM> class MtTypedStorageArray;
namespace ctl { namespace detail { template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE> class storageArray; } }

// Type aliases from DWARF
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

namespace ctl {
    namespace detail {
        class basic_storageArray
        {
        public:
            basic_storageArray();
            basic_storageArray(const ctl::detail::basic_storageArray&);
        };
    }  // namespace detail
}  // namespace ctl

namespace ctl {
    namespace detail {
        template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
        class storageArray : public ctl::detail::basic_storageArray
        {
            friend class ::uDDOModel;
            friend class ::uHuman;
        public:
            storageArray();
            void fill(u8 value);
            T& operator[](size_t index);
        protected:
            void validate();
            size_t getElementNum() const;
            T* getBuffer();
            size_t getSizeBuffer() const;
            const T* getBuffer() const;
        private:
            T mBuffer[ELEMENT_NUM];  // offset: 0x0
        };
    }  // namespace detail
}  // namespace ctl

template <>
class MtTypedStorageArray<cpLockOn::cLockOnTarget, 16> : public ctl::detail::storageArray<cpLockOn::cLockOnTarget*, 16, 16384, 65536>
{
    friend class uDDOModel;
    friend class uHuman;
public:
    using container_type = ctl::traits::add_pointer<cpLockOn::cLockOnTarget>::type;
public:
    MtTypedStorageArray();
    ~MtTypedStorageArray();
    bool isAutoDelete() const;
    void add(container_type pobj);
    void clear(bool dummy);
    void deleteAll(bool dummy);
    container_type& at(size_t index);
    u32 length() const;
    u32 capacity() const;
protected:
    size_t mBufferPt;  // offset: 0x80
    bool mAutoDelete;  // offset: 0x88
};

template <>
class MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> : public ctl::detail::storageArray<cpLockOn::cLockOnTarget*, 32, 16384, 65536>
{
    friend class uDDOModel;
    friend class uHuman;
public:
    using container_type = ctl::traits::add_pointer<cpLockOn::cLockOnTarget>::type;
public:
    MtTypedStorageArray();
    ~MtTypedStorageArray();
    bool isAutoDelete() const;
    void add(container_type pobj);
    void clear(bool dummy);
    void deleteAll(bool dummy);
    void erase(u32 index);
    container_type& at(size_t index);
    u32 length() const;
    u32 size() const;
    u32 capacity() const;
    void insert(container_type pobj, u32 index);
protected:
    size_t mBufferPt;  // offset: 0x100
    bool mAutoDelete;  // offset: 0x108
};

template <>
class MtTypedStorageArray<uDDOModel, 8> : public ctl::detail::storageArray<uDDOModel*, 8, 16384, 65536>
{
    friend class uDDOModel;
    friend class uHuman;
public:
    using container_type = ctl::traits::add_pointer<uDDOModel>::type;
public:
    MtTypedStorageArray();
    ~MtTypedStorageArray();
    bool isAutoDelete() const;
    void add(container_type pobj);
    void clear(bool dummy);
    void deleteAll(bool dummy);
    void erase(u32 index);
    container_type& at(size_t index);
    const container_type& at(size_t index) const;
    u32 length() const;
    u32 capacity() const;
protected:
    size_t mBufferPt;  // offset: 0x40
    bool mAutoDelete;  // offset: 0x48
};

#include <string.h>
inline ctl::detail::basic_storageArray::basic_storageArray() {
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 16>::add(MtTypedStorageArray<cpLockOn::cLockOnTarget, 16>::container_type pobj) {
    if (length() < 16) {
        this->getBuffer()[mBufferPt++] = pobj;
    }
}

inline u32 MtTypedStorageArray<cpLockOn::cLockOnTarget, 16>::length() const {
    return mBufferPt;
}

inline MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::MtTypedStorageArray() : mBufferPt(0), mAutoDelete(false) {
}

inline MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::~MtTypedStorageArray() {
    if (isAutoDelete()) {
        deleteAll(true);
    }
}

inline bool MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::isAutoDelete() const {
    return mAutoDelete;
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::add(MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::container_type pobj) {
    if (length() < capacity()) {
        getBuffer()[mBufferPt++] = pobj;
    }
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::clear(bool dummy) {
    mBufferPt = 0;
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::deleteAll(bool dummy) {
    for (u32 i = 0; i < length(); i++) {
        delete getBuffer()[i];
    }
    clear(dummy);
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::erase(u32 index) {
    if (isAutoDelete()) {
        delete getBuffer()[index];
    }
    for (u32 i = index + 1; i < length(); i++) {
        getBuffer()[i - 1] = getBuffer()[i];
    }
    mBufferPt--;
}

inline u32 MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::length() const {
    return static_cast<u32>(mBufferPt);
}

inline u32 MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::size() const {
    return length();
}

inline u32 MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::capacity() const {
    // unproven
    return static_cast<u32>(getElementNum());
}

inline void MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::insert(MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>::container_type pobj, u32 index) {
    if (getBuffer()[index] == nullptr) {
        getBuffer()[index] = pobj;
    } else {
        const u32 olen = length();
        const u32 lnum = olen - index;
        add(nullptr);
        for (u32 i = 0; i < lnum; i++) {
            const u32 target = olen - i;
            getBuffer()[target] = getBuffer()[target - 1];
        }
        getBuffer()[index] = pobj;
    }
}

inline MtTypedStorageArray<uDDOModel, 8>::MtTypedStorageArray() : mBufferPt(0), mAutoDelete(false) {
}

inline bool MtTypedStorageArray<uDDOModel, 8>::isAutoDelete() const {
    return mAutoDelete;
}

inline void MtTypedStorageArray<uDDOModel, 8>::clear(bool dummy) {
    mBufferPt = 0;
}

inline u32 MtTypedStorageArray<uDDOModel, 8>::length() const {
    return mBufferPt;
}

template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline T& ctl::detail::storageArray<T, ELEMENT_NUM, WARN_SIZE, ERR_SIZE>::operator[](size_t index) {
    return mBuffer[index];
}

template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline T* ctl::detail::storageArray<T, ELEMENT_NUM, WARN_SIZE, ERR_SIZE>::getBuffer() {
    return mBuffer;
}

template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline size_t ctl::detail::storageArray<T, ELEMENT_NUM, WARN_SIZE, ERR_SIZE>::getElementNum() const {
    return ELEMENT_NUM;
}

template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline ctl::detail::storageArray<T, ELEMENT_NUM, WARN_SIZE, ERR_SIZE>::storageArray() {
    fill(0xED);
}

template <typename T, long unsigned int ELEMENT_NUM, long unsigned int WARN_SIZE, long unsigned int ERR_SIZE>
inline void ctl::detail::storageArray<T, ELEMENT_NUM, WARN_SIZE, ERR_SIZE>::fill(u8 value) {
    memset(mBuffer, value, sizeof(T) * ELEMENT_NUM);
}
