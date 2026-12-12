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
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r1_ = (_e13.yyyy * _e16);
    let _e20 = r0_;
    let _e23 = v0_;
    let _e28 = c[1];
    r0_.x = ((_e20.yyyy * -(_e23.wwww)) + _e28.xxxx).x;
    let _e36 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e36.xxxx >= vec4(0f)));
    let _e56 = r0_;
    if ((((_e56.x < 0f) || (_e56.y < 0f)) || (_e56.z < 0f)) || (_e56.w < 0f)) {
        discard;
    }
    let _e70 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e70.xxxx.w))).x;
    let _e80 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e80.yyyy.w))).y;
    let _e90 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e90.zzzz.w))).z;
    let _e100 = r0_;
    oC0_.x = vec4((1f / _e100.xxxx.w)).x;
    let _e110 = r0_;
    oC0_.y = vec4((1f / _e110.yyyy.w)).y;
    let _e120 = r0_;
    oC0_.z = vec4((1f / _e120.zzzz.w)).z;
    let _e130 = r1_;
    oC0_.w = _e130.wwww.w;
    let _e136 = oC0_;
    return Output(_e136);
}
