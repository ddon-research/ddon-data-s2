float4 __reserved0 : register(c0);
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};
struct MATERIAL_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float4 tangent : Tangent;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float weights[8] : Weight;
    float joints[8] : Joint;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float occlusion : Occlusion;
};
struct __IN_MATERIAL_INPUT
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float4 tangent : TANGENT;
    float2 uv_primary : TEXCOORD;
    float2 uv_secondary : TEXCOORD1;
    float2 uv_unique : TEXCOORD2;
    float2 uv_extend : TEXCOORD3;
    float4 weights__0 : BLENDWEIGHT;
    float4 weights__1 : BLENDWEIGHT1;
    float4 joints__0 : BLENDINDICES;
    float4 joints__1 : BLENDINDICES1;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float occlusion : TEXCOORD4;
};
struct MORPH_INPUT
{
    float3 morphpos0 : TEXCOORD9;
    float3 morphpos1 : TEXCOORD10;
    float3 morphpos2 : TEXCOORD11;
    float3 morphpos3 : TEXCOORD12;
    float3 morphn0 : TEXCOORD13;
    float3 morphn1 : TEXCOORD14;
    float3 morphn2 : TEXCOORD15;
    float3 morphn3 : COLOR2;
};
struct SOFTBODY_INPUT
{
    float2 texcoord0 : COLOR3;
    float2 texcoord1 : COLOR4;
    float2 texcoord2 : COLOR5;
    float3 pos0 : COLOR6;
    float3 pos1 : COLOR7;
    float3 pos2 : COLOR8;
    float4 quat0 : COLOR9;
    float4 quat1 : COLOR10;
    float4 quat2 : COLOR11;
    float3 weight : COLOR12;
    float3 offset : COLOR13;
};
struct LATTICE_DEFORM_INPUT
{
    float2 vtx0 : COLOR14;
    float2 vtx1 : COLOR15;
    float2 vtx2 : POSITION1;
    float2 vtx3 : POSITION2;
    float2 vtx4 : POSITION3;
    float2 vtx5 : POSITION4;
    float2 vtx6 : POSITION5;
    float2 vtx7 : POSITION6;
};
struct SWING_INPUT
{
    float weight : TEXCOORD5;
    float3 origin : TEXCOORD6;
    float weight2 : TEXCOORD7;
    float3 origin2 : TEXCOORD8;
};
struct INSTANCING_INPUT
{
    float3x4 instance_wmat : POSITION7;
    float4 instance_color : POSITION10;
};
struct PROJECTION_INPUT
{
    float2 proj_idx : POSITION11;
};
struct MATERIAL_OUTPUT
{
    float4 position : SV_Position;
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
    float4 attributes : Attributes;
};
struct WORLD_COORDINATE_INPUT
{
    float3 position;
    float3 normal;
    float4 tangent;
    float weights[8];
    float joints[8];
    SWING_INPUT SWI;
    MORPH_INPUT MI;
    SOFTBODY_INPUT SI;
    LATTICE_DEFORM_INPUT LDI;
    PROJECTION_INPUT VPI;
    INSTANCING_INPUT ISI;
    int instance_id;
};
float4x4 fViewProj;
int iDebugView;
float4 CBTest__packed1;

void FMorph(inout WORLD_COORDINATE_INPUT WI)
{
}

float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

float3x4 FWorldMatrix(WORLD_COORDINATE_INPUT param)
{
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = param.weights;
    in_skin.joints = param.joints;
    return FSkinning(in_skin);
}

void FInstancingMultiply(inout float3x4 wmat, INSTANCING_INPUT ISI)
{
}

void FWorldCoordinate(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        FMorph(param);
        float3x4 wmat = FWorldMatrix(param);
        FInstancingMultiply(wmat, param.ISI);
        wpos = mul(wmat, float4(param.position, 1));
        wn = mul(wmat, float4(param.normal, 0));
        wt = mul(wmat, float4(param.tangent.xyz, 0));
        wb = cross(wt, wn) * param.tangent.w;
    }
}

void FVertexDisplacement(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
}

float3 hsv2rgb(float3 hsv)
{
    float3 rgb = 0;
    if (hsv.y < 0)
    {
        rgb = hsv.zzz;
    }
    else
    {
        hsv.x *= 6.0;
        float i = floor(hsv.x);
        float f = hsv.x - i;
        float aa = hsv.z * (1.0 - hsv.y);
        float bb = hsv.z * (1.0 - hsv.y * f);
        float cc = hsv.z * (1.0 - hsv.y * (1.0 - f));
        if (i - 1 < 0)
        {
            rgb = float3(hsv.z, cc, aa);
        }
        else
            if (i - 2 < 0)
            {
                rgb = float3(bb, hsv.z, aa);
            }
            else
                if (i - 3 < 0)
                {
                    rgb = float3(aa, hsv.z, cc);
                }
                else
                    if (i - 4 < 0)
                    {
                        rgb = float3(aa, bb, hsv.z);
                    }
                    else
                        if (i - 5 < 0)
                        {
                            rgb = float3(cc, aa, hsv.z);
                        }
                        else
                        {
                            rgb = float3(hsv.z, aa, bb);
                        }
    }
    return rgb;
}

float3 FLinearColor(float3 color)
{
    return color;
}

MATERIAL_OUTPUT __impl_VS_MaterialDebug(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    wb = normalize(wb);
    O.position = mul(float4(wpos, 1), fViewProj);
    O.wnormal = wn;
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = I.uv_primary;
    O.uv_secondary = I.uv_secondary;
    O.uv_unique = I.uv_unique;
    O.uv_extend = I.uv_extend;
    float3 cb = float3(0, 0, 0);
    {
        int __sw = (int)(iDebugView);
        if (__sw == 9)
        {
            {
                if (dot(float3(1, 1, 1), SWI.origin) > 0)
                {
                    cb = SWI.origin;
                }
                else
                {
                    cb = hsv2rgb(float3(frac((float)I.joints[0] / 16.0), 0.8, 1.0)) * I.weights[0];
                    cb += hsv2rgb(float3(frac((float)I.joints[1] / 16.0), 0.8, 1.0)) * I.weights[1];
                    cb += hsv2rgb(float3(frac((float)I.joints[2] / 16.0), 0.8, 1.0)) * I.weights[2];
                    cb += hsv2rgb(float3(frac((float)I.joints[3] / 16.0), 0.8, 1.0)) * I.weights[3];
                    cb += hsv2rgb(float3(frac((float)I.joints[4] / 16.0), 0.8, 1.0)) * I.weights[4];
                    cb += hsv2rgb(float3(frac((float)I.joints[5] / 16.0), 0.8, 1.0)) * I.weights[5];
                    cb += hsv2rgb(float3(frac((float)I.joints[6] / 16.0), 0.8, 1.0)) * I.weights[6];
                    cb += hsv2rgb(float3(frac((float)I.joints[7] / 16.0), 0.8, 1.0)) * I.weights[7];
                }
            }
        }
        else if (__sw == 10)
        {
            {
                if (dot(float3(1, 1, 1), SWI.origin) > 0)
                {
                    if (SWI.weight > 0)
                        cb = hsv2rgb(float3((1.0 - SWI.weight) * 0.8, 0.8, 1.0));
                }
                else
                {
                    float v = 0;
                    if (I.joints[7] == CBTest__packed1.w)
                        v = I.weights[7];
                    if (I.joints[6] == CBTest__packed1.w)
                        v = I.weights[6];
                    if (I.joints[5] == CBTest__packed1.w)
                        v = I.weights[5];
                    if (I.joints[4] == CBTest__packed1.w)
                        v = I.weights[4];
                    if (I.joints[3] == CBTest__packed1.w)
                        v = I.weights[3];
                    if (I.joints[2] == CBTest__packed1.w)
                        v = I.weights[2];
                    if (I.joints[1] == CBTest__packed1.w)
                        v = I.weights[1];
                    if (I.joints[0] == CBTest__packed1.w)
                        v = I.weights[0];
                    if (v > 0)
                        cb = hsv2rgb(float3((1.0 - v) * 0.8, 0.8, 1.0));
                }
            }
        }
        else if (__sw == 11)
        {
            {
                float n = 0;
                if (I.weights[0] > 0.0)
                    n++;
                if (I.weights[1] > 0.0)
                    n++;
                if (I.weights[2] > 0.0)
                    n++;
                if (I.weights[3] > 0.0)
                    n++;
                if (I.weights[4] > 0.0)
                    n++;
                if (I.weights[5] > 0.0)
                    n++;
                if (I.weights[6] > 0.0)
                    n++;
                if (I.weights[7] > 0.0)
                    n++;
                if (n > 0.0)
                    cb = hsv2rgb(float3((n - 1.0) / 8.0, 0.8, 1.0));
            }
        }
        else if (__sw == 13)
        {
            cb = FLinearColor(I.vcolor.xyz);
        }
    }
    O.vcolor.xyz = cb;
    O.vcolor.w = I.valpha;
    O.occlusion = I.occlusion;
    return O;
}

struct __OUT_MATERIAL_OUTPUT
{
    float4 position : POSITION;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
};
__OUT_MATERIAL_OUTPUT VS_MaterialDebug(__IN_MATERIAL_INPUT __in_I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : POSITION12 = 0)
{
    MATERIAL_INPUT I = (MATERIAL_INPUT)0;
    I.position = __in_I.position;
    I.normal = __in_I.normal;
    I.tangent = __in_I.tangent;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.weights[0] = __in_I.weights__0.x;
    I.weights[1] = __in_I.weights__0.y;
    I.weights[2] = __in_I.weights__0.z;
    I.weights[3] = __in_I.weights__0.w;
    I.weights[4] = __in_I.weights__1.x;
    I.weights[5] = __in_I.weights__1.y;
    I.weights[6] = __in_I.weights__1.z;
    I.weights[7] = __in_I.weights__1.w;
    I.joints[0] = __in_I.joints__0.x;
    I.joints[1] = __in_I.joints__0.y;
    I.joints[2] = __in_I.joints__0.z;
    I.joints[3] = __in_I.joints__0.w;
    I.joints[4] = __in_I.joints__1.x;
    I.joints[5] = __in_I.joints__1.y;
    I.joints[6] = __in_I.joints__1.z;
    I.joints[7] = __in_I.joints__1.w;
    I.vcolor = __in_I.vcolor;
    I.valpha = __in_I.valpha;
    I.occlusion = __in_I.occlusion;
    MATERIAL_OUTPUT __o = __impl_VS_MaterialDebug(I, SWI, MI, SI, LDI, ISI, VPI, instance_id);
    __OUT_MATERIAL_OUTPUT __out = (__OUT_MATERIAL_OUTPUT)0;
    __out.position = __o.position;
    __out.wnormal = __o.wnormal;
    __out.wposition = __o.wposition;
    __out.wtangent = __o.wtangent;
    __out.wbinormal = __o.wbinormal;
    __out.uv_primary = __o.uv_primary;
    __out.uv_secondary = __o.uv_secondary;
    __out.uv_unique = __o.uv_unique;
    __out.uv_extend = __o.uv_extend;
    __out.vcolor = __o.vcolor;
    __out.occlusion = __o.occlusion;
    return __out;
}
