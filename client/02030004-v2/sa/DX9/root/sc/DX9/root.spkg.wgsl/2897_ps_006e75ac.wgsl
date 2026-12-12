struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
var<private> vPos: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>, @location(6) in_v4_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e25 = vPos;
    let _e26 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e25);
    r0_.x = _e26.x;
    r0_.y = _e26.y;
    let _e33 = r0_;
    let _e36 = c[6];
    let _e38 = (_e33 * _e36.zwzw);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = r0_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r0_ = _e50;
    let _e53 = r0_;
    r0_.x = vec4(dot(_e53.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e68 = r0_;
    let _e72 = c[3];
    r0_.x = (_e68.xxxx + _e72.zzzz).x;
    let _e79 = r0_;
    r0_.x = vec4((1f / _e79.xxxx.w)).x;
    let _e90 = c[4];
    let _e93 = r0_;
    let _e96 = v4_;
    r0_.x = ((_e90.zzzz * _e93.xxxx) + -(_e96.zzzz)).x;
    let _e105 = r0_;
    let _e109 = v3_;
    r0_.x = (abs(_e105.xxxx) * _e109.wwww).x;
    let _e116 = r0_;
    r1_.x = min(_e116.xxxx, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).x;
    let _e129 = r1_;
    let _e132 = v0_;
    r0_.x = (_e129.xxxx * _e132.wwww).x;
    let _e140 = c[8];
    let _e142 = v0_;
    r0_.y = vec4(dot(_e140.xyz, _e142.xyz)).y;
    let _e151 = r0_;
    let _e155 = c[9];
    r0_.y = (_e151.yyyy + -(_e155.xxxx)).y;
    let _e164 = c[9];
    let _e169 = c[9];
    r0_.z = (-(_e164.xxxx) + _e169.yyyy).z;
    let _e176 = r0_;
    r0_.z = vec4((1f / _e176.zzzz.w)).z;
    let _e186 = r0_;
    let _e189 = r0_;
    r0_.y = saturate((_e186.zzzz * _e189.yyyy)).y;
    let _e197 = r0_;
    let _e201 = c[9];
    r0_.y = (_e197.yyyy * _e201.zzzz).y;
    let _e208 = r0_;
    r0_.y = (_e208.yyyy * vec4<f32>(-5.77078f, -1f, -0f, 0f).xxxx).y;
    let _e221 = r0_;
    r0_.y = vec4(exp2(_e221.yyyy.w)).y;
    let _e230 = r0_;
    r0_.y = (-(_e230.yyyy) + vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy).y;
    let _e244 = r0_;
    let _e247 = r0_;
    r0_.z = (_e244.yyyy * _e247.xxxx).z;
    let _e254 = r0_;
    let _e257 = r0_;
    let _e262 = c[7];
    r0_.x = ((_e254.xxxx * -(_e257.yyyy)) + _e262.xxxx).x;
    let _e270 = r0_;
    r1_ = select(vec4<f32>(-5.77078f, -1f, -0f, 0f).zzzz, vec4<f32>(-5.77078f, -1f, -0f, 0f).yyyy, (_e270.xxxx >= vec4(0f)));
    let _e290 = r1_;
    if ((((_e290.x < 0f) || (_e290.y < 0f)) || (_e290.z < 0f)) || (_e290.w < 0f)) {
        discard;
    }
    let _e304 = v2_;
    let _e312 = min(_e304.xyzz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yyyy);
    r0_.x = _e312.x;
    r0_.y = _e312.y;
    r0_.w = _e312.w;
    let _e321 = v0_;
    r1_.x = _e321.x;
    r1_.y = _e321.y;
    r1_.z = _e321.z;
    let _e330 = r1_;
    let _e333 = r0_;
    let _e335 = v1_;
    let _e338 = ((_e330.xyzz * _e333) + _e335.xyzz);
    r0_.x = _e338.x;
    r0_.y = _e338.y;
    r0_.w = _e338.w;
    let _e347 = r0_;
    let _e350 = c[5];
    let _e352 = (_e347 * _e350.xxxx);
    r0_.x = _e352.x;
    r0_.y = _e352.y;
    r0_.w = _e352.w;
    let _e361 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e361.xxxx.w))).x;
    let _e371 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e371.yyyy.w))).y;
    let _e381 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e381.wwww.w))).w;
    let _e391 = r0_;
    oC0_.x = vec4((1f / _e391.xxxx.w)).x;
    let _e401 = r0_;
    oC0_.y = vec4((1f / _e401.yyyy.w)).y;
    let _e411 = r0_;
    oC0_.z = vec4((1f / _e411.wwww.w)).z;
    let _e421 = r0_;
    oC0_.w = _e421.zzzz.w;
    let _e427 = oC0_;
    return Output(_e427);
}
