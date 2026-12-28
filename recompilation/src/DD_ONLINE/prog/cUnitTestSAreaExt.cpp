// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cUnitTestSAreaExt.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "aViewer.h"
#include "../../XFramework/cArea.h"
#include "cUnitTestCase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cUnitTestSAreaExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUnitTestSAreaExt::MyDTI cUnitTestSAreaExt::DTI("cUnitTestSAreaExt", &::cUnitTestCase::DTI, 24ul, 0u, 0u);

MtObject* cUnitTestSAreaExt::MyDTI::newInstance() const {
    return new (16u) cUnitTestSAreaExt;
}

cUnitTestSAreaExt::~cUnitTestSAreaExt() {
}

void cUnitTestSAreaExt::init() {
    static_cast<sAreaExt*>(sArea::getInstance())->jumpStage(100);
}

bool cUnitTestSAreaExt::move() {
    cArea* currentArea = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea();
    if (currentArea != nullptr) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            if (currentArea->isInit()) {
                static_cast<sAreaExt*>(sArea::getInstance())->isSafeArea();
                sArea::getInstance()->jump(aViewer::DTI);
                return true;
            }
        }
    }
    return false;
}

void cUnitTestSAreaExt::final() {
}

const MtDTI& cUnitTestSAreaExt::getDTI() const {
    return cUnitTestSAreaExt::DTI;
}

