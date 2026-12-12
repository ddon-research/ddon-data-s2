struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r1_.w = vec4(log2(abs(_e11.wwww.w))).w;
    let _e21 = r0_;
    let _e23 = r0_;
    let _e24 = (_e21 * _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    r0_.z = _e24.z;
    let _e33 = r0_;
    r1_.x = vec4(log2(abs(_e33.xxxx.w))).x;
    let _e43 = r0_;
    r1_.y = vec4(log2(abs(_e43.yyyy.w))).y;
    let _e53 = r0_;
    r1_.z = vec4(log2(abs(_e53.zzzz.w))).z;
    let _e63 = r1_;
    let _e66 = c[1];
    r0_ = (_e63 * _e66.wwww);
    let _e71 = r0_;
    r1_.x = vec4(exp2(_e71.xxxx.w)).x;
    let _e80 = r0_;
    r1_.y = vec4(exp2(_e80.yyyy.w)).y;
    let _e89 = r0_;
    r1_.z = vec4(exp2(_e89.zzzz.w)).z;
    let _e98 = r0_;
    r1_.w = vec4(exp2(_e98.wwww.w)).w;
    let _e107 = r1_;
    let _e110 = c[2];
    r0_ = (_e107 * _e110);
    let _e114 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e114.xxxx.w))).x;
    let _e124 = r0_;
    oC0_.x = vec4((1f / _e124.xxxx.w)).x;
    let _e134 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e134.yyyy.w))).x;
    let _e144 = r0_;
    oC0_.y = vec4((1f / _e144.xxxx.w)).y;
    let _e154 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e154.zzzz.w))).x;
    let _e164 = r0_;
    oC0_.w = _e164.wwww.w;
    let _e170 = r0_;
    oC0_.z = vec4((1f / _e170.xxxx.w)).z;
    let _e180 = oC0_;
    return Output(_e180);
}
