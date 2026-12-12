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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = vec4(dot(_e11.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).x;
    let _e25 = r0_;
    let _e29 = c[3];
    r0_.x = (_e25.xxxx + _e29.zzzz).x;
    let _e36 = r0_;
    r0_.x = vec4((1f / _e36.xxxx.w)).x;
    let _e46 = r0_;
    let _e50 = c[4];
    r0_.x = (_e46.xxxx * _e50.zzzz).x;
    let _e57 = r0_;
    let _e61 = c[5];
    oC0_.w = (_e57.xxxx * _e61.xxxx).w;
    let _e68 = v0_;
    let _e73 = textureSample(t1_, s1_, _e68.xy);
    r0_ = _e73;
    let _e76 = r0_;
    let _e78 = r0_;
    let _e79 = (_e76 * _e78);
    r0_.x = _e79.x;
    r0_.y = _e79.y;
    r0_.z = _e79.z;
    let _e88 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e88.xxxx.w))).x;
    let _e98 = r0_;
    oC0_.x = vec4((1f / _e98.xxxx.w)).x;
    let _e108 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e108.yyyy.w))).x;
    let _e118 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e118.zzzz.w))).y;
    let _e128 = r0_;
    oC0_.z = vec4((1f / _e128.yyyy.w)).z;
    let _e138 = r0_;
    oC0_.y = vec4((1f / _e138.xxxx.w)).y;
    let _e148 = oC0_;
    return Output(_e148);
}
