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
    let _e14 = v0_;
    r0_.y = vec4(dot(_e14.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).y;
    let _e29 = c[1];
    let _e31 = r0_;
    let _e34 = v0_;
    r1_ = mix(_e34, _e31.yyyy, _e29);
    let _e38 = r0_;
    let _e41 = r1_;
    oC0_.w = (_e38.xxxx * _e41.wwww).w;
    let _e48 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e48.xxxx.w))).x;
    let _e58 = r0_;
    oC0_.x = vec4((1f / _e58.xxxx.w)).x;
    let _e68 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e68.yyyy.w))).x;
    let _e78 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e78.zzzz.w))).y;
    let _e88 = r0_;
    oC0_.z = vec4((1f / _e88.yyyy.w)).z;
    let _e98 = r0_;
    oC0_.y = vec4((1f / _e98.xxxx.w)).y;
    let _e108 = oC0_;
    return Output(_e108);
}
