#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uDDOModel;
class uGUIGaugeNpc;

// Declarations
class cpUIOnHead;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpUIOnHead : public cpComponent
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
    cpUIOnHead();
    virtual ~cpUIOnHead();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void kill();  // vtable slot 8
    virtual void move();  // vtable slot 7
    virtual void updatePtr();  // vtable slot 9
    uGUIGaugeNpc* getGUI();
private:
    void createGUI();
    void setupGUI(bool createForce);
    void setupOmUI(MT_CTSTR title);
private:
    uDDOModel* mpModel;  // offset: 0x50
    uGUIGaugeNpc* mpGUI;  // offset: 0x58
    bool mIsCreateGUI;  // offset: 0x60
public:
    static MyDTI DTI;
};

inline void* cpUIOnHead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cGUIUtility.h"
#include "rOmParam.h"
#include "uOmModel.h"

inline void cpUIOnHead::setupGUI(bool createForce) {
    bool is_gui = false;
    MT_CTSTR name = nullptr;
    if (mpModel != nullptr && mpModel->isOmModel()) {
        cOmComponent& omComp = static_cast<uOmModel*>(mpModel)->mOmComp;
        const cOmControl* pOmCtrl = omComp.mpOmControl;
        if (omComp.isOnFlag(0x400)) {
            is_gui = true;
        } else if (pOmCtrl != nullptr) {
            const cOmParam* pOmParam = pOmCtrl->mpOmParam;
            if (pOmParam != nullptr) {
                const u32 om_map_icon = pOmParam->mMapIcon;
                if (om_map_icon != 0) {
                    name = cGUIUtility::GetOmFuncClassName(pOmParam->mOmID);
                    if (name == nullptr) {
                        name = cGUIUtility::GetOmMapIconName(om_map_icon);
                    }
                    is_gui = true;
                } else if (createForce || pOmParam->mOmID == 0x7f8d2 || pOmParam->mOmID == 0x7f94a || pOmParam->mOmID == 0x94ed0) {
                    is_gui = true;
                }
            }
        }
    }
    if (is_gui) {
        setupOmUI(name);
    }
    mIsCreateGUI = false;
}

inline MtAllocator* cpUIOnHead::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpUIOnHead::DTI);
}

inline void cpUIOnHead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpUIOnHead::DTI)->memFree(p_addr);
}
