float4 __reserved0 : register(c0);
struct DEVELOP_OUTPUT
{
    float4 Pos;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4 CBDevelopFlags__packed0;
float3x4 fWorld;
samplerCUBE SSDevelop__tCubeMap;
sampler2D SSDevelop__tBaseMap;
float4 __tBaseMap__invsize;

float4 getDevelopTexCubeFace(float2 uv)
{
    uv *= 2.0;
    uv -= 1.0;
    float3 vec = float3(0, 0, 0);
    {
        int __sw = (int)(CBDevelopFlags__packed0.y);
        if (__sw == 0)
        {
            vec = float3(-uv.x, -uv.y, -1.0);
            vec = normalize(vec);
        }
        else if (__sw == 1)
        {
            vec = float3(uv.x, -uv.y, +1.0);
            vec = normalize(vec);
        }
        else if (__sw == 2)
        {
            vec = float3(uv.x, -1.0, -uv.y);
            vec = normalize(vec);
        }
        else if (__sw == 3)
        {
            vec = float3(uv.x, +1.0, uv.y);
            vec = normalize(vec);
        }
        else if (__sw == 4)
        {
            vec = float3(-1.0, -uv.y, uv.x);
            vec = normalize(vec);
        }
        else if (__sw == 5)
        {
            vec = float3(+1.0, -uv.y, -uv.x);
            vec = normalize(vec);
        }
        else
        {
            vec = mul(fWorld, float4(uv.x, -uv.y, -1.0, 0.0));
        }
    }
    return texCUBE(SSDevelop__tCubeMap, vec);
}

float4 getDevelopTexCubeRefrect(float2 uv)
{
    uv *= 2.0;
    uv -= 1.0;
    float len = length(uv.x * uv.x + uv.y * uv.y);
    float3 normal;
    normal.x = uv.x;
    normal.y = -uv.y;
    normal.z = sqrt(1.0 - len);
    float a;
    if (len > 1.0)
        a = 0.0;
    else
        a = 1.0;
    float3 dir = mul(fWorld, float4(reflect(float3(0, 0, -1), normalize(normal)), 0));
    return texCUBE(SSDevelop__tCubeMap, dir) * a;
}

float4 getDevelopTexEdgeFont(float2 uv)
{
    float4 pixel = tex2D(SSDevelop__tBaseMap, uv);
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    float4 c4;
    float4 c5;
    float4 c6;
    float4 c7;
    c0 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, 0) * __tBaseMap__invsize.xy);
    c1 = tex2D(SSDevelop__tBaseMap, uv + int2(+1, 0) * __tBaseMap__invsize.xy);
    c2 = tex2D(SSDevelop__tBaseMap, uv + int2(0, -1) * __tBaseMap__invsize.xy);
    c3 = tex2D(SSDevelop__tBaseMap, uv + int2(0, +1) * __tBaseMap__invsize.xy);
    c4 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, 1) * __tBaseMap__invsize.xy);
    c5 = tex2D(SSDevelop__tBaseMap, uv + int2(+1, 1) * __tBaseMap__invsize.xy);
    c6 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, -1) * __tBaseMap__invsize.xy);
    c7 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, +1) * __tBaseMap__invsize.xy);
    float g = min((c0.x + c1.x + c2.x + c3.x + c4.x + c5.x + c6.x + c7.x) * 0.5, 1);
    return float4(pixel.x, pixel.x, pixel.x, max(g, pixel.x));
}

float4 getDevelopTexture(float2 uv)
{
    float4 pixel = float4(0, 0, 0, 0);
    {
        int __sw = (int)(CBDevelopFlags__packed0.z);
        if (__sw == 1)
        {
            pixel = getDevelopTexCubeFace(uv);
        }
        else if (__sw == 3)
        {
            pixel = getDevelopTexCubeRefrect(uv);
        }
        else if (__sw == 2)
        {
            pixel = getDevelopTexEdgeFont(uv);
        }
        else
        {
            pixel = tex2D(SSDevelop__tBaseMap, uv);
        }
    }
    return pixel;
}

float4 __impl_PS_Develop(DEVELOP_OUTPUT Input)
{
    float4 pixel = getDevelopTexture(Input.TexCoord);
    {
        int __sw = (int)(CBDevelopFlags__packed0.x);
        if (__sw == 2)
        {
            pixel = float4(pixel.x, pixel.x, pixel.x, 1.0);
        }
        else if (__sw == 3)
        {
            pixel = float4(pixel.y, pixel.y, pixel.y, 1.0);
        }
        else if (__sw == 4)
        {
            pixel = float4(pixel.z, pixel.z, pixel.z, 1.0);
        }
        else if (__sw == 5)
        {
            pixel = float4(pixel.w, pixel.w, pixel.w, 1.0);
        }
        else if (__sw == 1)
        {
            pixel.w = 1.0;
        }
        else if (__sw == 6)
        {
            pixel.w = 1.0;
        }
        else if (__sw == 7)
        {
            pixel.w = 1.0;
        }
        else if (__sw == 8)
        {
            pixel.xyz += 1.0;
            pixel.xyz *= 0.5;
            pixel.w = 1.0;
        }
        else if (__sw == 10)
        {
            pixel = float4(1, 1, 1, pixel.x);
        }
    }
    return pixel * Input.Color;
}

struct __VPOS_DEVELOP_OUTPUT
{
    float2 Pos : VPOS;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4 PS_Develop(__VPOS_DEVELOP_OUTPUT __in_Input) : COLOR
{
    DEVELOP_OUTPUT Input = (DEVELOP_OUTPUT)0;
    Input.Pos = float4(__in_Input.Pos, 0.0, 1.0);
    Input.Color = __in_Input.Color;
    Input.TexCoord = __in_Input.TexCoord;
    return __impl_PS_Develop(Input);
}
