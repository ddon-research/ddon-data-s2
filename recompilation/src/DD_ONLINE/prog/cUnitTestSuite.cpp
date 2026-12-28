// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cUnitTestSuite.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cUnitTest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cUnitTestSuite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUnitTestSuite::MyDTI cUnitTestSuite::DTI("cUnitTestSuite", &::cUnitTest::DTI, 56ul, 0u, 0u);

MtObject* cUnitTestSuite::MyDTI::newInstance() const {
    return new (16u) cUnitTestSuite;
}

void cUnitTestSuite::run() {
    if (mIsTestSuiteFinished) {
        return;
    }
    bool haveAllTestsCompleted = true;
    for (u32 i = 0; i < mTests.length(); i++) {
        mTests[i]->run();
        haveAllTestsCompleted &= mTests[i]->isTestFinished();
    }
    if (haveAllTestsCompleted) {
        mIsTestSuiteFinished = true;
    }
}

const MtDTI& cUnitTestSuite::getDTI() const {
    return cUnitTestSuite::DTI;
}

bool cUnitTestSuite::isTestFinished() {
    return mIsTestSuiteFinished;
}

template MtTypedArray<cUnitTest>::~MtTypedArray();

