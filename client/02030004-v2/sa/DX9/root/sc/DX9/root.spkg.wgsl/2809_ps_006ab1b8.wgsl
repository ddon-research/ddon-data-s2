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
    r0_.w = vec4((1f / _e23.wwww.w)).w;
    let _e33 = r0_;
    let _e36 = r0_;
    let _e37 = (_e33.wwww * _e36);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    r0_.z = _e37.z;
    let _e46 = r0_;
    let _e49 = c[1];
    let _e50 = (_e46 * _e49);
    r0_.x = _e50.x;
    r0_.y = _e50.y;
    r0_.z = _e50.z;
    let _e59 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e59.xxxx.w))).x;
    let _e69 = r0_;
    oC0_.x = vec4((1f / _e69.xxxx.w)).x;
    let _e79 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e79.yyyy.w))).x;
    let _e89 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e89.zzzz.w))).y;
    let _e99 = r0_;
    oC0_.z = vec4((1f / _e99.yyyy.w)).z;
    let _e109 = r0_;
    oC0_.y = vec4((1f / _e109.xxxx.w)).y;
    let _e120 = c[1];
    oC0_.w = _e120.wwww.w;
    let _e126 = oC0_;
    return Output(_e126);
}
