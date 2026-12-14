float4 __reserved0 : register(c0);
struct TVNOISE_FILTER_OUTPUT
{
    float4 position;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
};
float4 fTVNoisePower;
float4 CBTVNoiseFilter__packed1;
float4 fTVNoiseHVSync;
float4 fTVNoiseBlankWidth;
float4 fTVNoiseBlankColor;
float4 CBFilter__packed0;
sampler2D SSWrapPoint__tTVNoiseMap;
sampler2D SSPoint__tBaseMap;
sampler2D SSWrapPoint__tTVNoiseMaskMap;

float4 __impl_PS_TVNoiseFilter(TVNOISE_FILTER_OUTPUT I)
{
    float2 sync_noise_texcoord;
    float2 sync_x_texcoord = {fTVNoiseHVSync.w, I.texcoord1.y};
    float sync_x_w = (tex2D(SSWrapPoint__tTVNoiseMap, sync_x_texcoord).x - 0.5) * 2 * fTVNoiseHVSync.x;
    sync_noise_texcoord = frac((I.texcoord0 + float2(sync_x_w, fTVNoiseHVSync.y)) / fTVNoiseBlankWidth) * fTVNoiseBlankWidth;
    float2 screen_uv_size = CBFilter__packed0.zw - CBFilter__packed0.xy;
    float3 color_org;
    if (sync_noise_texcoord.x >= 0.0 && sync_noise_texcoord.x <= 1.0 && sync_noise_texcoord.y >= 0.0 && sync_noise_texcoord.y <= 1.0)
    {
        float2 ltex = sync_noise_texcoord * screen_uv_size + CBFilter__packed0.xy;
        color_org = tex2D(SSPoint__tBaseMap, ltex).xyz;
    }
    else
    {
        color_org = fTVNoiseBlankColor.xyz;
    }
    float4 tv_noise_y = tex2D(SSWrapPoint__tTVNoiseMap, I.texcoord1 * fTVNoisePower.z + CBTVNoiseFilter__packed1.xy) - 0.5;
    float4 tv_noise_c = tex2D(SSWrapPoint__tTVNoiseMap, I.texcoord1 * fTVNoisePower.w + CBTVNoiseFilter__packed1.xy) - 0.5;
    float3 tv_mask = tex2D(SSWrapPoint__tTVNoiseMaskMap, I.texcoord1 / CBTVNoiseFilter__packed1.zw.x).xyz;
    const float3x3 rgb2yuv = {0.299, -0.169, 0.5, 0.587, -0.331, -0.419, 0.114, 0.5, -0.081};
    const float3x3 yuv2rgb = {1.0, 1.0, 1.0, 0.0, -0.344, 1.772, 1.402, -0.714, 0.0};
    float3 yuv = mul(color_org, rgb2yuv);
    float shock_noise_pow = fTVNoiseHVSync.z;
    tv_noise_y *= 1.0 + shock_noise_pow;
    tv_noise_c *= 1.0 + shock_noise_pow;
    yuv.x += fTVNoisePower.x * tv_noise_y.x;
    yuv.y += fTVNoisePower.y * tv_noise_c.y;
    yuv.z += fTVNoisePower.y * tv_noise_c.z;
    float alpha = (1.0 - tv_mask.x) * CBTVNoiseFilter__packed1.zw.y;
    float3 result = mul(yuv, yuv2rgb) * (1.0 - alpha);
    return float4(result, 1.0);
}

struct __VPOS_TVNOISE_FILTER_OUTPUT
{
    float2 position : VPOS;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
};
float4 PS_TVNoiseFilter(__VPOS_TVNOISE_FILTER_OUTPUT __in_I) : COLOR
{
    TVNOISE_FILTER_OUTPUT I = (TVNOISE_FILTER_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord0 = __in_I.texcoord0;
    I.texcoord1 = __in_I.texcoord1;
    return __impl_PS_TVNoiseFilter(I);
}
