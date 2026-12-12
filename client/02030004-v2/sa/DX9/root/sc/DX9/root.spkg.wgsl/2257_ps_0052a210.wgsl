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
    let _e4 = _e3.zwzw;
    let _e9 = textureSample(t0_, s0_, _e4.xy);
    r0_ = _e9;
    let _e12 = r0_;
    let _e14 = r0_;
    let _e15 = (_e12 * _e14);
    r0_.x = _e15.x;
    r0_.y = _e15.y;
    r0_.z = _e15.z;
    let _e24 = r0_;
    let _e27 = c[1];
    r0_ = (_e24 * _e27);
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
