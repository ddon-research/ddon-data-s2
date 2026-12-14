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
float4 fBloomGaussOffsets[7];

BLOOM_FILTER_OUTPUT VS_BloomGaussBlur(float2 position : POSITION, float2 texcoord : TEXCOORD)
{
    BLOOM_FILTER_OUTPUT O = (BLOOM_FILTER_OUTPUT)0;
    O.position = float4(position, 0, 1);
    O.texcoord0 = float4(texcoord, 0, 0);
    O.texcoord1 = float4(texcoord - fBloomGaussOffsets[0].xy, texcoord + fBloomGaussOffsets[0].xy);
    O.texcoord2 = float4(texcoord - fBloomGaussOffsets[1].xy, texcoord + fBloomGaussOffsets[1].xy);
    O.texcoord3 = float4(texcoord - fBloomGaussOffsets[2].xy, texcoord + fBloomGaussOffsets[2].xy);
    O.texcoord4 = float4(texcoord - fBloomGaussOffsets[3].xy, texcoord + fBloomGaussOffsets[3].xy);
    O.texcoord5 = float4(texcoord - fBloomGaussOffsets[4].xy, texcoord + fBloomGaussOffsets[4].xy);
    O.texcoord6 = float4(texcoord - fBloomGaussOffsets[5].xy, texcoord + fBloomGaussOffsets[5].xy);
    O.texcoord7 = float4(texcoord - fBloomGaussOffsets[6].xy, texcoord + fBloomGaussOffsets[6].xy);
    return O;
}

