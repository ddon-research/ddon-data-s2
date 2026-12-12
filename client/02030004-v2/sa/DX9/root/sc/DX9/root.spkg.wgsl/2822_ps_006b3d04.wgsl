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
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r2_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e32 = vPos;
    let _e33 = (vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx + _e32);
    r0_.x = _e33.x;
    r0_.y = _e33.y;
    let _e40 = r0_;
    let _e43 = c[7];
    let _e44 = (_e40 * _e43);
    r0_.x = _e44.x;
    r0_.y = _e44.y;
    let _e51 = r0_;
    let _e56 = textureSample(t2_, s2_, _e51.xy);
    r0_ = _e56;
    let _e59 = v4_;
    let _e64 = textureSample(t1_, s1_, _e59.xy);
    r1_ = _e64;
    let _e67 = r1_;
    let _e71 = c[6];
    r0_.y = (_e67.wwww * _e71.wwww).y;
    let _e78 = r0_;
    let _e82 = c[4];
    r0_.y = (_e78.yyyy * _e82.xxxx).y;
    let _e89 = r0_;
    let _e92 = v0_;
    let _e95 = r0_;
    r0_.x = ((_e89.yyyy * _e92.wwww) + -(_e95.xxxx)).x;
    let _e104 = r0_;
    let _e107 = v0_;
    let _e111 = c[7];
    oC0_.w = saturate(((_e104.yyyy * _e107.wwww) + _e111.zzzz)).w;
    let _e120 = r0_;
    let _e124 = c[7];
    r0_.x = (_e120.xxxx + -(_e124.zzzz)).x;
    let _e132 = r0_;
    r0_ = (_e132.xxxx + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz);
    let _e143 = r0_;
    if ((((_e143.x < 0f) || (_e143.y < 0f)) || (_e143.z < 0f)) || (_e143.w < 0f)) {
        discard;
    }
    let _e157 = v4_;
    let _e162 = textureSample(t0_, s0_, _e157.xy);
    r0_ = _e162;
    let _e165 = r0_;
    let _e173 = (_e165.wyzw + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).yyyy);
    r0_.x = _e173.x;
    r0_.y = _e173.y;
    let _e180 = r0_;
    let _e182 = r0_;
    let _e183 = (_e180 + _e182);
    r0_.x = _e183.x;
    r0_.y = _e183.y;
    let _e190 = r0_;
    let _e193 = r0_;
    r0_.z = ((_e190.xxxx * -(_e193.xxxx)) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).zzzz).z;
    let _e208 = r0_;
    let _e211 = r0_;
    let _e215 = r0_;
    r0_.z = ((_e208.yyyy * -(_e211.yyyy)) + _e215.zzzz).z;
    let _e223 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e223.zzzz.w))).w;
    let _e233 = r0_;
    r0_.z = (-(_e233.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).wwww).z;
    let _e247 = r0_;
    r0_.w = vec4((1f / _e247.wwww.w)).w;
    let _e257 = r0_;
    let _e266 = r0_;
    r0_.z = select(_e266.wwww, vec4<f32>(0.01f, 8f, 0.0866434f, 0f).xxxx, (_e257.zzzz >= vec4(0f))).z;
    let _e276 = vFace;
    let _e278 = v1_;
    let _e281 = v1_;
    let _e285 = select(_e281, -(_e278), (_e276 >= vec4(0f)));
    r1_.x = _e285.x;
    r1_.y = _e285.y;
    r1_.z = _e285.z;
    let _e294 = r0_;
    let _e297 = v3_;
    let _e298 = (_e294.yyyy * _e297);
    r2_.x = _e298.x;
    r2_.y = _e298.y;
    r2_.z = _e298.z;
    let _e307 = v2_;
    let _e310 = r0_;
    let _e313 = r2_;
    let _e316 = ((_e307.xyzz * _e310.xxxx) + _e313.xyzz);
    r0_.x = _e316.x;
    r0_.y = _e316.y;
    r0_.w = _e316.w;
    let _e325 = r1_;
    let _e327 = r0_;
    let _e330 = r0_;
    let _e333 = ((_e325 * _e327.zzzz) + _e330.xyww);
    r0_.x = _e333.x;
    r0_.y = _e333.y;
    r0_.z = _e333.z;
    let _e342 = r0_;
    let _e349 = _e342.xyz;
    let _e353 = (_e342 * vec4(inverseSqrt(dot(_e349, _e349))));
    r1_.x = _e353.x;
    r1_.y = _e353.y;
    r1_.z = _e353.z;
    let _e362 = r1_;
    let _e366 = c[2];
    let _e367 = (_e362.yyyy * _e366);
    r0_.x = _e367.x;
    r0_.y = _e367.y;
    r0_.z = _e367.z;
    let _e376 = r1_;
    let _e380 = c[1];
    let _e382 = r0_;
    let _e384 = ((_e376.xxxx * _e380) + _e382);
    r0_.x = _e384.x;
    r0_.y = _e384.y;
    r0_.z = _e384.z;
    let _e393 = r1_;
    let _e397 = c[3];
    let _e399 = r0_;
    let _e401 = ((_e393.zzzz * _e397) + _e399);
    r0_.x = _e401.x;
    r0_.y = _e401.y;
    r0_.z = _e401.z;
    let _e410 = r0_;
    r0_.z = ((_e410.zzzz * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy) + vec4<f32>(0.01f, 8f, 0.0866434f, 0f).yyyy).z;
    let _e430 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e430.zzzz.w))).z;
    let _e440 = r0_;
    let _e442 = r0_;
    let _e451 = ((_e440 * _e442.zzzz) + vec4<f32>(0.5f, -0.49803922f, 1f, 0.0001f).xxxx);
    oC0_.x = _e451.x;
    oC0_.y = _e451.y;
    let _e459 = c[5];
    r0_.x = vec4(log2(abs(_e459.wwww.w))).x;
    let _e469 = r0_;
    oC0_.z = saturate((_e469.xxxx * vec4<f32>(0.01f, 8f, 0.0866434f, 0f).zzzz)).z;
    let _e483 = oC0_;
    return Output(_e483);
}
