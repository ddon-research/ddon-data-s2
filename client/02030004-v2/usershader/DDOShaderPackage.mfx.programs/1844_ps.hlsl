float4 __reserved0 : register(c0);
float4x4 fViewI;
float4x4 fProj;
float4 CBScreen__packed1;
float4 CBRSMIndirectLighting__packed10;
float fRSMUpsamplingSize;
sampler2D SSClampPoint__tGBuffer;
sampler2D SSClampPoint__tDepthMap;
sampler2D SSClampPoint__tDSFBuffer;
float4 __tDSFBuffer__invsize;
sampler2D SSClampPoint__tIndirectLighting;
float4 __tIndirectLighting__invsize;

float3 FDeferredLightingDecodeNormal(float2 enc)
{
    float2 fenc = enc * 4 - 2;
    float f = dot(fenc, fenc);
    float g = sqrt(1 - f / 4);
    float3 n;
    n.xy = fenc * g;
    n.z = 1 - f / 2;
    n = mul(float4(n, 0), fViewI).xyz;
    n = normalize(n);
    return n;
}

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

float4 FDeferredLightingEncodeOutput(float4 Output)
{
    return Output;
}

float4 __impl_PS_DeferredLighting_BilateralUpsampling(float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * CBScreen__packed1.zw.xy;
    float2 encoded = tex2D(SSClampPoint__tGBuffer, suv.xy).xy;
    float3 normal = FDeferredLightingDecodeNormal(encoded.xy);
    float depth = tex2D(SSClampPoint__tDepthMap, suv.xy).x;
    float viewDepth = calcViewDepth(depth);
    viewDepth = viewDepth > 2.0 * CBRSMIndirectLighting__packed10.y ? 2.0 * CBRSMIndirectLighting__packed10.y : viewDepth;
    float depthCoeff = 1.0;
    float normalCoeff = 8.0;
    float size = fRSMUpsamplingSize;
    float2 t = svpos.xy / (fRSMUpsamplingSize * 2.0);
    float2 ft = frac(t.xy);
    float2 tc = t - ft;
    tc -= 1.0 / 800.0;
    tc.xy *= fRSMUpsamplingSize * 2.0;
    tc.xy *= CBScreen__packed1.zw.xy;
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 0.0;
    int2 offset[4];
    offset[0] = int2(0, 0);
    offset[1] = int2(1, 0);
    offset[2] = int2(0, 1);
    offset[3] = int2(1, 1);
    float weightBilinear[4];
    weightBilinear[0] = (1.0 - ft.x) * (1.0 - ft.y);
    weightBilinear[1] = ft.x * (1.0 - ft.y);
    weightBilinear[2] = (1.0 - ft.x) * ft.y;
    weightBilinear[3] = ft.x * ft.y;
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float4 e = tex2D(SSClampPoint__tDSFBuffer, tc.xy + offset[i] * __tDSFBuffer__invsize.xy).xyzw;
        float d = CBRSMIndirectLighting__packed10.y * e.w;
        float3 n = e.xyz;
        float depthDiff = abs(viewDepth.x - d);
        float depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float normalWeight = pow(saturate(dot(normal, n)), normalCoeff);
        float weight = weightBilinear[i] * depthWeight * normalWeight;
        float3 l = weight * tex2D(SSClampPoint__tIndirectLighting, tc.xy + offset[i] * __tIndirectLighting__invsize.xy).xyz;
        samp += l;
        weightTotal += weight;
    }
    samp /= weightTotal;
    return FDeferredLightingEncodeOutput(float4(samp, 0.0));
}

float4 PS_DeferredLighting_BilateralUpsampling(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_BilateralUpsampling(position, sposition);
}
