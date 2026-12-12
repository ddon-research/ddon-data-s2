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
    r0_.x = vec4(inverseSqrt(abs(_e31.xxxx.w))).x;
    let _e41 = r0_;
    oC0_.x = vec4((1f / _e41.xxxx.w)).x;
    let _e51 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e51.yyyy.w))).x;
    let _e61 = r0_;
    oC0_.y = vec4((1f / _e61.xxxx.w)).y;
    let _e71 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e71.zzzz.w))).x;
    let _e81 = r0_;
    oC0_.w = _e81.wwww.w;
    let _e87 = r0_;
    oC0_.z = vec4((1f / _e87.xxxx.w)).z;
    let _e97 = oC0_;
    return Output(_e97);
}
