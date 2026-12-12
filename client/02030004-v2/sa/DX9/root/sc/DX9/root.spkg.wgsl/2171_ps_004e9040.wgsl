struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e26 = v4_;
    let _e31 = textureSample(t1_, s1_, _e26.xy);
    r0_ = _e31;
    let _e34 = r0_;
    let _e38 = c[6];
    r0_.x = (_e34.wwww * _e38.wwww).x;
    let _e45 = r0_;
    let _e49 = c[4];
    r0_.x = (_e45.xxxx * _e49.xxxx).x;
    let _e62 = vPos;
    let _e64 = (vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx + _e62.xxyw);
    r0_.y = _e64.y;
    r0_.z = _e64.z;
    let _e71 = r0_;
    let _e74 = c[7];
    let _e76 = (_e71 * _e74.xxyw);
    r0_.y = _e76.y;
    r0_.z = _e76.z;
    let _e83 = r0_;
    let _e84 = _e83.yzzw;
    let _e89 = textureSample(t2_, s2_, _e84.xy);
    r1_ = _e89;
    let _e92 = r0_;
    let _e95 = v0_;
    let _e98 = r1_;
    r0_.x = ((_e92.xxxx * _e95.wwww) + -(_e98.xxxx)).x;
    let _e107 = r0_;
    let _e111 = c[7];
    r0_.x = (_e107.xxxx + -(_e111.zzzz)).x;
    let _e119 = r0_;
    r0_ = (_e119.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e130 = r0_;
    if ((((_e130.x < 0f) || (_e130.y < 0f)) || (_e130.z < 0f)) || (_e130.w < 0f)) {
        discard;
    }
    let _e144 = v4_;
    let _e149 = textureSample(t0_, s0_, _e144.xy);
    r0_ = _e149;
    let _e152 = r0_;
    let _e160 = (_e152.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e160.x;
    r0_.y = _e160.y;
    let _e167 = r0_;
    let _e169 = r0_;
    let _e170 = (_e167 + _e169);
    r0_.x = _e170.x;
    r0_.y = _e170.y;
    let _e177 = r0_;
    let _e180 = r0_;
    r0_.z = ((_e177.xxxx * -(_e180.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e195 = r0_;
    let _e198 = r0_;
    let _e202 = r0_;
    r0_.z = ((_e195.yyyy * -(_e198.yyyy)) + _e202.zzzz).z;
    let _e210 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e210.zzzz.w))).w;
    let _e220 = r0_;
    r0_.z = (-(_e220.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e234 = r0_;
    r0_.w = vec4((1f / _e234.wwww.w)).w;
    let _e244 = r0_;
    let _e253 = r0_;
    r0_.z = select(_e253.wwww, vec4<f32>(0.01f, 8f, 0.0866434f, 0f).xxxx, (_e244.zzzz >= vec4(0f))).z;
    let _e263 = vFace;
    let _e265 = v1_;
    let _e268 = v1_;
    let _e272 = select(_e268, -(_e265), (_e263 >= vec4(0f)));
    r1_.x = _e272.x;
    r1_.y = _e272.y;
    r1_.z = _e272.z;
    let _e281 = r0_;
    let _e284 = v3_;
    let _e285 = (_e281.yyyy * _e284);
    r2_.x = _e285.x;
    r2_.y = _e285.y;
    r2_.z = _e285.z;
    let _e294 = v2_;
    let _e297 = r0_;
    let _e300 = r2_;
    let _e303 = ((_e294.xyzz * _e297.xxxx) + _e300.xyzz);
    r0_.x = _e303.x;
    r0_.y = _e303.y;
    r0_.w = _e303.w;
    let _e312 = r1_;
    let _e314 = r0_;
    let _e317 = r0_;
    let _e320 = ((_e312 * _e314.zzzz) + _e317.xyww);
    r0_.x = _e320.x;
    r0_.y = _e320.y;
    r0_.z = _e320.z;
    let _e329 = r0_;
    let _e336 = _e329.xyz;
    let _e340 = (_e329 * vec4(inverseSqrt(dot(_e336, _e336))));
    r1_.x = _e340.x;
    r1_.y = _e340.y;
    r1_.z = _e340.z;
    let _e349 = r1_;
    let _e353 = c[2];
    let _e354 = (_e349.yyyy * _e353);
    r0_.x = _e354.x;
    r0_.y = _e354.y;
    r0_.z = _e354.z;
    let _e363 = r1_;
    let _e367 = c[1];
    let _e369 = r0_;
    let _e371 = ((_e363.xxxx * _e367) + _e369);
    r0_.x = _e371.x;
    r0_.y = _e371.y;
    r0_.z = _e371.z;
    let _e380 = r1_;
    let _e384 = c[3];
    let _e386 = r0_;
    let _e388 = ((_e380.zzzz * _e384) + _e386);
    r0_.x = _e388.x;
    r0_.y = _e388.y;
    r0_.z = _e388.z;
    let _e397 = r0_;
    r0_.z = ((_e397.zzzz * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e417 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e417.zzzz.w))).z;
    let _e427 = r0_;
    let _e429 = r0_;
    let _e438 = ((_e427 * _e429.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e438.x;
    oC0_.y = _e438.y;
    let _e446 = c[5];
    r0_.x = vec4(log2(abs(_e446.wwww.w))).x;
    let _e456 = r0_;
    oC0_.z = saturate((_e456.xxxx * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e471 = c[8];
    oC0_.w = _e471.xxxx.w;
    let _e477 = oC0_;
    return Output(_e477);
}
