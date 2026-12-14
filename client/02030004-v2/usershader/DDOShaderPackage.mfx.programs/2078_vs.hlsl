float4 __reserved0 : register(c0);
struct BLOOM_FILTER_OUTPUT
{
    float4 position : POSITION;
    float4 texcoord0 : TEXCOORD;
    float4 texcoord1 : TEXCOORD1;
    float4 texcoord2 : TEXCOORD2;
    float4 texcoord3 : TEXCOORD3;
    float4 texcoord4 : TEXCOORD4;
    float4 texcoord5 : TEXCOORD5;
    float4 texcoord6 : TEXCOORD6;
    float4 texcoord7 : TEXCOORD7;
};
float4 CBScreen__packed1;

BLOOM_FILTER_OUTPUT VS_BloomConeBlur(float2 position : POSITION, float2 texcoord : TEXCOORD)
{
    BLOOM_FILTER_OUTPUT O = (BLOOM_FILTER_OUTPUT)0;
    float2 ofs = CBScreen__packed1.zw * 0.5;
    O.position = float4(position, 0, 1);
    O.texcoord0 = float4(texcoord + float2(-ofs.x, -ofs.y), texcoord + float2(+ofs.x, -ofs.y));
    O.texcoord1 = float4(texcoord + float2(-ofs.x, +ofs.y), texcoord + float2(+ofs.x, +ofs.y));
    return O;
}

