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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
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
    let _e20 = v1_;
    let _e21 = _e20.zwzw;
    let _e26 = textureSample(t1_, s1_, _e21.xy);
    r1_ = _e26;
    let _e29 = r0_;
    let _e32 = r1_;
    r1_.y = (_e29.wwww * _e32.xxxx).y;
    let _e39 = r0_;
    let _e42 = r1_;
    let _e47 = c[1];
    r0_.w = ((_e39.wwww * -(_e42.xxxx)) + _e47.xxxx).w;
    let _e55 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e55.wwww >= vec4(0f)));
    let _e75 = r2_;
    if ((((_e75.x < 0f) || (_e75.y < 0f)) || (_e75.z < 0f)) || (_e75.w < 0f)) {
        discard;
    }
    let _e89 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e89.xxxx.w))).x;
    let _e99 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e99.yyyy.w))).y;
    let _e109 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e109.zzzz.w))).z;
    let _e119 = r0_;
    oC0_.x = vec4((1f / _e119.xxxx.w)).x;
    let _e129 = r0_;
    oC0_.y = vec4((1f / _e129.yyyy.w)).y;
    let _e139 = r0_;
    oC0_.z = vec4((1f / _e139.zzzz.w)).z;
    let _e149 = r1_;
    oC0_.w = _e149.yyyy.w;
    let _e155 = oC0_;
    return Output(_e155);
}
