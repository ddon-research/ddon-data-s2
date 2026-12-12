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
var<private> r2_: vec4<f32>;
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
    let _e28 = r1_;
    r0_.y = vec4(dot(_e28.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).y;
    let _e43 = c[3];
    let _e45 = r0_;
    let _e48 = r1_;
    r2_ = mix(_e48, _e45.yyyy, _e43);
    let _e52 = r0_;
    let _e55 = r2_;
    oC0_.w = (_e52.xxxx * _e55.wwww).w;
    let _e62 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e62.xxxx.w))).x;
    let _e72 = r0_;
    oC0_.x = vec4((1f / _e72.xxxx.w)).x;
    let _e82 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e82.yyyy.w))).x;
    let _e92 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e92.zzzz.w))).y;
    let _e102 = r0_;
    oC0_.z = vec4((1f / _e102.yyyy.w)).z;
    let _e112 = r0_;
    oC0_.y = vec4((1f / _e112.xxxx.w)).y;
    let _e122 = oC0_;
    return Output(_e122);
}
