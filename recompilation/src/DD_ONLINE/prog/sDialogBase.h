#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cSystem.h"
#include "nDialog.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtNetError;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cNetGameServer;
class cNetLoginServer;
namespace nDialog { struct stInfo; }
class uCharacterEdit;

// Declarations
class sDialogBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class sDialogBase : public cSystem
{
    friend class cNetGameServer;
    friend class cNetLoginServer;
    friend class uCharacterEdit;
public:
    class MyDTI;
    struct stDialogTbl;
    struct stConvRetMsgNo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stDialogTbl
    {
    public:
        MT_CTSTR pStr;  // offset: 0x0
        s32 msgId;  // offset: 0x8
    };
public:
    struct stConvRetMsgNo
    {
    public:
        s32 srcMsgNo;  // offset: 0x0
        s32 dstMsgNo;  // offset: 0x4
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
    sDialogBase();
    virtual ~sDialogBase();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    static sDialogBase* getInstance();
private:
    bool isCellMsgDialog(const u32 errcode);
public:
    bool isDialogExecute();
    bool isDialogRequestEmpty();
    bool checkPause();
    bool checkPlayerStop();
    u32 request(nDialog::MSG_NO msgNo, nDialog::DLOG_TYPE type, nDialog::DLOG_ATTR attr, nDialog::DLOG_PRIO prio, const MtNetError* pNetError, void(*pFuncYes)(), void(*pFuncNo)(), void(*pFuncOk)(), void(*pFuncSel0)(), void(*pFuncSel1)(), void(*pFuncSel2)());
    void setFreeMessage(u32 handle, MT_CTSTR str);
    void closeDialog(u32 handle);
    void endRequestAll();
    void endRequestAllNetwork();
    static void callbackNativeMsgDialog(s32 buttonType, void* data);
    s32 reqNativeMsgDialog(nDialog::MSG_NO msgNo);
    void callbackCommonDialog(s32 result);
private:
    void clearStInfo(nDialog::stInfo& info);
    void setResult(nDialog::stInfo& info, nDialog::RESULT rlt);
    nDialog::stInfo* getInfo(u32 handle);
    bool isValidInfo(const nDialog::stInfo& info);
public:
    bool isActiveInfo(const nDialog::stInfo& info);
private:
    nDialog::stInfo* pullInfo();
    void setOrderInfo(nDialog::stInfo& info);
    void insertOrder(s32 orderId, s32 info_id);
    bool updateOrder();
    void deleteOrder(s32 info_id);
public:
    nDialog::RESULT getResult(u32 handle, bool auto_end);
    nDialog::SEL_CUR getRltSel(u32);
    void setAttr(u32, nDialog::DLOG_ATTR);
    void addAttr(u32, nDialog::DLOG_ATTR);
    nDialog::DLOG_ATTR getAttr(u32);
private:
    void setFunction(nDialog::stInfo& info, nDialog::FUNC f);
    nDialog::FUNC getFunction(nDialog::stInfo& info);
    bool isFuncEnd(nDialog::stInfo& info);
    bool isFuncFastEnd(nDialog::stInfo& info);
    MT_CTSTR getMsg(nDialog::MSG_NO msgNo);
    void dbgDialog();
public:
    const nDialog::stInfo& getCurrentInfo();
    u32 getAutoCloseTimer();
    u32 getYesOrNo();
    u32 getSelectCursor();
    static void callbackReturnTitle();
    bool isReqReturnTitle();
    void setReqReturnTitle(bool bFlg);
    static void callbackReturnLauncher();
    bool isReqReturnLauncher();
    void setReqReturnLauncher(bool bFlg);
    static void callbackOffline();
    s32 convReturnMsgNo(s32 msgNo);
private:
    nDialog::stInfo mInfo[8];  // offset: 0x18
    s32 mInfoOrderTbl[8];  // offset: 0xb58
    u32 mHandleNo;  // offset: 0xb78
    f32 mAutoCloseTimer;  // offset: 0xb7c
    u32 mYesOrNo;  // offset: 0xb80
    u32 mSelectCursor;  // offset: 0xb84
    bool mIsReqReturnTitle;  // offset: 0xb88
    bool mIsReqReturnLauncher;  // offset: 0xb89
public:
    static MyDTI DTI;
protected:
    static sDialogBase* mpInstance;
private:
    static const stDialogTbl msgTbl[23];
    static MT_CTSTR msg_no_tbl[23];
    static const stConvRetMsgNo convReturnMsgNoTbl[];
};

inline void* sDialogBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sDialogBase* sDialogBase::getInstance() {
    return ::sDialogBase::mpInstance;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"

#include <stdio.h>
inline void sDialogBase::clearStInfo(nDialog::stInfo& info) {
    info.handle = 0xffffffff;
    info.type = nDialog::DLOG_TYPE_DISPONLY;
    info.state = nDialog::STATE_NONE;
    info.timer = 0.0f;
    info.msgNo = nDialog::MSG_NO_FREE;
    info.attr = nDialog::DLOG_ATTR_NONE;
    info.prio = nDialog::DLOG_PRIO_NORMAL;
    info.netError.mNo = 0;
    info.netError.mCause = 0;
    info.netError.mNative = 0;
    info.result = nDialog::RLT_NONE;
    info.function = nDialog::FUNC_NONE;
    info.str[0] = '\0';
    deleteOrder(info.id);
}

inline void sDialogBase::deleteOrder(s32 info_id) {
    s32 order_id = 8;
    for (s32 i = 0; i < 8; i++) {
        if (mInfoOrderTbl[i] == info_id) {
            order_id = i;
            break;
        }
    }
    if (order_id < 8) {
        for (s32 i = order_id; i < 7; i++) {
            mInfoOrderTbl[i] = mInfoOrderTbl[i + 1];
        }
        mInfoOrderTbl[7] = -1;
    }
}

inline const nDialog::stInfo& sDialogBase::getCurrentInfo() {
    // workaround
    extern const nDialog::stInfo elf_DLOG_INVALID_INFO_1bf47a8 __asm__("_ZN7nDialogL17DLOG_INVALID_INFOE") __attribute__((visibility("hidden")));
    s32 index = mInfoOrderTbl[0];
    if (index >= 0) {
        return mInfo[index];
    }
    return elf_DLOG_INVALID_INFO_1bf47a8;
}

inline MT_CTSTR sDialogBase::getMsg(nDialog::MSG_NO msgNo) {
    if (sDialogBase::msgTbl[msgNo].msgId >= 0) {
        return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemNetwork(), sDialogBase::msgTbl[msgNo].msgId);
    }
    return sDialogBase::msgTbl[msgNo].pStr;
}

inline nDialog::RESULT sDialogBase::getResult(u32 handle, bool auto_end) {
    nDialog::stInfo* pInfo = getInfo(handle);
    if (pInfo == nullptr || pInfo->state == nDialog::STATE_NONE) {
        return nDialog::RLT_NONE;
    }
    if (pInfo->state != nDialog::STATE_END) {
        return nDialog::RLT_CONTINUE;
    }
    nDialog::RESULT result = pInfo->result;
    if (auto_end) {
        pInfo->state = nDialog::STATE_NONE;
    }
    return result;
}

inline void sDialogBase::insertOrder(s32 orderId, s32 info_id) {
    for (s32 i = 7; i > orderId; --i) {
        mInfoOrderTbl[i] = mInfoOrderTbl[i - 1];
    }
    mInfoOrderTbl[orderId] = info_id;
}

__attribute__((used)) inline void sDialogBase::reset() {
    for (u32 i = 0; i < 8; i++) {
        mInfo[i].id = i;
        clearStInfo(mInfo[i]);
        mInfoOrderTbl[i] = -1;
    }
    mHandleNo = 0;
    mAutoCloseTimer = 0.0f;
}

inline void sDialogBase::setFunction(nDialog::stInfo& info, nDialog::FUNC f) {
    info.function = f;
}

inline void sDialogBase::setReqReturnLauncher(bool bFlg) {
    mIsReqReturnLauncher = bFlg;
}

inline void sDialogBase::setReqReturnTitle(bool bFlg) {
    mIsReqReturnTitle = bFlg;
}

inline void sDialogBase::setResult(nDialog::stInfo& info, nDialog::RESULT rlt) {
    info.result = rlt;
}

inline MtAllocator* sDialogBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sDialogBase::DTI);
}

inline void sDialogBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sDialogBase::DTI)->memFree(p_addr);
}
