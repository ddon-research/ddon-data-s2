struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e18 = v4_;
    let _e23 = textureSample(t1_, s1_, _e18.xy);
    r0_ = _e23;
    let _e26 = r0_;
    let _e29 = v0_;
    r0_.x = (_e26.wwww * _e29.wwww).x;
    let _e37 = c[5];
    r0_.w = _e37.wwww.w;
    let _e43 = r0_;
    let _e46 = r0_;
    let _e51 = c[4];
    r0_.x = ((_e43.xxxx * -(_e46.wwww)) + _e51.xxxx).x;
    let _e59 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, -0.49803922f, 1f).yyyy, vec4<f32>(-1f, -0f, -0.49803922f, 1f).xxxx, (_e59.xxxx >= vec4(0f)));
    let _e79 = r0_;
    if ((((_e79.x < 0f) || (_e79.y < 0f)) || (_e79.z < 0f)) || (_e79.w < 0f)) {
        discard;
    }
    let _e93 = vFace;
    let _e95 = v1_;
    let _e98 = v1_;
    let _e102 = select(_e98, -(_e95), (_e93 >= vec4(0f)));
    r0_.x = _e102.x;
    r0_.y = _e102.y;
    r0_.z = _e102.z;
    let _e111 = v4_;
    let _e112 = _e111.zwzw;
    let _e117 = textureSample(t0_, s0_, _e112.xy);
    r1_ = _e117;
    let _e120 = r1_;
    let _e128 = (_e120.wyzw + vec4<f32>(-1f, -0f, -0.49803922f, 1f).zzzz);
    r1_.x = _e128.x;
    r1_.y = _e128.y;
    let _e135 = r1_;
    let _e137 = r1_;
    let _e138 = (_e135 + _e137);
    r1_.x = _e138.x;
    r1_.y = _e138.y;
    let _e145 = r1_;
    let _e148 = r1_;
    r0_.w = ((_e145.xxxx * -(_e148.xxxx)) + vec4<f32>(-1f, -0f, -0.49803922f, 1f).wwww).w;
    let _e163 = r1_;
    let _e166 = r1_;
    let _e170 = r0_;
    r0_.w = ((_e163.yyyy * -(_e166.yyyy)) + _e170.wwww).w;
    let _e178 = r0_;
    r1_.z = (-(_e178.wwww) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).xxxx).z;
    let _e192 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e192.wwww.w))).w;
    let _e202 = r0_;
    r0_.w = vec4((1f / _e202.wwww.w)).w;
    let _e212 = r1_;
    let _e221 = r0_;
    r0_.w = select(_e221.wwww, vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).yyyy, (_e212.zzzz >= vec4(0f))).w;
    let _e231 = r1_;
    let _e234 = v3_;
    let _e236 = (_e231.yyyy * _e234.xxyz);
    r1_.y = _e236.y;
    r1_.z = _e236.z;
    r1_.w = _e236.w;
    let _e245 = v2_;
    let _e247 = r1_;
    let _e250 = r1_;
    let _e253 = ((_e245 * _e247.xxxx) + _e250.yzww);
    r1_.x = _e253.x;
    r1_.y = _e253.y;
    r1_.z = _e253.z;
    let _e262 = r0_;
    let _e264 = r0_;
    let _e267 = r1_;
    let _e269 = ((_e262 * _e264.wwww) + _e267);
    r0_.x = _e269.x;
    r0_.y = _e269.y;
    r0_.z = _e269.z;
    let _e278 = r0_;
    let _e285 = _e278.xyz;
    let _e289 = (_e278 * vec4(inverseSqrt(dot(_e285, _e285))));
    r1_.x = _e289.x;
    r1_.y = _e289.y;
    r1_.z = _e289.z;
    let _e298 = r1_;
    let _e302 = c[2];
    let _e303 = (_e298.yyyy * _e302);
    r0_.x = _e303.x;
    r0_.y = _e303.y;
    r0_.z = _e303.z;
    let _e312 = r1_;
    let _e316 = c[1];
    let _e318 = r0_;
    let _e320 = ((_e312.xxxx * _e316) + _e318);
    r0_.x = _e320.x;
    r0_.y = _e320.y;
    r0_.z = _e320.z;
    let _e329 = r1_;
    let _e333 = c[3];
    let _e335 = r0_;
    let _e337 = ((_e329.zzzz * _e333) + _e335);
    r0_.x = _e337.x;
    r0_.y = _e337.y;
    r0_.z = _e337.z;
    let _e346 = r0_;
    r0_.z = ((_e346.zzzz * vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).zzzz).z;
    let _e366 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e366.zzzz.w))).z;
    let _e376 = r0_;
    let _e378 = r0_;
    let _e387 = ((_e376 * _e378.zzzz) + vec4<f32>(0.0001f, 0.01f, 8f, 0.5f).wwww);
    oC0_.x = _e387.x;
    oC0_.y = _e387.y;
    let _e395 = c[6];
    r0_.x = vec4(log2(abs(_e395.wwww.w))).x;
    let _e405 = r0_;
    oC0_.z = saturate((_e405.xxxx * vec4<f32>(0.0866434f, 0f, 0f, 0f).xxxx)).z;
    let _e420 = c[7];
    oC0_.w = _e420.xxxx.w;
    let _e426 = oC0_;
    return Output(_e426);
}
