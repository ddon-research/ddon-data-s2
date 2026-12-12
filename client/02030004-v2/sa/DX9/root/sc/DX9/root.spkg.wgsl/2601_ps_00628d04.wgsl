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
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_ = (_e13.yyyy * _e16);
    let _e21 = c[2];
    r1_ = _e21;
    let _e24 = r0_;
    let _e26 = r1_;
    let _e29 = c[3];
    r0_ = ((_e24 * _e26) + _e29);
    let _e34 = r0_;
    let _e39 = c[1];
    r1_.x = (-(_e34.wwww) + _e39.xxxx).x;
    let _e46 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e46.xxxx >= vec4(0f)));
    let _e66 = r1_;
    if ((((_e66.x < 0f) || (_e66.y < 0f)) || (_e66.z < 0f)) || (_e66.w < 0f)) {
        discard;
    }
    let _e80 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e80.xxxx.w))).x;
    let _e90 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e90.yyyy.w))).y;
    let _e100 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e100.zzzz.w))).z;
    let _e110 = r0_;
    oC0_.x = vec4((1f / _e110.xxxx.w)).x;
    let _e120 = r0_;
    oC0_.y = vec4((1f / _e120.yyyy.w)).y;
    let _e130 = r0_;
    oC0_.z = vec4((1f / _e130.zzzz.w)).z;
    let _e140 = r0_;
    oC0_.w = _e140.wwww.w;
    let _e146 = oC0_;
    return Output(_e146);
}
