float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
struct SB_PSMRTOUT
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
};
float4 CBSoftBodyQuad__packed0;
float4 CBSoftBodyCollision__packed0;
float4 CBSoftBodyCollision__packed1;
float4 CBSoftBodyCollision__packed2;
float4 CBSoftBodyCollision__packed4;
float4x4 fSbViewProj2;
float3 fSbViewVecInv2;
float4 CBSoftBodyRtParam__packed0;
sampler1D SSPoint__tSoftBodyTexSphere;
float4 __tSoftBodyTexSphere__invsize;
sampler1D SSPoint__tSoftBodyTexBox;
float4 __tSoftBodyTexBox__invsize;
sampler1D SSPoint__tSoftBodyTexCapsule;
float4 __tSoftBodyTexCapsule__invsize;
sampler2D SSLinear__tSoftBodyTexTerrain;
float4 __tSoftBodyTexTerrain__invsize;
sampler1D SSPoint__tSoftBodyTexTriangle;
float4 __tSoftBodyTexTriangle__invsize;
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
sampler2D SSPoint__tSoftBodySrcTex6;
float4 __tSoftBodySrcTex6__invsize;

float3 SbSphereConstraint(float3 position, float3 center, float radius, float myr)
{
    float3 delta = position - center;
    float distance = length(delta);
    if (distance < radius + myr)
        return (radius - distance + myr) * delta / distance;
    else
        return 0;
}

float3 SbNormalUnpackF32(float a)
{
    float third7Bit = floor(a / 65536.0);
    a = a - third7Bit * 65536.0;
    float second8Bit = floor(a / 256.0);
    a = a - second8Bit * 256.0;
    float first8Bit = floor(a);
    return float3(first8Bit / 255.0 * 2.0 - 1.0, second8Bit / 255.0 * 2.0 - 1.0, third7Bit / 127.0 * 2.0 - 1.0);
}

float3 SbBoxConstraint(float3 position, float3 normals[3], float dist[3], float extent[3])
{
    float d[3];
    bool inside = 1;
    float3 delta = {0.0, 0.0, 0.0};
    for (int i = 0; i < 3; ++i)
    {
        d[i] = dot(position, normals[i]) + dist[i];
        if (abs(d[i]) > extent[i])
        {
            inside = 0;
        }
    }
    if (inside)
    {
        int n;
        if (abs(d[0]) > abs(d[2]))
        {
            if (abs(d[0]) > abs(d[1]))
            {
                n = 0;
            }
            else
            {
                n = 1;
            }
        }
        else
            if (abs(d[1]) > abs(d[2]))
            {
                n = 1;
            }
            else
            {
                n = 2;
            }
        float3 normal;
        float distance;
        if (d[n] > 0)
        {
            normal = normals[n];
            distance = d[n] - extent[n];
        }
        else
        {
            normal = -normals[n];
            distance = -d[n] - extent[n];
        }
        delta = -distance * normal;
    }
    return delta;
}

float3 SbCapsuleConstraint(float3 position, float3 origin, float3 axis, float length, float radius, float myr)
{
    float3 delta = position - origin;
    float l = clamp(dot(delta, axis), 0, length);
    float3 center = origin + l * axis;
    return SbSphereConstraint(position, center, radius, myr);
}

float SbPositionToTexCoordX(float x, float w)
{
    return 0.5 * (1 + x) + CBSoftBodyQuad__packed0.x / w;
}

float SbPositionToTexCoordY(float y, float h)
{
    return 0.5 * (1 - y) + CBSoftBodyQuad__packed0.x / h;
}

float2 SbPositionToTexCoord(float2 XY, float2 WH)
{
    return float2(SbPositionToTexCoordX(XY.x, WH.x), SbPositionToTexCoordY(XY.y, WH.y));
}

float fSbRand2(float3 t)
{
    float a = t.x + t.z * 0.0001 + 0.27272728 - floor(t.x);
    a *= a;
    float b = t.y + a;
    b -= floor(b);
    float c = t.z + b;
    c -= floor(c);
    float d = c;
    a += c * 0.0001 + 0.27272728 - floor(a);
    a *= a;
    b += a;
    b -= floor(b);
    c += b;
    c -= floor(c);
    return (c + d) * 0.5;
}

float3 SbTriangleConstraint(float3 q, float3 p0, float3 p1, float3 p2, float h, float3 rndSeed)
{
    float3 delta = float3(0.0, 0.0, 0.0);
    float3 v01 = p1 - p0;
    float3 v20 = p2 - p0;
    float3 normal = normalize(cross(v01, v20));
    float d = -dot(normal, p0);
    float randomize = fSbRand2(rndSeed) * CBSoftBodyCollision__packed4.w;
    float fNQ = dot(float4(q, 1.0), float4(normal, d)) - (h + randomize);
    if (fNQ <= 0)
    {
        delta = -(normal * fNQ);
        float3 newq = q + delta;
        float areaABC = dot(normal, cross(v01, v20));
        float areaPBC = dot(normal, cross(p1 - newq, p2 - newq));
        float a = areaPBC / areaABC;
        float areaPCA = dot(normal, cross(p2 - newq, p0 - newq));
        float b = areaPCA / areaABC;
        float c = 1.0 - a - b;
        if (a < 0.0 || b < 0.0 || c < 0.0)
        {
            delta = float3(0, 0, 0);
        }
    }
    return delta;
}

float3 SbPrimCollision(float3 xArg, float3 xRndSeed)
{
    float3 xCurr = xArg;
    int i;
    float myr = CBSoftBodyCollision__packed4.z;
    for (i = 0; i < CBSoftBodyCollision__packed0.y && i < 8; ++i)
    {
        float4 sphere = float4(0, 0, 0, 0);
        sphere = tex1Dlod(SSPoint__tSoftBodyTexSphere, float4(CBSoftBodyCollision__packed0.x * (i + 0.5) + 0 * __tSoftBodyTexSphere__invsize.x, 0, 0, 0));
        float3 center = sphere.xyz;
        float radius = sphere.w;
        xCurr.xyz += SbSphereConstraint(xCurr.xyz, center, radius, myr);
    }
    for (i = 0; i < CBSoftBodyCollision__packed1.y && i < 8; ++i)
    {
        float3 normals[3];
        float dist[3];
        float extent[3];
        float4 plane0 = float4(0, 0, 0, 0);
        float4 plane1 = float4(0, 0, 0, 0);
        float4 plane2 = float4(0, 0, 0, 0);
        plane0 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 0 * __tSoftBodyTexBox__invsize.x, 0, 0, 0));
        plane1 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 1 * __tSoftBodyTexBox__invsize.x, 0, 0, 0));
        plane2 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 2 * __tSoftBodyTexBox__invsize.x, 0, 0, 0));
        normals[0] = SbNormalUnpackF32(plane0.x);
        dist[0] = plane0.y;
        extent[0] = plane0.z;
        normals[1] = SbNormalUnpackF32(plane1.x);
        dist[1] = plane1.y;
        extent[1] = plane1.z;
        normals[2] = SbNormalUnpackF32(plane2.x);
        dist[2] = plane2.y;
        extent[2] = plane2.z;
        xCurr.xyz += SbBoxConstraint(xCurr.xyz, normals, dist, extent);
    }
    for (i = 0; i < CBSoftBodyCollision__packed2.y && i < 8; ++i)
    {
        float4 capsule0 = float4(0, 0, 0, 0);
        float4 capsule1 = float4(0, 0, 0, 0);
        capsule0 = tex1Dlod(SSPoint__tSoftBodyTexCapsule, float4(CBSoftBodyCollision__packed2.x * (2 * i + 0.5) + 0 * __tSoftBodyTexCapsule__invsize.x, 0, 0, 0));
        capsule1 = tex1Dlod(SSPoint__tSoftBodyTexCapsule, float4(CBSoftBodyCollision__packed2.x * (2 * i + 0.5) + 1 * __tSoftBodyTexCapsule__invsize.x, 0, 0, 0));
        xCurr.xyz += SbCapsuleConstraint(xCurr.xyz, capsule0.xyz, capsule1.xyz, capsule0.w, capsule1.w, myr);
    }
    if (CBSoftBodyCollision__packed2.w == 1)
    {
        float TEX_DEPTH_NORM_SIZE = 32;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        float4 depthNormTex = tex2Dlod(SSLinear__tSoftBodyTexTerrain, float4(texCoord + int2(0, 0) * __tSoftBodyTexTerrain__invsize.xy, 0, 0));
        if (localPos.z >= depthNormTex.y)
        {
            float diff = abs(localPos.z - depthNormTex.y);
            float boxDepth = length(viewVecInv);
            xCurr.y += boxDepth * diff;
        }
    }
    float triDeltaSq = 9999999.0;
    float3 triDelta = {0.0, 0.0, 0.0};
    for (i = 0; i < CBSoftBodyCollision__packed0.w && i < 16; ++i)
    {
        float3 p0 = float3(0, 0, 0);
        float3 p1 = float3(0, 0, 0);
        float3 p2 = float3(0, 0, 0);
        p0 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 0 * __tSoftBodyTexTriangle__invsize.x, 0, 0, 0)).xyz;
        p1 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 1 * __tSoftBodyTexTriangle__invsize.x, 0, 0, 0)).xyz;
        p2 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 2 * __tSoftBodyTexTriangle__invsize.x, 0, 0, 0)).xyz;
        float3 delta = SbTriangleConstraint(xCurr.xyz, p0, p1, p2, myr, xRndSeed);
        float deltaSq = length(delta);
        if (deltaSq > 0.01 && deltaSq < triDeltaSq)
        {
            triDeltaSq = deltaSq;
            triDelta = delta;
        }
    }
    xCurr.xyz += triDelta;
    return xCurr;
}

SB_PSMRTOUT __impl_SbSolveConstPS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT Output = (SB_PSMRTOUT)0;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xSkin = {0.0, 0.0, 0.0, 0.0};
    float4 xColN = {0.0, 0.0, 0.0, 0.0};
    xCurr = float4(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).xy);
    xSkin = float4(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).xy);
    xColN = float4(tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex6, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex6__invsize.xy, 0, 0)).xy);
    float weight = 1.0;
    if (xCurr.w < 0)
        weight = (abs(xCurr.w) - 0.17) * CBSoftBodyRtParam__packed0.z + CBSoftBodyRtParam__packed0.y;
    else
        weight = abs(xCurr.w) * CBSoftBodyRtParam__packed0.z + CBSoftBodyRtParam__packed0.y;
    weight = clamp(weight, 0, 1);
    xCurr.xyz = xCurr.xyz * weight + xSkin.xyz * (1.0 - weight);
    if (weight < 1e-5)
    {
        Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
        Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
        return Output;
    }
    xCurr.xyz = SbPrimCollision(xCurr.xyz, xSkin.xyz);
    if (CBSoftBodyCollision__packed4.x > 0.5)
    {
        float3 normal = normalize(xColN.xyz);
        float distance = dot(xCurr.xyz, normal) - dot(normal, xSkin.xyz) - xColN.w - CBSoftBodyCollision__packed4.y;
        if (distance < 0)
            xCurr.xyz -= normal * distance;
    }
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT SbSolveConstPS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbSolveConstPS_XBOX(IN);
}
