// The host's second forced include. The
// reconstruction's `MtStlAllocator<T>` derives from `std::allocator<T>` (DWARF) and
// declares no `rebind`, so in C++17 it inherits `std::allocator<T>::rebind`,
// which names `std::allocator<U>`. Host libstdc++ then rejects every
// container over it (`rebind_alloc<A::value_type> must be A`). The game's containers hold
// `_Wrap_alloc<MtStlAllocator< std::_Tree_node<…>>>` and `<…_List_node<…>>` (DWARF), so in the
// game the rebind of `MtStlAllocator<T>` is `MtStlAllocator<U>`. SDK 2.500's library
// prefers a member rebind too (`_Get_rebind_type`), and rebinds the reconstruction's
// class to `std::allocator<U>` (probed with its compiler), so the game's
// class had a rebind of its own that no DIE records.
//
// C++20 gets that by removing `std::allocator::rebind` (P0619): an allocator
// without a rebind of its own is rebound by replacing its first template
// argument ([allocator.traits.types]). The host cannot compile at C++20: it
// also removes `std::allocator<T>::pointer`, which the reconstruction's `pointer`
// typedef names. So here, in C++17, a rebind found in `std::allocator` through
// a base is ignored, as C++20 does. Allocators with a rebind of their own, and
// `std::allocator` itself, keep libstdc++'s rule: this specialization is
// removed for them by substitution failure. No class of the reconstruction is named or
// changed.
#pragma once

#include <bits/alloc_traits.h>

#if __cplusplus <= 201703L
// NOLINTBEGIN(bugprone-std-namespace-modification): this header exists to adjust the host
// library on purpose: the rebind above and the SDK's container layouts below.
namespace std {

// Whether `_Alloc::rebind<_Up>` is `std::allocator<value_type>`'s own member,
// found through a base of `_Alloc`.
template <typename _Alloc, typename _Up, typename = void>
struct __ddon_inherited_rebind : false_type {};

template <typename _Alloc, typename _Up>
struct __ddon_inherited_rebind<
    _Alloc, _Up,
    __void_t<typename _Alloc::template rebind<_Up>,
             typename allocator<typename _Alloc::value_type>::template rebind<_Up>>>
    : __and_<__not_<is_same<_Alloc, allocator<typename _Alloc::value_type>>>,
             is_same<typename _Alloc::template rebind<_Up>,
                     typename allocator<typename _Alloc::value_type>::template rebind<_Up>>> {};

template <template <typename, typename...> class _Template, typename _Tp, typename... _Args,
          typename _Up>
struct __allocator_traits_base::__rebind<
    _Template<_Tp, _Args...>, _Up,
    __void_t<
        typename _Template<_Tp, _Args...>::template rebind<_Up>::other,
        typename enable_if<__ddon_inherited_rebind<_Template<_Tp, _Args...>, _Up>::value>::type>>
    : __replace_first_arg<_Template<_Tp, _Args...>, _Up> {
    static_assert(
        is_same<typename __replace_first_arg<_Template<_Tp, _Args...>,
                                             typename _Template<_Tp, _Args...>::value_type>::type,
                _Template<_Tp, _Args...>>::value,
        "allocator_traits<A>::rebind_alloc<A::value_type> must be A");
};

}  // namespace std
#endif

// The SDK containers' layout. The game's
// library (SDK 2.500's Dinkumware, `_HAS_DEBUG_COMPATIBILITY` 1 in yvals.h)
// puts an 8-byte `_Container_base0::_Myproxy` at offset 0 of every container,
// so DWARF's `std::vector<T, MtStlAllocator<T>>` is 32 bytes and its map and
// set are 24, where the host's libstdc++ gives 24 and 48: 136 of the reconstruction's
// layout records differed on this host. Over
// the reconstruction's allocator, these specializations hold DWARF's members, with
// their names, types, order and offsets (the DIEs below, from the first CU
// that holds them). A specialization of a std template on a program-defined
// allocator is allowed ([namespace.std]).
//
// Their API is the one the reconstruction's units use and nothing else: the vector's
// `reserve` and its release (rGUI::setData), its `size`, `empty`, `at`,
// `push_back` and `pop_back` (rGUI::loadEnd's body) and its `operator[]`
// (uGUIMyRoomPopup, const in uStageJointCtrl), its `resize` and its move
// (sRemoteProcedure's groups), the map's `find`, `begin`, `end`, `size`, `insert`,
// `erase` and `operator[]` (sRemoteProcedure) and the set's `insert`, `erase` and `clear`
// (cRemoteProcedure, sUserManager). A member function a unit comes to call is added here, its
// storage behind these members.
//
// The SDK's containers and `<memory>` reach `<cstdio>` (`<xutility>` →
// `<utility>` → `<iosfwd>` → `<cstdio>`, orbis-clang++ -H over
// uGUIPartyList.cpp), so a unit that includes
// `MtStlAllocator.h` calls `snprintf` with no `<stdio.h>` of its own;
// libstdc++'s do not, so it is included here beside them.
#include <cstddef>
#include <cstdio>
#include <functional>
#include <map>
#include <new>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

template <typename Type>
class MtStlAllocator;

namespace std {

// `_Container_base0::_Myproxy`'s pointee (DIE 0x5d85's type); only pointed to.
struct _Container_proxy;
// The tree's node (`_Tree_val<…>::_Nodeptr` is `_Tree_node<value_type,
// _Voidptr>*`, DIE 0x17641ce); only pointed to.
template <typename _Value_type, typename _Voidptr>
struct _Tree_node;

// What a map and a set share, DWARF's `_Tree_val` over `_Container_base0`: its
// members, and behind `_Myhead` the elements, in libstdc++'s own container
// `_Host` over `std::allocator`. So the order, the balancing and the iterators
// are the library's, and the nodes are the host's, never the game's allocator's.
// The PS4's constructor allocates the head node; here the first call that needs
// an element or an iterator makes the container, so a map that no unit reaches
// allocates nothing. `_Mysize` follows it, since a body may read it by its
// offset (sRemoteProcedure::getElementNum).
template <typename _Host>
class _Ddon_tree {
public:
    using key_type = typename _Host::key_type;
    using value_type = typename _Host::value_type;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using iterator = typename _Host::iterator;
    using const_iterator = typename _Host::const_iterator;

    _Ddon_tree() = default;
    _Ddon_tree(const _Ddon_tree&) = delete;
    _Ddon_tree& operator=(const _Ddon_tree&) = delete;
    ~_Ddon_tree() { delete reinterpret_cast<_Host*>(_Myhead); }

    iterator begin() { return _Elements().begin(); }
    iterator end() { return _Elements().end(); }
    iterator find(const key_type& _Keyval) { return _Elements().find(_Keyval); }
    size_type size() const { return _Mysize; }

    pair<iterator, bool> insert(const value_type& _Val) {
        const pair<iterator, bool> _Put = _Elements().insert(_Val);
        _Mysize = _Elements().size();
        return _Put;
    }
    // A pair that `make_pair` built moves in, as the SDK's `insert(_Valty&&)` has it
    // (sRemoteProcedure::addGroup, whose value is a vector).
    template <typename _Pair,
              typename = typename enable_if<is_constructible<value_type, _Pair&&>::value>::type>
    pair<iterator, bool> insert(_Pair&& _Val) {
        const pair<iterator, bool> _Put = _Elements().insert(std::forward<_Pair>(_Val));
        _Mysize = _Elements().size();
        return _Put;
    }

    size_type erase(const key_type& _Keyval) {
        const size_type _Num = _Elements().erase(_Keyval);
        _Mysize = _Elements().size();
        return _Num;
    }

    // The head node stays, as the SDK's does (sUserManager's destructor).
    void clear() {
        if (_Myhead != nullptr) {
            _Elements().clear();
        }
        _Mysize = 0;
    }

    _Container_proxy* _Myproxy = nullptr;              // 0x00 (DIE 0x5d85)
    _Tree_node<value_type, void*>* _Myhead = nullptr;  // 0x08 (DIEs 0x17641c0, 0x6bd2)
    size_type _Mysize = 0;                             // 0x10 (DIEs 0x17641da, 0x6bee)

private:
    _Host& _Elements() {
        if (_Myhead == nullptr) {
            _Myhead = reinterpret_cast<_Tree_node<value_type, void*>*>(new _Host);
        }
        return *reinterpret_cast<_Host*>(_Myhead);
    }
};

// DIE 0x751a (`_Vector_alloc<false, _Vec_base_types<unsigned int,
// MtStlAllocator<unsigned int>>>`, 0x20, no allocator member) : 0x7582
// (`_Vector_val`, 0x20) : `_Container_base0` (0x5d7d, 0x08).
template <typename _Ty>
class vector<_Ty, MtStlAllocator<_Ty>> {
public:
    using value_type = _Ty;
    using allocator_type = MtStlAllocator<_Ty>;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = _Ty*;
    using const_pointer = const _Ty*;
    using reference = _Ty&;
    using const_reference = const _Ty&;

    vector() = default;
    // The SDK's copies the elements into storage of their count. A body that
    // returns its vector on several paths needs it
    // (uStageJointCtrl::getJointAreaList).
    vector(const vector& _Right) {
        static_assert(__is_trivially_copyable(_Ty),
                      "host vector: trivially copyable elements only");
        reserve(_Right.size());
        if (!_Right.empty()) {
            __builtin_memcpy(static_cast<void*>(_Myfirst),
                             static_cast<const void*>(_Right._Myfirst),
                             _Right.size() * sizeof(_Ty));
            _Mylast = _Myend;
        }
    }
    // The storage changes hands (`_Assign_rv`), and the other is left empty: a map's value
    // is a vector that `make_pair` built (sRemoteProcedure::addGroup).
    vector(vector&& _Right) noexcept
        : _Myfirst(_Right._Myfirst), _Mylast(_Right._Mylast), _Myend(_Right._Myend) {
        _Right._Myfirst = _Right._Mylast = _Right._Myend = nullptr;
    }
    vector& operator=(const vector&) = delete;

    // `_Tidy`: the elements end, and the storage goes back to the game's allocator.
    ~vector() {
        if (_Myfirst != nullptr) {
            _Truncate(0);
            MtStlAllocator<_Ty>().deallocate(_Myfirst, static_cast<size_type>(_Myend - _Myfirst));
        }
    }

    // Over an empty vector, the one state the units leave one in
    // (rGUI::setData, rGUI::loadEnd): no element moves. Anything else is
    // refused at run time.
    void reserve(size_type _Count) {
        if (_Myfirst != nullptr) {
            __builtin_trap();
        }
        if (_Count != 0) {
            _Myfirst = MtStlAllocator<_Ty>().allocate(_Count);
            _Mylast = _Myfirst;
            _Myend = _Myfirst + _Count;
        }
    }

    // The SDK's makes room, then value-initializes the new elements at the end
    // (sRemoteProcedure's groups grow an empty one). `reserve` refuses to move
    // elements.
    void resize(size_type _Newsize) {
        _Truncate(_Newsize);
        if (size() < _Newsize) {
            reserve(_Newsize);
            for (; _Mylast != _Myend; ++_Mylast) {
                ::new (static_cast<void*>(_Mylast)) _Ty();
            }
        }
    }

    // rGUI::loadEnd's work lists: a stack of
    // trivially copyable records, `at(size() - 1)` then `pop_back`.
    size_type size() const { return static_cast<size_type>(_Mylast - _Myfirst); }
    bool empty() const { return _Myfirst == _Mylast; }

    // The SDK's `at` calls `_Xran` (throws out_of_range) past the end; the
    // host has no exceptions, so it traps.
    reference at(size_type _Pos) {
        if (_Pos >= size()) {
            __builtin_trap();
        }
        return _Myfirst[_Pos];
    }
    const_reference at(size_type _Pos) const {
        if (_Pos >= size()) {
            __builtin_trap();
        }
        return _Myfirst[_Pos];
    }

    // The SDK's checks nothing; past the end is undefined, so the host traps.
    reference operator[](size_type _Pos) { return at(_Pos); }
    const_reference operator[](size_type _Pos) const { return at(_Pos); }

    // Grows as the SDK's `_Grow_to` does: by half the capacity, at least to
    // the count asked. The elements are trivially copyable (asserted), so
    // they move by bytes.
    void push_back(const _Ty& _Val) {
        static_assert(__is_trivially_copyable(_Ty),
                      "host vector: trivially copyable elements only");
        if (_Mylast == _Myend) {
            const size_type _Count = size() + 1;
            const size_type _Capacity = static_cast<size_type>(_Myend - _Myfirst);
            const size_type _Grown =
                _Capacity + _Capacity / 2 < _Count ? _Count : _Capacity + _Capacity / 2;
            pointer _Ptr = MtStlAllocator<_Ty>().allocate(_Grown);
            if (_Myfirst != nullptr) {
                __builtin_memcpy(static_cast<void*>(_Ptr), static_cast<const void*>(_Myfirst),
                                 size() * sizeof(_Ty));
                MtStlAllocator<_Ty>().deallocate(_Myfirst, _Capacity);
            }
            _Mylast = _Ptr + (_Count - 1);
            _Myfirst = _Ptr;
            _Myend = _Ptr + _Grown;
        }
        *_Mylast = _Val;
        ++_Mylast;
    }

    void pop_back() {
        if (empty()) {
            __builtin_trap();
        }
        --_Mylast;
    }

    _Container_proxy* _Myproxy = nullptr;  // 0x00 (DIE 0x5d85)
    pointer _Myfirst = nullptr;            // 0x08 (DIE 0x7593)
    pointer _Mylast = nullptr;             // 0x10 (DIE 0x75af)
    pointer _Myend = nullptr;              // 0x18 (DIE 0x75be)

private:
    // The elements past `_Newsize` end, the last first.
    void _Truncate(size_type _Newsize) {
        while (size() > _Newsize) {
            --_Mylast;
            _Mylast->~_Ty();
        }
    }
};

// DIE 0x1763ec5 (`map<unsigned int, unsigned int, less<unsigned int>,
// MtStlAllocator<pair<const unsigned int, unsigned int>>>`, 0x18) : `_Tree`
// : `_Tree_comp<false, …>` : `_Tree_buy` : `_Tree_alloc<false, …>` (no
// comparator or allocator member) : `_Tree_val` (0x17641b0) :
// `_Container_base0`.
template <typename _Kty, typename _Ty, typename _Pr>
class map<_Kty, _Ty, _Pr, MtStlAllocator<pair<const _Kty, _Ty>>>
    : public _Ddon_tree<map<_Kty, _Ty, _Pr>> {
public:
    using mapped_type = _Ty;
    using key_compare = _Pr;
    using allocator_type = MtStlAllocator<pair<const _Kty, _Ty>>;

    // The value of the key, a new one where the map has none (sRemoteProcedure).
    mapped_type& operator[](const _Kty& _Keyval) {
        auto _Where = this->find(_Keyval);
        if (_Where == this->end()) {
            _Where = this->insert(pair<const _Kty, _Ty>(_Keyval, _Ty())).first;
        }
        return _Where->second;
    }
};

// DIE 0x697b (`set<MtString, less<MtString>, MtStlAllocator<MtString>>`,
// 0x18) : `_Tree<_Tset_traits<…>>` and the same chain to `_Tree_val`
// (0x6bc1: `_Myhead` 0x6bd2, `_Mysize` 0x6bee) : `_Container_base0`.
template <typename _Kty, typename _Pr>
class set<_Kty, _Pr, MtStlAllocator<_Kty>> : public _Ddon_tree<set<_Kty, _Pr>> {
public:
    using key_compare = _Pr;
    using value_compare = _Pr;
    using allocator_type = MtStlAllocator<_Kty>;
};

}  // namespace std
// NOLINTEND(bugprone-std-namespace-modification)
