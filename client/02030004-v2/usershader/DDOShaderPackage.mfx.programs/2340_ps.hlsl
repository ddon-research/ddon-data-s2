float4 __reserved0 : register(c0);
struct WATER_RIPPLE_OUTPUT
{
    float4 svposition;
    float2 texcoord : TEXCOORD;
    float height : TEXCOORD1;
};
float4 CBWaterRipple__packed0;
sampler2D SSAnisotoropic__tBaseMap;

float4 encodeRippleHeight(float h)
{
    h = h / CBWaterRipple__packed0.x;
    return float4(max(0, h), max(0, -h), 0, 0);
}

float4 __impl_PS_WaterRipple(WATER_RIPPLE_OUTPUT I)
{
    float h = tex2D(SSAnisotoropic__tBaseMap, I.texcoord).x - 32.0 / 63.0;
    if (abs(h) < 1.0 / 63.0)
    {
        h = 0;
    }
    h *= 2.0 * I.height;
    return encodeRippleHeight(h);
}

struct __VPOS_WATER_RIPPLE_OUTPUT
{
    float2 svposition : VPOS;
    float2 texcoord : TEXCOORD;
    float height : TEXCOORD1;
};
float4 PS_WaterRipple(__VPOS_WATER_RIPPLE_OUTPUT __in_I) : COLOR
{
    WATER_RIPPLE_OUTPUT I = (WATER_RIPPLE_OUTPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.height = __in_I.height;
    return __impl_PS_WaterRipple(I);
}
