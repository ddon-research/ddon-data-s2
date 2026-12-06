#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct MtFloat4;
class MtVector3;
class MtVector4;

// Declarations
class MtSH;

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

class MtSH
{
public:
    static void add(f32* dest, f32* src0, f32* src1);
    static void setDirectionalLight(const MtVector3& dir, const MtVector3& intensity, f32* r, f32* g, f32* b);
    static void setHemisphereLight(const MtVector3& dir, const MtVector3& top_col, const MtVector4& bottom_col, f32* r, f32* g, f32* b);
    static void projectCubeMap(MtFloat4* addr, u32 width, u32 face, f32* r, f32* g, f32* b);
    static void projectCubeMapRGBI(u32* addr, u32 width, u32 face, f32* r, f32* g, f32* b);
};
