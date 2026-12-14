float4 __reserved0 : register(c0);
struct SB_IC_OUTPUT
{
    float4 position;
    float3 normal : TEXCOORD;
    float depth : TEXCOORD1;
};

float SbNormalPackF16(float3 a)
{
    float2 s;
    s.x = atan2(a.y, a.x) / 3.1415927;
    s.y = a.z;
    s = floor((s + 1.0) * 0.5 * 255.0);
    return s.x + s.y * 256.0;
}

float4 __impl_SbCreateDepthNormFrontPS(SB_IC_OUTPUT IN)
{
    float3 wn = {0, 0, 0};
    wn = normalize(IN.normal);
    float pack = SbNormalPackF16(wn);
    float d = IN.depth - 0.01;
    return float4(pack, d, 0, 0);
}

struct __VPOS_SB_IC_OUTPUT
{
    float2 position : VPOS;
    float3 normal : TEXCOORD;
    float depth : TEXCOORD1;
};
float4 SbCreateDepthNormFrontPS(__VPOS_SB_IC_OUTPUT __in_IN) : COLOR
{
    SB_IC_OUTPUT IN = (SB_IC_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.normal = __in_IN.normal;
    IN.depth = __in_IN.depth;
    return __impl_SbCreateDepthNormFrontPS(IN);
}
