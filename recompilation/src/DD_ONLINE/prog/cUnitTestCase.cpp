// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cUnitTestCase.h"
#include "../../MT/MtDTI.h"
#include "cUnitTest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cUnitTestCase::getDTI() const {
    return cUnitTestCase::DTI;
}

cUnitTestCase::cUnitTestCase(MT_CTSTR testName) {
    mTestName = testName;
    mIsInitFinished = false;
    mIsMoveFinished = false;
    mIsTestFinished = false;
}

void cUnitTestCase::run() {
    if (mIsTestFinished) {
        return;
    }
    if (!mIsInitFinished) {
        init();
        mIsInitFinished = true;
    }
    mIsMoveFinished = move();
    if (!mIsMoveFinished) {
        return;
    }
    final();
    mIsTestFinished = true;
}

bool cUnitTestCase::isTestFinished() {
    return mIsTestFinished;
}

bool cUnitTestCase::move() {
    return true;
}

inline cUnitTestCase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUnitTestCase::MyDTI cUnitTestCase::DTI("cUnitTestCase", &::cUnitTest::DTI, 24ul, 0u, 1u);

MtObject* cUnitTestCase::MyDTI::newInstance() const {
    return nullptr;
}

