// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uLargeEnemyCamera.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "nCastUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayoutGroupParam.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sEnemyManager.h"
#include "sFlag.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uLargeEnemyCamera::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLargeEnemyCamera::MyDTI uLargeEnemyCamera::DTI("uLargeEnemyCamera", &::cUnit::DTI, 104ul, 0u, 0u);

MtObject* uLargeEnemyCamera::MyDTI::newInstance() const {
    return new (16u) uLargeEnemyCamera;
}

void* uLargeEnemyCamera::operator new(size_t sz, u32 align) {
    return uLargeEnemyCamera::getAllocator()->memAlloc(sz, align, uLargeEnemyCamera::DTI.getID());
}

uLargeEnemyCamera::uLargeEnemyCamera() {
    mStartDistance = 1000.0f;
    mEndDistance = 1300.0f;
    mIsLargeCamera = false;
    mIsDissolveEmLarge = false;
    mTimer = 0.0f;
    mRange2 = 0.0f;
    mCamera = 0xFFFFFFFF;
    mEnemyID = 0;
}

uLargeEnemyCamera::~uLargeEnemyCamera() {
}

void uLargeEnemyCamera::setup() {
    this->cUnit::setup();
}

void uLargeEnemyCamera::move() {
    if (sFlag::getInstance()->chkFlag_SystemFix(5) | sFlag::getInstance()->chkFlag_SystemFix(6)) {
        return;
    }
    if (sPlayerManager::getInstance()->getMyPlayer() == nullptr) {
        return;
    }
    if ((sPlayerManager::getInstance()->getMyPlayer()->getObjStatus() & 0x8010u) != 0) {
        return;
    }
    
    mIsLargeCamera = false;
    uEnemy* pTarget = nullptr;
    for (u32 i = 0; i < sEnemyManager::getInstance()->getUnitNum(); i++) {
        uDDOModel* pObjModel = static_cast<uDDOModel*>(sEnemyManager::getInstance()->mRefArray[static_cast<s32>(i)]);
        if (pObjModel == nullptr) {
            continue;
        }
        if (!pObjModel->isEnemy()) {
            continue;
        }
        uEnemy* pEnemy = static_cast<uEnemy*>(pObjModel);
        if (!pEnemy->isEnable()) {
            continue;
        }
        f32 range1;
        f32 range2;
        bool isGroup;
        u32 camera = static_cast<sCameraExt*>(sCamera::getInstance())->getLargeCameraRange(pEnemy->getEnemyID(), range1, range2, isGroup);
        if (camera == 0xFFFFFFFFu) {
            continue;
        }
        if (mCamera == 0xFFFFFFFFu || mCamera < camera) {
            MtVector3 vec = pEnemy->mPos - sPlayerManager::getInstance()->getMyPlayer()->mPos;
            if (vec.lengthSq() < range1 * range1) {
                if (!isGroup || isSameGroupEnemy(pEnemy)) {
                    mEnemyID = pEnemy->getEnemyID();
                    mCamera = camera;
                    mRange2 = range2;
                    pTarget = pEnemy;
                    if (camera == 9) {
                        break;
                    }
                }
            }
        } else {
            if (pEnemy->getEnemyID() == mEnemyID) {
                pTarget = pEnemy;
            }
        }
    }
    
    if (mCamera != 0xFFFFFFFFu) {
        mIsLargeCamera = true;
        u32 camId = mCamera + EM_LARGE_CAMERA_OFFSET;
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(camId, sPlayerManager::getInstance()->getMyPlayer(), false);
        if (pTarget == nullptr) {
            mCamera = 0xFFFFFFFFu;
            mEnemyID = 0;
        } else {
            MtVector3 vec = pTarget->mPos - sPlayerManager::getInstance()->getMyPlayer()->mPos;
            if (vec.lengthSq() > mRange2 * mRange2) {
                mCamera = 0xFFFFFFFFu;
                mEnemyID = 0;
            }
        }
    }
    
    if (mIsLargeCamera && sPlayerManager::getInstance()->getMyPlayer()->isObjStatus(32u)) {
        if (!mIsDissolveEmLarge) {
            sCamera::getInstance()->setInstancingDissolveEmLargeParam();
            mIsDissolveEmLarge = true;
        }
    } else {
        if (mIsDissolveEmLarge) {
            sCamera::getInstance()->setInstancingDissolveDefaultParam();
            mIsDissolveEmLarge = false;
        }
    }
}

void uLargeEnemyCamera::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsLargeCamera", &mIsLargeCamera, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartDistance", &mStartDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndDistance", &mEndDistance, 0u, 0u);
}

const MtDTI& uLargeEnemyCamera::getDTI() const {
    return uLargeEnemyCamera::DTI;
}

