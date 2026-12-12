struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    let _e13 = r0_;
    let _e14 = (_e11 * _e13);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    r0_.z = _e14.z;
    let _e23 = r0_;
    r0_.w = vec4((1f / _e23.wwww.w)).w;
    let _e33 = r0_;
    let _e36 = r0_;
    let _e37 = (_e33.wwww * _e36);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = r0_;
    let _e49 = c[1];
    let _e51 = (_e46 * _e49.wwww);
    r0_.x = _e51.x;
    r0_.y = _e51.y;
    r0_.z = _e51.z;
    let _e60 = r0_;
    let _e63 = r0_;
    r1_.x = max(_e60.xxxx, _e63.yyyy).x;
    let _e70 = r1_;
    let _e73 = r0_;
    r2_.x = max(_e70.xxxx, _e73.zzzz).x;
    let _e80 = r2_;
    r0_.w = (_e80.xxxx + vec4<f32>(-1f, 1f, 0.01f, 0f).xxxx).w;
    let _e93 = r2_;
    r1_.x = vec4((1f / _e93.xxxx.w)).x;
    let _e103 = r0_;
    let _e106 = r1_;
    r0_.w = select(vec4<f32>(-1f, 1f, 0.01f, 0f).yyyy, _e106.xxxx, (_e103.wwww >= vec4(0f))).w;
    let _e122 = r0_;
    r1_.x = max(_e122.wwww, vec4<f32>(-1f, 1f, 0.01f, 0f).zzzz).x;
    let _e135 = r0_;
    let _e137 = r1_;
    let _e139 = (_e135 * _e137.xxxx);
    r0_.x = _e139.x;
    r0_.y = _e139.y;
    r0_.z = _e139.z;
    let _e148 = r1_;
    oC0_.w = _e148.xxxx.w;
    let _e154 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e154.xxxx.w))).x;
    let _e164 = r0_;
    oC0_.x = vec4((1f / _e164.xxxx.w)).x;
    let _e174 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e174.yyyy.w))).x;
    let _e184 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e184.zzzz.w))).y;
    let _e194 = r0_;
    oC0_.z = vec4((1f / _e194.yyyy.w)).z;
    let _e204 = r0_;
    oC0_.y = vec4((1f / _e204.xxxx.w)).y;
    let _e214 = oC0_;
    return Output(_e214);
}
