struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    r0_.x = vec4<f32>(-10f, 1f, 0f, 0f).xxxx.x;
    let _e14 = r0_;
    let _e18 = c[1];
    r0_.x = (_e14.xxxx + _e18.xxxx).x;
    let _e25 = v1_;
    let _e30 = textureSample(t0_, s0_, _e25.xy);
    r1_ = _e30;
    let _e33 = r0_;
    let _e44 = r1_;
    let _e49 = select(_e44.yyyy, vec4<f32>(-10f, 1f, 0f, 0f).yyyy, (-(abs(_e33.xxxx)) >= vec4(0f)));
    r0_.x = _e49.x;
    r0_.y = _e49.y;
    r0_.z = _e49.z;
    let _e58 = r1_;
    r0_.w = _e58.yyyy.w;
    let _e64 = r0_;
    let _e66 = v0_;
    r0_ = (_e64 * _e66);
    let _e70 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e70.xxxx.w))).x;
    let _e80 = r0_;
    oC0_.x = vec4((1f / _e80.xxxx.w)).x;
    let _e90 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e90.yyyy.w))).x;
    let _e100 = r0_;
    oC0_.y = vec4((1f / _e100.xxxx.w)).y;
    let _e110 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e110.zzzz.w))).x;
    let _e120 = r0_;
    oC0_.w = _e120.wwww.w;
    let _e126 = r0_;
    oC0_.z = vec4((1f / _e126.xxxx.w)).z;
    let _e136 = oC0_;
    return Output(_e136);
}
