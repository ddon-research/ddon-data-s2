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
    let _e15 = v0_;
    r1_ = (_e13 * _e15);
    let _e19 = v0_;
    let _e22 = r0_;
    let _e27 = c[1];
    r0_.x = ((_e19.wwww * -(_e22.wwww)) + _e27.xxxx).x;
    let _e35 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e35.xxxx >= vec4(0f)));
    let _e55 = r0_;
    if ((((_e55.x < 0f) || (_e55.y < 0f)) || (_e55.z < 0f)) || (_e55.w < 0f)) {
        discard;
    }
    let _e69 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e69.xxxx.w))).x;
    let _e79 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e79.yyyy.w))).y;
    let _e89 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e89.zzzz.w))).z;
    let _e99 = r0_;
    oC0_.x = vec4((1f / _e99.xxxx.w)).x;
    let _e109 = r0_;
    oC0_.y = vec4((1f / _e109.yyyy.w)).y;
    let _e119 = r0_;
    oC0_.z = vec4((1f / _e119.zzzz.w)).z;
    let _e129 = r1_;
    oC0_.w = _e129.wwww.w;
    let _e135 = oC0_;
    return Output(_e135);
}
