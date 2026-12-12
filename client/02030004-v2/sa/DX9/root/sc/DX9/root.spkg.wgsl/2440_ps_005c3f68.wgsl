struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    r0_ = (_e25 * _e27);
    let _e31 = r0_;
    let _e34 = c[1];
    let _e36 = (_e31 * _e34.xxxx);
    r0_.x = _e36.x;
    r0_.y = _e36.y;
    r0_.z = _e36.z;
    let _e45 = r0_;
    oC0_.w = _e45.wwww.w;
    let _e51 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e51.xxxx.w))).x;
    let _e61 = r0_;
    oC0_.x = vec4((1f / _e61.xxxx.w)).x;
    let _e71 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e71.yyyy.w))).x;
    let _e81 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e81.zzzz.w))).y;
    let _e91 = r0_;
    oC0_.z = vec4((1f / _e91.yyyy.w)).z;
    let _e101 = r0_;
    oC0_.y = vec4((1f / _e101.xxxx.w)).y;
    let _e111 = oC0_;
    return Output(_e111);
}
