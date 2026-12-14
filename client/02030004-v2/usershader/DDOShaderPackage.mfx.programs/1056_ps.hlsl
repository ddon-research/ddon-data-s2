float4 __reserved0 : register(c0);
float4x4 fProj;
sampler2D SSPoint__tBlendMap;
sampler2D SSPoint__tDepthMap;
float4 __tDepthMap__invsize;
sampler2D SSPoint__tBaseMap;
float4 __tBaseMap__invsize;

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

float4 __impl_PS_SystemAACopy(float4 svposition, float2 texcoord)
{
    float bz = calcViewDepth(tex2D(SSPoint__tBlendMap, texcoord).x);
    float z0 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(0, 0) * __tDepthMap__invsize.xy).x) - bz);
    float z1 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(0, 1) * __tDepthMap__invsize.xy).x) - bz);
    float z2 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(1, 0) * __tDepthMap__invsize.xy).x) - bz);
    float z3 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(0, -1) * __tDepthMap__invsize.xy).x) - bz);
    float z4 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(-1, 0) * __tDepthMap__invsize.xy).x) - bz);
    float z5 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(1, 1) * __tDepthMap__invsize.xy).x) - bz);
    float z6 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(1, -1) * __tDepthMap__invsize.xy).x) - bz);
    float z7 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(-1, 1) * __tDepthMap__invsize.xy).x) - bz);
    float z8 = abs(calcViewDepth(tex2D(SSPoint__tDepthMap, texcoord + int2(-1, -1) * __tDepthMap__invsize.xy).x) - bz);
    float m1 = min(min(z1, z2), min(z3, z4));
    float m2 = min(min(z5, z6), min(z7, z8));
    float mz = min(z0, min(m1, m2));
    float4 c = tex2D(SSPoint__tBaseMap, texcoord + int2(0, 0) * __tBaseMap__invsize.xy);
    if (mz == z0)
    {
    }
    else
        if (mz == z1)
        {
            c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(0, 1) * __tBaseMap__invsize.xy)) * 0.5;
        }
        else
            if (mz == z2)
            {
                c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(1, 0) * __tBaseMap__invsize.xy)) * 0.5;
            }
            else
                if (mz == z3)
                {
                    c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(0, -1) * __tBaseMap__invsize.xy)) * 0.5;
                }
                else
                    if (mz == z4)
                    {
                        c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(-1, 0) * __tBaseMap__invsize.xy)) * 0.5;
                    }
                    else
                        if (mz == z5)
                        {
                            c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(1, 1) * __tBaseMap__invsize.xy)) * 0.5;
                        }
                        else
                            if (mz == z6)
                            {
                                c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(1, -1) * __tBaseMap__invsize.xy)) * 0.5;
                            }
                            else
                                if (mz == z7)
                                {
                                    c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(-1, 1) * __tBaseMap__invsize.xy)) * 0.5;
                                }
                                else
                                    if (mz == z8)
                                    {
                                        c = (c + tex2D(SSPoint__tBaseMap, texcoord + int2(-1, -1) * __tBaseMap__invsize.xy)) * 0.5;
                                    }
    return c;
}

float4 PS_SystemAACopy(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemAACopy(svposition, texcoord);
}
