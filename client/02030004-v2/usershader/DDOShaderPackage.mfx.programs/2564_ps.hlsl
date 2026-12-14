float4 __reserved0 : register(c0);
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
struct SB_PSMRTOUT2
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
    float4 Color3 : COLOR3;
};
float3x4 fSbLWMatrix;
float3x4 fSbDiffMatrix;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;

int2 unpackU8U8(float Input)
{
    int2 Output;
    Output.y = (int)floor(Input / 256.0);
    Input = Input - (float)Output.y * 256.0;
    Output.x = (int)floor(Input);
    return Output;
}

float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

SB_PSMRTOUT2 __impl_SbPsSkinningPS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT2 Output = (SB_PSMRTOUT2)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float4 position = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    float4 joint = tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0));
    float4 weight = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0));
    float4 normal = tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0));
    float joints[8] = {unpackU8U8(joint.x), unpackU8U8(joint.y), unpackU8U8(joint.z), unpackU8U8(joint.w)};
    float weights[8] = {unpackU8U8(weight.x) / 255.0, unpackU8U8(weight.y) / 255.0, unpackU8U8(weight.z) / 255.0, unpackU8U8(weight.w) / 255.0};
    {
        SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
        in_skin.weights = weights;
        in_skin.joints = joints;
        float3x4 wmat = FSkinning(in_skin);
        float4x4 m1;
        float4x4 m2;
        m1._m00 = wmat._m00;
        m1._m01 = wmat._m01;
        m1._m02 = wmat._m02;
        m1._m03 = wmat._m03;
        m1._m10 = wmat._m10;
        m1._m11 = wmat._m11;
        m1._m12 = wmat._m12;
        m1._m13 = wmat._m13;
        m1._m20 = wmat._m20;
        m1._m21 = wmat._m21;
        m1._m22 = wmat._m22;
        m1._m23 = wmat._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m2._m00 = fSbLWMatrix._m00;
        m2._m01 = fSbLWMatrix._m01;
        m2._m02 = fSbLWMatrix._m02;
        m2._m03 = fSbLWMatrix._m03;
        m2._m10 = fSbLWMatrix._m10;
        m2._m11 = fSbLWMatrix._m11;
        m2._m12 = fSbLWMatrix._m12;
        m2._m13 = fSbLWMatrix._m13;
        m2._m20 = fSbLWMatrix._m20;
        m2._m21 = fSbLWMatrix._m21;
        m2._m22 = fSbLWMatrix._m22;
        m2._m23 = fSbLWMatrix._m23;
        m2._m30 = 0;
        m2._m31 = 0;
        m2._m32 = 0;
        m2._m33 = 1;
        float4x4 m = mul(m2, m1);
        m1._m00 = fSbDiffMatrix._m00;
        m1._m01 = fSbDiffMatrix._m01;
        m1._m02 = fSbDiffMatrix._m02;
        m1._m03 = fSbDiffMatrix._m03;
        m1._m10 = fSbDiffMatrix._m10;
        m1._m11 = fSbDiffMatrix._m11;
        m1._m12 = fSbDiffMatrix._m12;
        m1._m13 = fSbDiffMatrix._m13;
        m1._m20 = fSbDiffMatrix._m20;
        m1._m21 = fSbDiffMatrix._m21;
        m1._m22 = fSbDiffMatrix._m22;
        m1._m23 = fSbDiffMatrix._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m = mul(m1, m);
        wmat._m00 = m._m00;
        wmat._m01 = m._m01;
        wmat._m02 = m._m02;
        wmat._m03 = m._m03;
        wmat._m10 = m._m10;
        wmat._m11 = m._m11;
        wmat._m12 = m._m12;
        wmat._m13 = m._m13;
        wmat._m20 = m._m20;
        wmat._m21 = m._m21;
        wmat._m22 = m._m22;
        wmat._m23 = m._m23;
        wpos = mul(wmat, float4(position.xyz, 1));
        wn = mul(wmat, float4(normal.xyz, 0));
    }
    Output.Color0 = float4(wpos.xy, 0.0, 1.0);
    Output.Color1 = float4(wpos.z, position.w, 0.0, 1.0);
    Output.Color2 = float4(wn.xy, 0.0, 1.0);
    Output.Color3 = float4(wn.z, 0.0, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT2 SbPsSkinningPS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbPsSkinningPS_XBOX(IN);
}
