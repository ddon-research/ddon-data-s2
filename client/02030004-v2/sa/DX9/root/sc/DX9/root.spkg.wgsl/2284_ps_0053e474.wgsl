struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @location(5) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v3_;
    let _e14 = textureSample(t0_, s0_, _e9.xy);
    r0_ = _e14;
    let _e17 = r0_;
    let _e19 = r0_;
    let _e20 = (_e17 * _e19);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e31 = v0_;
    r1_ = (_e29 * _e31);
    let _e35 = v0_;
    let _e38 = r0_;
    let _e43 = c[2];
    r0_.x = ((_e35.wwww * -(_e38.wwww)) + _e43.xxxx).x;
    let _e51 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 1f, 0f).yyyy, vec4<f32>(-1f, -0f, 1f, 0f).xxxx, (_e51.xxxx >= vec4(0f)));
    let _e71 = r0_;
    if ((((_e71.x < 0f) || (_e71.y < 0f)) || (_e71.z < 0f)) || (_e71.w < 0f)) {
        discard;
    }
    let _e85 = v2_;
    let _e92 = min(_e85, vec4<f32>(-1f, -0f, 1f, 0f).zzzz);
    r0_.x = _e92.x;
    r0_.y = _e92.y;
    r0_.z = _e92.z;
    let _e101 = r1_;
    let _e103 = r0_;
    let _e105 = v1_;
    let _e107 = ((_e101 * _e103) + _e105);
    r0_.x = _e107.x;
    r0_.y = _e107.y;
    r0_.z = _e107.z;
    let _e116 = r0_;
    let _e119 = c[1];
    let _e121 = (_e116 * _e119.xxxx);
    r0_.x = _e121.x;
    r0_.y = _e121.y;
    r0_.z = _e121.z;
    let _e130 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e130.xxxx.w))).x;
    let _e140 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e140.yyyy.w))).y;
    let _e150 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e150.zzzz.w))).z;
    let _e160 = r0_;
    oC0_.x = vec4((1f / _e160.xxxx.w)).x;
    let _e170 = r0_;
    oC0_.y = vec4((1f / _e170.yyyy.w)).y;
    let _e180 = r0_;
    oC0_.z = vec4((1f / _e180.zzzz.w)).z;
    let _e190 = r1_;
    oC0_.w = _e190.wwww.w;
    let _e196 = oC0_;
    return Output(_e196);
}
