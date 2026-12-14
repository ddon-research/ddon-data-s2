float4 __reserved0 : register(c0);
struct VS_DOF_INPUT
{
    uint co : TEXCOORD;
    uint ro : TEXCOORD1;
};
struct GS_DOF_INPUT
{
    float4 position : POSITION;
    float4 position2 : TEXCOORD;
    float4 position3 : TEXCOORD1;
    float4 color : COLOR;
    uint btri : TEXCOORD2;
};
float4 CBDOFFilter__packed9;
float4 CBDOFFilter__packed10;
float4 CBDOFFilter__packed11;
float fDOFCorrectParamFar;
float4 CBScreen__packed1;
sampler2D __load__tDepthMap;
float4 __tDepthMap__invsize;
sampler2D __load__tBaseMap;
float4 __tBaseMap__invsize;

GS_DOF_INPUT VS_GSDOFFilter(VS_DOF_INPUT I)
{
    GS_DOF_INPUT O = (GS_DOF_INPUT)0;
    int3 suv = int3(I.co * 2, I.ro * 2, 0);
    float depth = dot(tex2Dlod(__load__tDepthMap, float4((suv.xy + 0.5) * __tDepthMap__invsize.xy, 0, suv.z)), float4(256.0 / 65793.0, 1.0 / 65793.0, 0.0, 65536.0 / 65793.0));
    float vz = tex2Dlod(__load__tDepthMap, float4((suv.xy + 0.5) * __tDepthMap__invsize.xy, 0, suv.z)).x - CBDOFFilter__packed9.w;
    float df;
    if (vz < 0)
    {
        df = clamp(vz * CBDOFFilter__packed11.w, 0, CBDOFFilter__packed10.z);
        O.btri = 0;
    }
    else
    {
        df = clamp(vz * fDOFCorrectParamFar, 0, CBDOFFilter__packed10.w);
        O.btri = 1;
    }
    float px = CBDOFFilter__packed11.z * df;
    if (px >= 1)
    {
        if (px > 8)
        {
            O.btri += 2;
        }
        float2 uv = (float2)suv.xy * CBScreen__packed1.zw;
        float3 col = tex2Dlod(__load__tBaseMap, float4(((suv + int3(0, 0, 0)).xy + 0.5) * __tBaseMap__invsize.xy, 0, (suv + int3(0, 0, 0)).z));
        col += tex2Dlod(__load__tBaseMap, float4(((suv + int3(0, 1, 0)).xy + 0.5) * __tBaseMap__invsize.xy, 0, (suv + int3(0, 1, 0)).z));
        col += tex2Dlod(__load__tBaseMap, float4(((suv + int3(0, -1, 0)).xy + 0.5) * __tBaseMap__invsize.xy, 0, (suv + int3(0, -1, 0)).z));
        col += tex2Dlod(__load__tBaseMap, float4(((suv + int3(1, 0, 0)).xy + 0.5) * __tBaseMap__invsize.xy, 0, (suv + int3(1, 0, 0)).z));
        col += tex2Dlod(__load__tBaseMap, float4(((suv + int3(-1, 0, 0)).xy + 0.5) * __tBaseMap__invsize.xy, 0, (suv + int3(-1, 0, 0)).z));
        col *= 0.2;
        O.position.x = uv.x * 2.0 - 1.0;
        O.position.y = uv.y * -2.0 + 1.0;
        O.position.z = 0;
        O.position.w = 1;
        O.position2 = O.position;
        O.position3 = O.position;
        float2 ofs = px * CBScreen__packed1.zw * 2;
        O.position.x -= ofs.x * 3;
        O.position.y += ofs.y;
        O.position2.x += ofs.x;
        O.position2.y += ofs.y;
        O.position3.x += ofs.x;
        O.position3.y -= ofs.y * 3;
        O.color = float4(col.xyz, 1.0) * (1.0 / (px * 4));
    }
    else
    {
        O.btri = 5;
    }
    return O;
}

