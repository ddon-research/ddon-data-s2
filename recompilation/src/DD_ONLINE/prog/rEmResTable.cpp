// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rEmResTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmResTable::getDTI() const {
    return cEmResTable::DTI;
}

void cEmResTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "敵の種類", &mEnemyID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "開始Ver", &mDDOVersionInit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "特殊Ver", &mDDOVersionOtherFlag, 0u, 0u);
}

inline cEmResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmResTable::MyDTI cEmResTable::DTI("cEmResTable", &::MtObject::DTI, 1008ul, 0u, 0u);

__attribute__((weak)) MtObject* cEmResTable::MyDTI::newInstance() const {
    DDON_STUB("cEmResTable::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rEmResTable::getDTI() const {
    return rEmResTable::DTI;
}

bool rEmResTable::loadData(MtDataReader& in, cEmResTable* pData) {
    // Approximate from the ELF
    u32 t0 = in.readU32();
    pData->mEnemyID = t0;
    u32 t2 = in.readU32();
    pData->mDDOVersionInit = t2;
    u32 t4 = in.readU32();
    pData->mDDOVersionOtherFlag = t4;
    u32 t6 = in.mSeekPt;
    u32 t7 = in.mBufsiz;
    if (t6 >= t7) {
        if (!in.refill()) {
            pData->mEnvOclType = 0;
            u32 t12 = in.mSeekPt;
            u32 t13 = in.mBufsiz;
            if (t12 >= t13) {
                if (!in.refill()) {
                    pData->mEnvCpeType = 0;
                    u32 t18 = in.mSeekPt;
                    u32 t19 = in.mBufsiz;
                    if (t18 >= t19) {
                        if (!in.refill()) {
                            pData->mEnvPrsType = 0;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u32 t21 = in.mSeekPt;
                            u8* t22 = in.mBuffer;
                            u8 t23 = t22[in.mSeekPt];
                            in.mSeekPt = t21 + 1u;
                            pData->mEnvPrsType = t23;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        }
                    } else {
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t18 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u32 t15 = in.mSeekPt;
                    u8* t16 = in.mBuffer;
                    u8 t17 = t16[in.mSeekPt];
                    in.mSeekPt = t15 + 1u;
                    pData->mEnvCpeType = t17;
                    u32 t18 = in.mSeekPt;
                    u32 t19 = in.mBufsiz;
                    if (t18 >= t19) {
                        if (!in.refill()) {
                            pData->mEnvPrsType = 0;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u32 t21 = in.mSeekPt;
                            u8* t22 = in.mBuffer;
                            u8 t23 = t22[in.mSeekPt];
                            in.mSeekPt = t21 + 1u;
                            pData->mEnvPrsType = t23;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        }
                    } else {
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t18 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                }
            } else {
                u8* t16 = in.mBuffer;
                u8 t17 = t16[in.mSeekPt];
                in.mSeekPt = t12 + 1u;
                pData->mEnvCpeType = t17;
                u32 t18 = in.mSeekPt;
                u32 t19 = in.mBufsiz;
                if (t18 >= t19) {
                    if (!in.refill()) {
                        pData->mEnvPrsType = 0;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u32 t21 = in.mSeekPt;
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t21 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u8* t22 = in.mBuffer;
                    u8 t23 = t22[in.mSeekPt];
                    in.mSeekPt = t18 + 1u;
                    pData->mEnvPrsType = t23;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                }
            }
        } else {
            u32 t9 = in.mSeekPt;
            u8* t10 = in.mBuffer;
            u8 t11 = t10[in.mSeekPt];
            in.mSeekPt = t9 + 1u;
            pData->mEnvOclType = t11;
            u32 t12 = in.mSeekPt;
            u32 t13 = in.mBufsiz;
            if (t12 >= t13) {
                if (!in.refill()) {
                    pData->mEnvCpeType = 0;
                    u32 t18 = in.mSeekPt;
                    u32 t19 = in.mBufsiz;
                    if (t18 >= t19) {
                        if (!in.refill()) {
                            pData->mEnvPrsType = 0;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u32 t21 = in.mSeekPt;
                            u8* t22 = in.mBuffer;
                            u8 t23 = t22[in.mSeekPt];
                            in.mSeekPt = t21 + 1u;
                            pData->mEnvPrsType = t23;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        }
                    } else {
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t18 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u32 t15 = in.mSeekPt;
                    u8* t16 = in.mBuffer;
                    u8 t17 = t16[in.mSeekPt];
                    in.mSeekPt = t15 + 1u;
                    pData->mEnvCpeType = t17;
                    u32 t18 = in.mSeekPt;
                    u32 t19 = in.mBufsiz;
                    if (t18 >= t19) {
                        if (!in.refill()) {
                            pData->mEnvPrsType = 0;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u32 t21 = in.mSeekPt;
                            u8* t22 = in.mBuffer;
                            u8 t23 = t22[in.mSeekPt];
                            in.mSeekPt = t21 + 1u;
                            pData->mEnvPrsType = t23;
                            u32 t24 = in.mSeekPt;
                            u32 t25 = in.mBufsiz;
                            if (t24 >= t25) {
                                if (!in.refill()) {
                                    pData->mEnvThkType = 0;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                } else {
                                    u32 t27 = in.mSeekPt;
                                    u8* t28 = in.mBuffer;
                                    u8 t29 = t28[in.mSeekPt];
                                    in.mSeekPt = t27 + 1u;
                                    pData->mEnvThkType = t29;
                                    u32 t30 = in.readU32();
                                    pData->mRefResEmBaseID = t30;
                                    return true;
                                }
                            } else {
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t24 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        }
                    } else {
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t18 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                }
            } else {
                u8* t16 = in.mBuffer;
                u8 t17 = t16[in.mSeekPt];
                in.mSeekPt = t12 + 1u;
                pData->mEnvCpeType = t17;
                u32 t18 = in.mSeekPt;
                u32 t19 = in.mBufsiz;
                if (t18 >= t19) {
                    if (!in.refill()) {
                        pData->mEnvPrsType = 0;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u32 t21 = in.mSeekPt;
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t21 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u8* t22 = in.mBuffer;
                    u8 t23 = t22[in.mSeekPt];
                    in.mSeekPt = t18 + 1u;
                    pData->mEnvPrsType = t23;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                }
            }
        }
    } else {
        u8* t10 = in.mBuffer;
        u8 t11 = t10[in.mSeekPt];
        in.mSeekPt = t6 + 1u;
        pData->mEnvOclType = t11;
        u32 t12 = in.mSeekPt;
        u32 t13 = in.mBufsiz;
        if (t12 >= t13) {
            if (!in.refill()) {
                pData->mEnvCpeType = 0;
                u32 t18 = in.mSeekPt;
                u32 t19 = in.mBufsiz;
                if (t18 >= t19) {
                    if (!in.refill()) {
                        pData->mEnvPrsType = 0;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u32 t21 = in.mSeekPt;
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t21 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u8* t22 = in.mBuffer;
                    u8 t23 = t22[in.mSeekPt];
                    in.mSeekPt = t18 + 1u;
                    pData->mEnvPrsType = t23;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                }
            } else {
                u32 t15 = in.mSeekPt;
                u8* t16 = in.mBuffer;
                u8 t17 = t16[in.mSeekPt];
                in.mSeekPt = t15 + 1u;
                pData->mEnvCpeType = t17;
                u32 t18 = in.mSeekPt;
                u32 t19 = in.mBufsiz;
                if (t18 >= t19) {
                    if (!in.refill()) {
                        pData->mEnvPrsType = 0;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u32 t21 = in.mSeekPt;
                        u8* t22 = in.mBuffer;
                        u8 t23 = t22[in.mSeekPt];
                        in.mSeekPt = t21 + 1u;
                        pData->mEnvPrsType = t23;
                        u32 t24 = in.mSeekPt;
                        u32 t25 = in.mBufsiz;
                        if (t24 >= t25) {
                            if (!in.refill()) {
                                pData->mEnvThkType = 0;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            } else {
                                u32 t27 = in.mSeekPt;
                                u8* t28 = in.mBuffer;
                                u8 t29 = t28[in.mSeekPt];
                                in.mSeekPt = t27 + 1u;
                                pData->mEnvThkType = t29;
                                u32 t30 = in.readU32();
                                pData->mRefResEmBaseID = t30;
                                return true;
                            }
                        } else {
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t24 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    }
                } else {
                    u8* t22 = in.mBuffer;
                    u8 t23 = t22[in.mSeekPt];
                    in.mSeekPt = t18 + 1u;
                    pData->mEnvPrsType = t23;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                }
            }
        } else {
            u8* t16 = in.mBuffer;
            u8 t17 = t16[in.mSeekPt];
            in.mSeekPt = t12 + 1u;
            pData->mEnvCpeType = t17;
            u32 t18 = in.mSeekPt;
            u32 t19 = in.mBufsiz;
            if (t18 >= t19) {
                if (!in.refill()) {
                    pData->mEnvPrsType = 0;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                } else {
                    u32 t21 = in.mSeekPt;
                    u8* t22 = in.mBuffer;
                    u8 t23 = t22[in.mSeekPt];
                    in.mSeekPt = t21 + 1u;
                    pData->mEnvPrsType = t23;
                    u32 t24 = in.mSeekPt;
                    u32 t25 = in.mBufsiz;
                    if (t24 >= t25) {
                        if (!in.refill()) {
                            pData->mEnvThkType = 0;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        } else {
                            u32 t27 = in.mSeekPt;
                            u8* t28 = in.mBuffer;
                            u8 t29 = t28[in.mSeekPt];
                            in.mSeekPt = t27 + 1u;
                            pData->mEnvThkType = t29;
                            u32 t30 = in.readU32();
                            pData->mRefResEmBaseID = t30;
                            return true;
                        }
                    } else {
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t24 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                }
            } else {
                u8* t22 = in.mBuffer;
                u8 t23 = t22[in.mSeekPt];
                in.mSeekPt = t18 + 1u;
                pData->mEnvPrsType = t23;
                u32 t24 = in.mSeekPt;
                u32 t25 = in.mBufsiz;
                if (t24 >= t25) {
                    if (!in.refill()) {
                        pData->mEnvThkType = 0;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    } else {
                        u32 t27 = in.mSeekPt;
                        u8* t28 = in.mBuffer;
                        u8 t29 = t28[in.mSeekPt];
                        in.mSeekPt = t27 + 1u;
                        pData->mEnvThkType = t29;
                        u32 t30 = in.readU32();
                        pData->mRefResEmBaseID = t30;
                        return true;
                    }
                } else {
                    u8* t28 = in.mBuffer;
                    u8 t29 = t28[in.mSeekPt];
                    in.mSeekPt = t24 + 1u;
                    pData->mEnvThkType = t29;
                    u32 t30 = in.readU32();
                    pData->mRefResEmBaseID = t30;
                    return true;
                }
            }
        }
    }
}

MT_CTSTR rEmResTable::getExt() const {
    return "ert";
}

u32 rEmResTable::getDataVersion() const {
    return 275;
}

inline rEmResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmResTable::MyDTI rEmResTable::DTI("rEmResTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rEmResTable::MyDTI::newInstance() const {
    return new (16u) rEmResTable;
}

template cEmResTable* rTbl2<cEmResTable>::getData(unsigned int);

template bool rTbl2<cEmResTable>::load(MtStream&);

template bool rTbl2<cEmResTable>::loadCore(MtDataReader&);

template const cEmResTable* rTbl2<cEmResTable>::getData(unsigned int) const;

template unsigned int rTbl2<cEmResTable>::getDataNum() const;

template rTbl2<cEmResTable>::~rTbl2();

