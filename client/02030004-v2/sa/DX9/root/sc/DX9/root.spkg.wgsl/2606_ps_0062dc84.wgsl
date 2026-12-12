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
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e6 = _e5.zwzw;
    let _e11 = textureSample(t0_, s0_, _e6.xy);
    r0_ = _e11;
    let _e15 = c[1];
    r1_ = _e15;
    let _e18 = v0_;
    let _e20 = r1_;
    let _e23 = c[2];
    r1_ = ((_e18 * _e20) + _e23);
    let _e28 = r0_;
    let _e31 = r1_;
    oC0_.w = (_e28.xxxx * _e31.wwww).w;
    let _e38 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e38.xxxx.w))).x;
    let _e48 = r0_;
    oC0_.x = vec4((1f / _e48.xxxx.w)).x;
    let _e58 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e58.yyyy.w))).x;
    let _e68 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e68.zzzz.w))).y;
    let _e78 = r0_;
    oC0_.z = vec4((1f / _e78.yyyy.w)).z;
    let _e88 = r0_;
    oC0_.y = vec4((1f / _e88.xxxx.w)).y;
    let _e98 = oC0_;
    return Output(_e98);
}
