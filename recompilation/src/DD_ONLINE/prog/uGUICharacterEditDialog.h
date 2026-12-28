#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class rGUI;

// Declarations
class uGUICharacterEditDialog;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUICharacterEditDialog : public uGUIsMenuBase
{
public:
    class MyDTI;
    struct stInst;
    struct stObj;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stInst
    {
    public:
        cGUIInstNull* Null;  // offset: 0x0
        cGUIInstAnimation* msg_txt;  // offset: 0x8
        cGUIInstAnimation* win;  // offset: 0x10
        cGUIInstAnimation* win_frame;  // offset: 0x18
        cGUIInstNull* Null_pop;  // offset: 0x20
        cGUIInstAnimation* msg_textbox;  // offset: 0x28
        cGUIInstAnimation* msg_btn00;  // offset: 0x30
        cGUIInstNull* Null_pop02;  // offset: 0x38
        cGUIInstAnimation* win02;  // offset: 0x40
        cGUIInstAnimation* win_frame02;  // offset: 0x48
        cGUIInstAnimation* msg_txt02;  // offset: 0x50
        cGUIInstAnimation* msg_btn02;  // offset: 0x58
        cGUIInstAnimation* msg_btn03;  // offset: 0x60
        cGUIInstAnimation* msg_btn06;  // offset: 0x68
        cGUIInstAnimation* msg_btn05;  // offset: 0x70
        cGUIInstAnimation* msg_btn04;  // offset: 0x78
        cGUIInstNull* Null_pop03;  // offset: 0x80
        cGUIInstAnimation* win03;  // offset: 0x88
        cGUIInstAnimation* win_frame03;  // offset: 0x90
        cGUIInstAnimation* msg_txt03;  // offset: 0x98
        cGUIInstNull* Null_pop04;  // offset: 0xa0
        cGUIInstAnimation* win04;  // offset: 0xa8
        cGUIInstAnimation* win_frame04;  // offset: 0xb0
        cGUIInstAnimation* msg_txt04;  // offset: 0xb8
        cGUIInstAnimation* msg_list04;  // offset: 0xc0
        cGUIInstNull* Null_list;  // offset: 0xc8
        cGUIInstAnimation* mask;  // offset: 0xd0
        cGUIInstAnimation* scr_bar;  // offset: 0xd8
        cGUIInstAnimation* cursor;  // offset: 0xe0
        cGUIInstAnimation* msg_nolist;  // offset: 0xe8
        cGUIInstAnimation* m_num;  // offset: 0xf0
        cGUIInstAnimation* mouse_collision;  // offset: 0xf8
        cGUIInstAnimation* mouse_collision02;  // offset: 0x100
        cGUIInstAnimation* mouse_collision03;  // offset: 0x108
        cGUIInstAnimation* mouse_collision04;  // offset: 0x110
        cGUIInstAnimation* msg_btn07;  // offset: 0x118
    };
public:
    struct stObj
    {
    public:
        cGUIObjMessage* msg_txt_m_title;  // offset: 0x0
        cGUIObjMessage* msg_txt_m_title_jpn;  // offset: 0x8
        cGUIObjMessage* msg_txt_m_txt000;  // offset: 0x10
        cGUIObjMessage* msg_txt_m_txt00;  // offset: 0x18
        cGUIObjMessage* msg_txt_m_txt01;  // offset: 0x20
        cGUIObjMessage* msg_txt_m_txt02;  // offset: 0x28
        cGUIObjMessage* msg_txt_m_txt03;  // offset: 0x30
        cGUIObjMessage* msg_txt_m_txt04;  // offset: 0x38
        cGUIObjMessage* msg_txt_m_txt05;  // offset: 0x40
        cGUIObjMessage* msg_txt_m_txt06;  // offset: 0x48
        cGUIObjMessage* msg_txt_m_txt07;  // offset: 0x50
        cGUIObjMessage* msg_txt02_m_txt00;  // offset: 0x58
        cGUIObjMessage* msg_txt03_m_txt00;  // offset: 0x60
        cGUIObjMessage* msg_txt04_m_txt00;  // offset: 0x68
        cGUIObjMessage* msg_txt04_m_txt01;  // offset: 0x70
        cGUIObjMessage* msg_txt04_m_txt02;  // offset: 0x78
        cGUIObjMessage* msg_txt04_m_txt03;  // offset: 0x80
        cGUIObjMessage* msg_txt04_m_txt04;  // offset: 0x88
        cGUIObjMessage* fix_msg_list04_m_time;  // offset: 0x90
        cGUIObjMessage* fix_msg_list04_m_name;  // offset: 0x98
        cGUIObjMessage* fix_msg_list04_m_comment;  // offset: 0xa0
        cGUIObjMessage* msg_nolist_m_nodata;  // offset: 0xa8
        cGUIObjMessage* msg_nolist_m_lv0;  // offset: 0xb0
        cGUIObjMessage* msg_nolist_m_comment;  // offset: 0xb8
        cGUIObjMessage* m_num_m_num;  // offset: 0xc0
        cGUIObjMessage* m_num_m_sort;  // offset: 0xc8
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
    uGUICharacterEditDialog();
    virtual ~uGUICharacterEditDialog();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
protected:
    virtual void updateInit();  // vtable slot 93
    virtual void updateWait();  // vtable slot 96
    u32 evCtrlMove(cControl::Message* msg);
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
protected:
    stInst mInst;  // offset: 0x958
    stObj mObj;  // offset: 0xa78
    rGUI* mpGUIRes;  // offset: 0xb48
    cControl* mpCtrlButton;  // offset: 0xb50
    uGUIBase::cVerticalList* mpCtrlV;  // offset: 0xb58
    uGUIBase::cHorizontalList* mpCtrlH;  // offset: 0xb60
public:
    static MyDTI DTI;
};

inline void* uGUICharacterEditDialog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rArchiveListArray.h"

#include <string.h>
inline MtAllocator* uGUICharacterEditDialog::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacterEditDialog::DTI);
}

inline void* uGUICharacterEditDialog::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUICharacterEditDialog::DTI.::MtDTI::getID());
}

inline uGUICharacterEditDialog::uGUICharacterEditDialog() : uGUIsMenuBase(0, false) {
    memset(&mInst, 0, sizeof(mInst));
    memset(&mObj, 0, sizeof(mObj));
    mpGUIRes = nullptr;
    mpCtrlButton = nullptr;
    mpCtrlV = nullptr;
    mpCtrlH = nullptr;
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICharacterEditDialog"), 0, false);
}

inline void uGUICharacterEditDialog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacterEditDialog::DTI)->memFree(p_addr);
}
