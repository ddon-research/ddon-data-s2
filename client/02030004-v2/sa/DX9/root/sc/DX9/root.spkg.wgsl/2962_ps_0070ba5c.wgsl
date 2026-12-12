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
    let _e26 = c[1];
    r0_ = (_e23 * _e26);
    let _e30 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e30.xxxx.w))).x;
    let _e40 = r0_;
    oC0_.x = vec4((1f / _e40.xxxx.w)).x;
    let _e50 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e50.yyyy.w))).x;
    let _e60 = r0_;
    oC0_.y = vec4((1f / _e60.xxxx.w)).y;
    let _e70 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e70.zzzz.w))).x;
    let _e80 = r0_;
    oC0_.w = _e80.wwww.w;
    let _e86 = r0_;
    oC0_.z = vec4((1f / _e86.xxxx.w)).z;
    let _e96 = oC0_;
    return Output(_e96);
}
