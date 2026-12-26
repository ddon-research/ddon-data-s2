// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtMathUtil.h"
#include "../../MT/MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtMathUtil::setRotateVectorZY(MtMatrix& mtx, const MtVector3& DirZ, const MtVector3& UpY, const MtVector3& Pos) {
    MtVector3 Tx, Ty, Tz;
    Tx = UpY.outerProduct(DirZ);
    Tx = Tx.normalizeFast();
    Ty = DirZ.outerProduct(Tx);
    Tz = DirZ;
    mtx.m[0] = MtVector4(Tx, 0.0f);
    mtx.m[1] = MtVector4(Ty, 0.0f);
    mtx.m[2] = MtVector4(Tz, 0.0f);
    mtx.m[3] = MtVector4(Pos, 1.0f);
}

