struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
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
    oC0_.w = _e23.wwww.w;
    let _e29 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e29.xxxx.w))).x;
    let _e39 = r0_;
    oC0_.x = vec4((1f / _e39.xxxx.w)).x;
    let _e49 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e49.yyyy.w))).x;
    let _e59 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e59.zzzz.w))).y;
    let _e69 = r0_;
    oC0_.z = vec4((1f / _e69.yyyy.w)).z;
    let _e79 = r0_;
    oC0_.y = vec4((1f / _e79.xxxx.w)).y;
    let _e89 = oC0_;
    return Output(_e89);
}
