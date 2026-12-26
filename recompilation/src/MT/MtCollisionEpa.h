#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollisionMinkowskiDiff.h"

// Forward declarations
namespace MtCollisionUtil { struct EpaFace; }
namespace MtCollisionUtil { class MtSimplexSolver; }
struct MtContact;
class MtVector3;

// Declarations
namespace MtCollisionUtil { struct EpaExpandEdge; }
template <typename TYPE0, typename TYPE1> class MtCollisionEpa;

// Type aliases from DWARF
using f32 = float;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace MtCollisionUtil {
    struct EpaExpandEdge
    {
    public:
        MtCollisionUtil::EpaFace* mpFace;  // offset: 0x0
        u8 mFaceEdgeIndex;  // offset: 0x8
    };
}  // namespace MtCollisionUtil

template <typename TYPE0, typename TYPE1>
class MtCollisionEpa
{
public:
    MtCollisionEpa(f32 EpaEpsilon);
    ~MtCollisionEpa();
    bool getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex, MtContact& contactA, MtContact& contactB);
private:
    bool makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex);
    const MtVector3& addVertex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, const MtVector3& SupportDirection);
    void addVertex(const MtVector3& SupportCSO, const MtVector3& SupportA, const MtVector3& SupportB);
    MtCollisionUtil::EpaFace* addFace(u16 VertexIndex0, u16 VertexIndex1, u16 VertexIndex2);
    void setFaceAdjacent(MtCollisionUtil::EpaFace& face0, MtCollisionUtil::EpaFace& face1, u8 Face0EdgeIndex, u8 Face1EdgeIndex);
    u32 searchNearestFace(u32 LoopIndex);
    void searchExpandEdge(MtCollisionUtil::EpaFace& NearestFace, u32 TargetEdgeIndex, const MtVector3& NewSupportCSO, u32 LoopIndex);
    bool isInsideOriginInTetrahedronSingle(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
    bool isInsideOriginInTetrahedron(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
private:
    MtVector3* mpVertexBufferCSO;  // offset: 0x0
    MtVector3* mpVertexBufferA;  // offset: 0x8
    MtVector3* mpVertexBufferB;  // offset: 0x10
    u16 mVertexNum;  // offset: 0x18
    MtCollisionUtil::EpaFace* mpFaceBuffer;  // offset: 0x20
    u32 mFaceBufferNum;  // offset: 0x28
    MtCollisionUtil::EpaFace* mpFaceUseList[128];  // offset: 0x30
    u16 mFaceUseListNum;  // offset: 0x430
    MtCollisionUtil::EpaFace* mpFaceNoUseList[128];  // offset: 0x438
    u32 mFaceNoUseListNum;  // offset: 0x838
    MtCollisionUtil::EpaExpandEdge mEdgeBuffer[64];  // offset: 0x840
    u32 mEdgeBufferNum;  // offset: 0xc40
    f32 mEpsilon;  // offset: 0xc44
};
