float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
struct SB_PSMRTOUT3
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
};
float4 CBSoftBodyQuad__packed0;
float fWindDisable;
float3x4 fSbLWMatrix;
float3x4 fSbLWMatrixInv;
float4 CBSoftBodySim__packed0;
float4 fSbGravity;
float4 CBSoftBodyRtParam2__packed0;
float4 CBSoftBodyRtParam2__packed1;
float4 CBSoftBodyRtParam2__packed2;
float4 CBSoftBodyRtParam2__packed3;
float4 CBSoftBodyRtParam2__packed4;
float4 CBSoftBodyRtParam2__packed5;
float4 CBSoftBodyRtParam2__packed6;
float4 fSbDirectGrassWind[8];
float fSbDirectGrassWindStrength[8];
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex5;
float4 __tSoftBodySrcTex5__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;

float fSbRand(float4 t)
{
    float a = t.x + t.z * 0.0001 + 0.27272728 - floor(t.x);
    a *= a;
    float b = t.y + a;
    b -= floor(b);
    float c = t.z + b;
    c -= floor(c);
    return c;
}

float2 SbIdxToTexCoord(float idx, float2 WH)
{
    float v = floor(idx / WH.x);
    float u = idx - WH.x * v;
    return float2((u + CBSoftBodyQuad__packed0.x) / WH.x, (v + CBSoftBodyQuad__packed0.x) / WH.y);
}

float3 FLocalWindLoopSlot0(float3 world_position)
{
    return 0;
}

float3 FLocalWindLoopSlot1(float3 world_position)
{
    return 0;
}

float3 FLocalWindLoopSlot2(float3 world_position)
{
    return 0;
}

float3 FLocalWind(float3 world_position)
{
    float3 ret = (float3)0;
    ret += FLocalWindLoopSlot0(world_position);
    ret += FLocalWindLoopSlot1(world_position);
    ret += FLocalWindLoopSlot2(world_position);
    return ret * fWindDisable;
}

SB_PSMRTOUT3 __impl_SbIntegratePS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT3 Output = (SB_PSMRTOUT3)0;
    float3 xPrev = {0.0, 0.0, 0.0};
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float3 xNext = {0.0, 0.0, 0.0};
    xPrev = float3(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).x);
    xCurr = float4(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).xy);
    float3 a = float3(0, 0, 0);
    a += mul(fSbLWMatrix, float4(fSbGravity.xyz, 0));
    if (CBSoftBodyRtParam2__packed0.w > 0.5)
    {
        float rnd = fSbRand(float4(xCurr.xz, xPrev.xz));
        int idx = CBSoftBodyRtParam2__packed1.x;
        xNext = float3(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(SbIdxToTexCoord(idx, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z)) + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(SbIdxToTexCoord(idx, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z)) + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).x);
        xNext = mul(fSbLWMatrixInv, float4(xNext, 1));
        a += FLocalWind(xNext) * (rnd + 0.5);
    }
    float4 windNormal = {0.0, 0.0, 0.0, 0.0};
    windNormal = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0));
    if (CBSoftBodyRtParam2__packed1.z > 0.5)
    {
        float2 idxx = SbIdxToTexCoord(windNormal.x, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z));
        float2 idxy = SbIdxToTexCoord(windNormal.y, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z));
        float2 idxz = SbIdxToTexCoord(windNormal.z, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z));
        float3 wnv0 = float3(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(idxx + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(idxx + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).x);
        float3 wnv1 = float3(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(idxy + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(idxy + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).x);
        float3 wnv2 = float3(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(idxz + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(idxz + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).x);
        float3 windn = normalize(cross(wnv0 - wnv1, wnv0 - wnv2));
        if (abs(CBSoftBodyRtParam2__packed3.w) < 0.01 && abs(CBSoftBodyRtParam2__packed5.w) < 0.01)
        {
            {
                a += dot(mul(fSbLWMatrix, float4(CBSoftBodyRtParam2__packed0.xyz, 0)), windn) * CBSoftBodyRtParam2__packed1.y * windn;
            }
            [unroll] for (uint i = 0; i < 8; ++i)
            {
                float3 windPos = mul(fSbLWMatrix, float4(fSbDirectGrassWind[i].xyz, 1));
                float windRadius = fSbDirectGrassWind[i].w * 2.0;
                float windStrength = fSbDirectGrassWindStrength[i];
                float3 windHeading = xCurr.xyz - windPos;
                if (length(windHeading) < windRadius)
                {
                    windHeading = normalize(windHeading);
                    a += dot(windHeading, windn) * windStrength * windn;
                }
            }
        }
        if (abs(CBSoftBodyRtParam2__packed3.w) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(CBSoftBodyRtParam2__packed2.xyz, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(CBSoftBodyRtParam2__packed3.xyz, normal) + d) / v;
                if (h > 0.0 && h <= CBSoftBodyRtParam2__packed6.z)
                {
                    float3 p = CBSoftBodyRtParam2__packed3.xyz + (h + CBSoftBodyRtParam2__packed2.w) * CBSoftBodyRtParam2__packed2.xyz;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < CBSoftBodyRtParam2__packed2.w)
                    {
                        float radius = max(0.01, CBSoftBodyRtParam2__packed2.w);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(CBSoftBodyRtParam2__packed6.x)) * CBSoftBodyRtParam2__packed3.w;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
        if (abs(CBSoftBodyRtParam2__packed5.w) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(CBSoftBodyRtParam2__packed4.xyz, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(CBSoftBodyRtParam2__packed5.xyz, normal) + d) / v;
                if (h > 0.0 && h <= CBSoftBodyRtParam2__packed6.w)
                {
                    float3 p = CBSoftBodyRtParam2__packed5.xyz + (h + CBSoftBodyRtParam2__packed4.w) * CBSoftBodyRtParam2__packed4.xyz;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < CBSoftBodyRtParam2__packed4.w)
                    {
                        float radius = max(0.01, CBSoftBodyRtParam2__packed4.w);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(CBSoftBodyRtParam2__packed6.y)) * CBSoftBodyRtParam2__packed5.w;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
    }
    if (isnan(a.x) == 1 || isnan(a.y) == 1 || isnan(a.z) == 1)
    {
        a = float3(0, 0, 0);
    }
    xNext = xCurr.xyz * (1.0 + CBSoftBodySim__packed0.y) - xPrev * CBSoftBodySim__packed0.y + a * CBSoftBodySim__packed0.z * CBSoftBodySim__packed0.x;
    float sound_diff = length(xNext - xCurr.xyz);
    Output.Color0 = float4(xNext.xy, 0.0, 1.0);
    Output.Color1 = float4(xNext.z, xCurr.w, 0.0, 1.0);
    Output.Color2 = float4(sound_diff, windNormal.w, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT3 SbIntegratePS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbIntegratePS_XBOX(IN);
}
