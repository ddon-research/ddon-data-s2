#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../generated/shared/ime_types.h"
#include "sIME.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
struct SceImeEvent;
struct SceImeKeycode;
struct SceImeTextAreaProperty;
class cInputTextKeyboardHook;
namespace nIME { class CandidateDispInfo; }
namespace nIME { class InputInfo; }

// Declarations
namespace nIMEPS4 { class CandidateDispInfo; }
namespace nIMEPS4 { class InputInfo; }
class sIMEPS4;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_WCHAR = wchar_t;
using MT_CWSTR = const MT_WCHAR*;
using _Sizet = long unsigned int;
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;

namespace nIMEPS4 {
    class CandidateDispInfo : public nIME::CandidateDispInfo
    {
    public:
        CandidateDispInfo();
        virtual ~CandidateDispInfo();
        nIMEPS4::CandidateDispInfo& operator=(const nIMEPS4::CandidateDispInfo& other);
        virtual void clear();  // vtable slot 2
        virtual void setDispString(u32 dispIndex, MT_CWSTR str);  // vtable slot 3
        virtual MT_CWSTR getDispString(u32 dispIndex) const;  // vtable slot 4
        virtual u32 getDispNumMax() const;  // vtable slot 5
    private:
        MT_WCHAR mDispList[10][56];  // offset: 0x10
    };
}  // namespace nIMEPS4

namespace nIMEPS4 {
    class InputInfo : public nIME::InputInfo
    {
    public:
        InputInfo();
        virtual ~InputInfo();
        nIMEPS4::InputInfo& operator=(const nIMEPS4::InputInfo& other);
        virtual void clear();  // vtable slot 2
        virtual u32 getCaretIndex() const;  // vtable slot 3
        virtual nIME::CHARACTER_ATTRIBUTE getCharacterAttribute(u32 characterIndex) const;  // vtable slot 4
        void setParam(u32 editCaretIndex, u32 editAreaNum, const SceImeTextAreaProperty(&editAreaPropertys)[4]);
    private:
        uint32_t mEditCaretIndex;  // offset: 0x8
        uint32_t mEditAreaNum;  // offset: 0xc
        SceImeTextAreaProperty mEditAreaPropertys[4];  // offset: 0x10
    };
}  // namespace nIMEPS4

class sIMEPS4 : public sIME
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    sIMEPS4();
    virtual ~sIMEPS4();
    virtual void move();  // vtable slot 7
    virtual bool start(MT_CWSTR initialString, cInputTextKeyboardHook* keyboardHook);  // vtable slot 10
    virtual void end();  // vtable slot 11
    virtual bool confirm();  // vtable slot 12
    virtual bool cancel();  // vtable slot 13
    virtual MT_CWSTR getInputString() const;  // vtable slot 14
    virtual MT_CWSTR getConfirmString() const;  // vtable slot 15
    virtual void clearConfirmString();  // vtable slot 16
    virtual const nIME::InputInfo& refInputInfo() const;  // vtable slot 17
    virtual const nIME::CandidateDispInfo& refCandidateDispInfo() const;  // vtable slot 18
private:
    bool getConfirmString();
    void updateCandidateDispInfo();
    static void EventHandler(void* arg, const SceImeEvent* e);
    void eventHandler(const SceImeEvent* e);
    static int KeyboardFilter(const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus, void* reserved);
private:
    u64 mWork[2560];  // offset: 0x28
    MT_WCHAR mInputBuffer[2079];  // offset: 0x5028
    MT_WCHAR mConfirmBuffer[2049];  // offset: 0x6066
    MT_WCHAR mEditBuffer[2049];  // offset: 0x7068
    nIMEPS4::InputInfo mInputInfo;  // offset: 0x8070
    MT_WCHAR mCandidateBuffer[100][56];  // offset: 0x80b0
    u32 mCandidateListNum;  // offset: 0xac70
    s32 mCandidateSelectIndex;  // offset: 0xac74
    nIMEPS4::CandidateDispInfo mCandidateDispInfo;  // offset: 0xac78
public:
    static MyDTI DTI;
};

inline void* sIMEPS4::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void nIMEPS4::InputInfo::setParam(u32 editCaretIndex, u32 editAreaNum, const SceImeTextAreaProperty(&editAreaPropertys)[4]) {
    // unproven
    mEditCaretIndex = editCaretIndex;
    mEditAreaNum = editAreaNum;
    for (u32 i = 0; i < 4; ++i) { mEditAreaPropertys[i] = editAreaPropertys[i]; }
}

inline MtAllocator* sIMEPS4::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sIMEPS4::DTI);
}

inline void sIMEPS4::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sIMEPS4::DTI)->memFree(p_addr);
}
