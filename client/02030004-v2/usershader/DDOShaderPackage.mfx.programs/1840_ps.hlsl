float4 __reserved0 : register(c0);
float4 CBScreen__packed1;
float4 CBRSMIndirectLighting__packed10;
float4 CBRSMIndirectLighting__packed11;
sampler2D SSClampPoint__tGBuffer;
sampler2D SSClampPoint__tIndirectLighting;

float4 __impl_PS_DeferredLighting_BilateralBlurH_Size16(float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * CBScreen__packed1.zw.xy;
    float4 encoded = tex2D(SSClampPoint__tGBuffer, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = CBRSMIndirectLighting__packed10.y * encoded.w;
    float depthCoeff = CBRSMIndirectLighting__packed11.x;
    float normalCoeff = CBRSMIndirectLighting__packed11.y;
    float size = 16.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(-size2 * CBScreen__packed1.zw.x, 0.0);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l0 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e1 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l1 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e2 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l2 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e3 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l3 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = CBRSMIndirectLighting__packed10.y * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l0 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e1 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l1 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e2 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l2 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e3 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l3 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = CBRSMIndirectLighting__packed10.y * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l0 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e1 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l1 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e2 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l2 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e3 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l3 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = CBRSMIndirectLighting__packed10.y * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l0 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e1 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l1 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e2 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l2 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        uv.x += CBScreen__packed1.zw.x;
        float4 e3 = tex2Dlod(SSClampPoint__tGBuffer, float4(uv.xy, 0, 0)).xyzw;
        float3 l3 = tex2Dlod(SSClampPoint__tIndirectLighting, float4(uv, 0, 0)).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = CBRSMIndirectLighting__packed10.y * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

float4 PS_DeferredLighting_BilateralBlurH_Size16(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_BilateralBlurH_Size16(position, sposition);
}
