// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawInputLayout.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../PS4ENV/src/d3d11typesPS4.h"
#include "nDrawResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nDraw::InputLayout::getDTI() const {
    return nDraw::InputLayout::DTI;
}

void* nDraw::InputLayout::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::InputLayout::DTI)->memAlloc(sz, align, ::nDraw::InputLayout::DTI.mID);
}

nDraw::InputLayout::~InputLayout() {
    ::MtMemoryAllocator::getAllocator(::nDraw::InputLayout::DTI)->memFree(static_cast<void*>(mElements));
}

__attribute__((weak)) u32 nDraw::InputLayout::write(void* pdst_base, const nDraw::INPUT_ELEMENT& e, const f32* psrc) {
    DDON_STUB("nDraw::InputLayout::write")
    return {};
}

__attribute__((weak)) u32 nDraw::InputLayout::read(f32* pdst, const nDraw::INPUT_ELEMENT& e, const void* psrc_base) {
    DDON_STUB("nDraw::InputLayout::read")
    return {};
}

void nDraw::InputLayout::addVertexElement(nDraw::GPUINPUT_ELEMENT* velements, u32& velement_num, u32 slot, u32 input_format, s32 input_num, u32 offset, bool instance) {
    // Approximate from the ELF
    u32 v2_0;
    u32 v2_2;
    s32 v2_4;
    u32 v4_0;
    u32 v4_2;
    s32 v4_4;
    u32 v6_0;
    u32 v6_2;
    s32 v6_4;
    u32 v9_0;
    u32 v9_2;
    s32 v9_4;
    u32 v12_0;
    u32 v12_2;
    s32 v12_4;
    switch (input_format - 1u) {
        case 0:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                u32 v17_0 = offset;
                u32 v17_2 = velement_num;
                s32 v17_4 = input_num;
                u32 v18_0;
                unsigned int v18_4;
                for (;;) {
                    velements[v17_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
                    velements[v17_2].InstanceDataStepRate = instance;
                    velements[v17_2].InputSlot = slot;
                    velements[v17_2].AlignedByteOffset = v17_0;
                    u32 t16 = velement_num;
                    const MT_CTSTR t17 = ::nDraw::InputLayout::mInputSemantics[t16].sname;
                    velements[v17_2].SemanticName = t17;
                    const u32 t18 = ::nDraw::InputLayout::mInputSemantics[t16].sindex;
                    velements[v17_2].SemanticIndex = t18;
                    if (v17_4 > 3) {
                        velements[v17_2].Format = ::DXGI_FORMAT_R32G32B32A32_FLOAT;
                        v18_0 = v17_0 + 16u;
                        v18_4 = v17_4 - 4;
                    } else {
                        if (v17_4 > 2) {
                            velements[v17_2].Format = ::DXGI_FORMAT_R32G32B32_FLOAT;
                            v18_0 = v17_0 + 12u;
                            v18_4 = v17_4 - 3;
                        } else {
                            if (v17_4 > 1) {
                                velements[v17_2].Format = ::DXGI_FORMAT_R32G32_FLOAT;
                                v18_0 = v17_0 + 8u;
                                v18_4 = v17_4 - 2;
                            } else {
                                velements[v17_2].Format = ::DXGI_FORMAT_R32_FLOAT;
                                v18_0 = v17_0 + 4u;
                                v18_4 = v17_4 - 1;
                            }
                        }
                    }
                    u32 t19 = velement_num;
                    velement_num = t19 + 1u;
                    if (static_cast<int>(v18_4) > 0) {
                        v17_0 = v18_0;
                        v17_2 = t19 + 1u;
                        v17_4 = v18_4;
                    } else {
                        break;
                    }
                }
                goto region_115c83b;
            }
            break;
        }
        case 1:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 2) {
                    v9_0 = offset;
                    v9_2 = velement_num;
                    v9_4 = input_num;
                    goto region_115c450;
                } else {
                    v12_0 = offset;
                    v12_2 = velement_num;
                    v12_4 = input_num;
                    goto region_115c5f0;
                }
            }
            break;
        }
        case 2:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 2) {
                    v9_0 = offset;
                    v9_2 = velement_num;
                    v9_4 = input_num;
                    goto region_115c450;
                } else {
                    v12_0 = offset;
                    v12_2 = velement_num;
                    v12_4 = input_num;
                    goto region_115c5f0;
                }
            }
            break;
        }
        case 3:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 2) {
                    v9_0 = offset;
                    v9_2 = velement_num;
                    v9_4 = input_num;
                    goto region_115c450;
                } else {
                    v12_0 = offset;
                    v12_2 = velement_num;
                    v12_4 = input_num;
                    goto region_115c5f0;
                }
            }
            break;
        }
        case 4:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 2) {
                    v9_0 = offset;
                    v9_2 = velement_num;
                    v9_4 = input_num;
                    goto region_115c450;
                } else {
                    v12_0 = offset;
                    v12_2 = velement_num;
                    v12_4 = input_num;
                    goto region_115c5f0;
                }
            }
            break;
        }
        case 5:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 2) {
                    v9_0 = offset;
                    v9_2 = velement_num;
                    v9_4 = input_num;
                    goto region_115c450;
                } else {
                    v12_0 = offset;
                    v12_2 = velement_num;
                    v12_4 = input_num;
                    goto region_115c5f0;
                }
            }
            break;
        }
        case 6:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                v6_0 = offset;
                v6_2 = velement_num;
                v6_4 = input_num;
                goto region_115c4e0;
            }
            break;
        }
        case 7:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                v6_0 = offset;
                v6_2 = velement_num;
                v6_4 = input_num;
                goto region_115c4e0;
            }
            break;
        }
        case 8:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                v6_0 = offset;
                v6_2 = velement_num;
                v6_4 = input_num;
                goto region_115c4e0;
            }
            break;
        }
        case 9:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                v6_0 = offset;
                v6_2 = velement_num;
                v6_4 = input_num;
                goto region_115c4e0;
            }
            break;
        }
        case 10:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 11) {
                    v2_0 = offset;
                    v2_2 = velement_num;
                    v2_4 = input_num;
                } else {
                    v4_0 = offset;
                    v4_2 = velement_num;
                    v4_4 = input_num;
                    goto region_115c7f0;
                }
            }
            break;
        }
        case 11:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                if (input_format == 11) {
                    v2_0 = offset;
                    v2_2 = velement_num;
                    v2_4 = input_num;
                } else {
                    v4_0 = offset;
                    v4_2 = velement_num;
                    v4_4 = input_num;
                    goto region_115c7f0;
                }
            }
            break;
        }
        case 12:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                v6_0 = offset;
                v6_2 = velement_num;
                v6_4 = input_num;
                goto region_115c4e0;
            }
            break;
        }
        case 13:
        {
            if (input_num <= 0) {
                goto region_115c83b;
            } else {
                u32 v0_0 = offset;
                u32 v0_1 = velement_num;
                for (s32 v0_4 = input_num;;) {
                    velements[v0_1].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
                    velements[v0_1].InstanceDataStepRate = instance;
                    velements[v0_1].InputSlot = slot;
                    velements[v0_1].AlignedByteOffset = v0_0;
                    u32 t20 = velement_num;
                    const MT_CTSTR t21 = ::nDraw::InputLayout::mInputSemantics[t20].sname;
                    velements[v0_1].SemanticName = t21;
                    const u32 t22 = ::nDraw::InputLayout::mInputSemantics[t20].sindex;
                    velements[v0_1].SemanticIndex = t22;
                    velements[v0_1].Format = ::DXGI_FORMAT_R8G8B8A8_UNORM;
                    u32 t23 = velement_num;
                    velement_num = t23 + 1u;
                    if (v0_4 > 1) {
                        v0_0 += 4u;
                        v0_1 = t23 + 1u;
                        v0_4 += -1;
                    } else {
                        break;
                    }
                }
                goto region_115c83b;
            }
            break;
        }
        default:
        {
            goto region_115c83b;
        }
    }
    for (;;) {
        velements[v2_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
        velements[v2_2].InstanceDataStepRate = instance;
        velements[v2_2].InputSlot = slot;
        velements[v2_2].AlignedByteOffset = v2_0;
        u32 t8 = velement_num;
        const MT_CTSTR t9 = ::nDraw::InputLayout::mInputSemantics[t8].sname;
        velements[v2_2].SemanticName = t9;
        const u32 t10 = ::nDraw::InputLayout::mInputSemantics[t8].sindex;
        velements[v2_2].SemanticIndex = t10;
        velements[v2_2].Format = ::DXGI_FORMAT_R10G10B10A2_UNORM;
        u32 t11 = velement_num;
        velement_num = t11 + 1u;
        if (v2_4 > 1) {
            v2_0 += 4u;
            v2_2 = t11 + 1u;
            v2_4 += -1;
        } else {
            break;
        }
    }
    goto region_115c83b;
    region_115c7f0:;
    for (;;) {
        velements[v4_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
        velements[v4_2].InstanceDataStepRate = instance;
        velements[v4_2].InputSlot = slot;
        velements[v4_2].AlignedByteOffset = v4_0;
        u32 t24 = velement_num;
        const MT_CTSTR t25 = ::nDraw::InputLayout::mInputSemantics[t24].sname;
        velements[v4_2].SemanticName = t25;
        const u32 t26 = ::nDraw::InputLayout::mInputSemantics[t24].sindex;
        velements[v4_2].SemanticIndex = t26;
        if (input_format == 12) {
            velements[v4_2].Format = ::DXGI_FORMAT_R10G10B10A2_UNORM;
        }
        u32 t27 = velement_num;
        velement_num = t27 + 1u;
        if (v4_4 > 1) {
            v4_0 += 4u;
            v4_2 = t27 + 1u;
            v4_4 += -1;
        } else {
            goto region_115c83b;
        }
    }
    region_115c4e0:;
    for (;;) {
        velements[v6_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
        velements[v6_2].InstanceDataStepRate = instance;
        velements[v6_2].InputSlot = slot;
        velements[v6_2].AlignedByteOffset = v6_0;
        u32 t4 = velement_num;
        const MT_CTSTR t5 = ::nDraw::InputLayout::mInputSemantics[t4].sname;
        velements[v6_2].SemanticName = t5;
        const u32 t6 = ::nDraw::InputLayout::mInputSemantics[t4].sindex;
        velements[v6_2].SemanticIndex = t6;
        switch (input_format - 7u) {
            case 0:
            {
                velements[v6_2].Format = ::DXGI_FORMAT_R8G8B8A8_SINT;
                break;
            }
            case 1:
            {
                velements[v6_2].Format = ::DXGI_FORMAT_R8G8B8A8_UINT;
                break;
            }
            case 2:
            {
                velements[v6_2].Format = ::DXGI_FORMAT_R8G8B8A8_SNORM;
                break;
            }
            case 3:
            {
                velements[v6_2].Format = ::DXGI_FORMAT_R8G8B8A8_UNORM;
                break;
            }
            case 6:
            {
                velements[v6_2].Format = ::DXGI_FORMAT_R8G8B8A8_UNORM;
                break;
            }
            default:
            {
                break;
            }
        }
        u32 t7 = velement_num;
        velement_num = t7 + 1u;
        if (v6_4 > 4) {
            v6_0 += 4u;
            v6_2 = t7 + 1u;
            v6_4 += -4;
        } else {
            break;
        }
    }
    goto region_115c83b;
    region_115c450:;
    u32 v10_0;
    unsigned int v10_2;
    for (;;) {
        velements[v9_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
        velements[v9_2].InstanceDataStepRate = instance;
        velements[v9_2].InputSlot = slot;
        velements[v9_2].AlignedByteOffset = v9_0;
        u32 t0 = velement_num;
        const MT_CTSTR t1 = ::nDraw::InputLayout::mInputSemantics[t0].sname;
        velements[v9_2].SemanticName = t1;
        const u32 t2 = ::nDraw::InputLayout::mInputSemantics[t0].sindex;
        velements[v9_2].SemanticIndex = t2;
        if (v9_4 > 2) {
            velements[v9_2].Format = ::DXGI_FORMAT_R16G16B16A16_FLOAT;
            v10_0 = v9_0 + 8u;
            v10_2 = v9_4 - 4;
        } else {
            velements[v9_2].Format = ::DXGI_FORMAT_R16G16_FLOAT;
            v10_0 = v9_0 + 4u;
            v10_2 = v9_4 - 2;
        }
        u32 t3 = velement_num;
        velement_num = t3 + 1u;
        if (static_cast<int>(v10_2) > 0) {
            v9_0 = v10_0;
            v9_2 = t3 + 1u;
            v9_4 = v10_2;
        } else {
            break;
        }
    }
    goto region_115c83b;
    region_115c5f0:;
    u32 v15_0;
    unsigned int v15_3;
    for (;;) {
        velements[v12_2].InputSlotClass = static_cast<D3D11_INPUT_CLASSIFICATION>(instance);
        velements[v12_2].InstanceDataStepRate = instance;
        velements[v12_2].InputSlot = slot;
        velements[v12_2].AlignedByteOffset = v12_0;
        u32 t12 = velement_num;
        const MT_CTSTR t13 = ::nDraw::InputLayout::mInputSemantics[t12].sname;
        velements[v12_2].SemanticName = t13;
        const u32 t14 = ::nDraw::InputLayout::mInputSemantics[t12].sindex;
        velements[v12_2].SemanticIndex = t14;
        if (v12_4 > 2) {
            switch (input_format - 3u) {
                case 0:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16B16A16_SINT;
                    break;
                }
                case 1:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16B16A16_UINT;
                    break;
                }
                case 2:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16B16A16_SNORM;
                    break;
                }
                case 3:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16B16A16_UNORM;
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            switch (input_format - 3u) {
                case 0:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16_SINT;
                    goto region_115c6b0;
                }
                case 1:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16_UINT;
                    goto region_115c6b0;
                }
                case 2:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16_SNORM;
                    goto region_115c6b0;
                }
                case 3:
                {
                    velements[v12_2].Format = ::DXGI_FORMAT_R16G16_UNORM;
                    goto region_115c6b0;
                }
                default:
                {
                    goto region_115c6b0;
                }
            }
        }
        v15_0 = v12_0 + 8u;
        v15_3 = v12_4 - 4;
        goto region_115c6b7;
        region_115c6b0:;
        v15_0 = v12_0 + 4u;
        v15_3 = v12_4 - 2;
        region_115c6b7:;
        u32 t15 = velement_num;
        velement_num = t15 + 1u;
        if (static_cast<int>(v15_3) > 0) {
            v12_0 = v15_0;
            v12_2 = t15 + 1u;
            v12_4 = v15_3;
        } else {
            break;
        }
    }
    region_115c83b:;
}

inline nDraw::InputLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::InputLayout::MyDTI nDraw::InputLayout::DTI("nDraw::InputLayout", &::nDraw::Resource::DTI, 64ul, 0u, 0u);

MtObject* nDraw::InputLayout::MyDTI::newInstance() const {
    return new (16u) ::nDraw::InputLayout(static_cast<const nDraw::INPUT_ELEMENT*>(nullptr), 0u);
}

