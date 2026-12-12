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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;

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
    let _e32 = c[1];
    let _e34 = (_e29 * _e32.yyyy);
    r0_.x = _e34.x;
    r0_.y = _e34.y;
    r0_.z = _e34.z;
    let _e43 = r0_;
    let _e46 = c[1];
    let _e48 = (_e43 * _e46.xxxx);
    r0_.x = _e48.x;
    r0_.y = _e48.y;
    r0_.z = _e48.z;
    let _e57 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e57.xxxx.w))).x;
    let _e67 = r0_;
    oC0_.x = vec4((1f / _e67.xxxx.w)).x;
    let _e77 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e77.yyyy.w))).x;
    let _e87 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e87.zzzz.w))).y;
    let _e97 = r0_;
    oC0_.z = vec4((1f / _e97.yyyy.w)).z;
    let _e107 = r0_;
    oC0_.y = vec4((1f / _e107.xxxx.w)).y;
    let _e117 = oC0_;
    return Output(_e117);
}
