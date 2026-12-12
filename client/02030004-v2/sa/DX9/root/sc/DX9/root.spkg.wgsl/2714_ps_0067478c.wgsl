struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v0_;
    let _e12 = textureSample(t0_, s0_, _e7.xy);
    r0_ = _e12;
    let _e15 = r0_;
    let _e18 = c[2];
    let _e21 = (_e15 + -(_e18.xxxx));
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e30 = r0_;
    let _e37 = max(_e30, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    r1_.z = _e37.z;
    let _e46 = v0_;
    let _e47 = _e46.zwzw;
    let _e52 = textureSample(t0_, s0_, _e47.xy);
    r0_ = _e52;
    let _e55 = r0_;
    let _e58 = c[2];
    let _e61 = (_e55 + -(_e58.xxxx));
    r0_.x = _e61.x;
    r0_.y = _e61.y;
    r0_.z = _e61.z;
    let _e70 = r0_;
    let _e77 = max(_e70, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e77.x;
    r2_.y = _e77.y;
    r2_.z = _e77.z;
    let _e86 = r1_;
    let _e88 = r2_;
    let _e89 = (_e86 + _e88);
    r0_.x = _e89.x;
    r0_.y = _e89.y;
    r0_.z = _e89.z;
    let _e98 = v1_;
    let _e103 = textureSample(t0_, s0_, _e98.xy);
    r1_ = _e103;
    let _e106 = r1_;
    let _e109 = c[2];
    let _e112 = (_e106 + -(_e109.xxxx));
    r1_.x = _e112.x;
    r1_.y = _e112.y;
    r1_.z = _e112.z;
    let _e121 = r1_;
    let _e128 = max(_e121, vec4<f32>(0f, 0f, 0f, 0f).xxxx);
    r2_.x = _e128.x;
    r2_.y = _e128.y;
    r2_.z = _e128.z;
    let _e137 = r0_;
    let _e139 = r2_;
    let _e140 = (_e137 + _e139);
    r0_.x = _e140.x;
    r0_.y = _e140.y;
    r0_.z = _e140.z;
    let _e149 = r0_;
    let _e152 = c[1];
    let _e153 = (_e149 * _e152);
    r0_.x = _e153.x;
    r0_.y = _e153.y;
    r0_.z = _e153.z;
    let _e162 = r0_;
    let _e164 = v2_;
    let _e166 = (_e162 * _e164.xxxx);
    r0_.x = _e166.x;
    r0_.y = _e166.y;
    r0_.z = _e166.z;
    let _e175 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e175.xxxx.w))).x;
    let _e185 = r0_;
    oC0_.x = vec4((1f / _e185.xxxx.w)).x;
    let _e195 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e195.yyyy.w))).x;
    let _e205 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e205.zzzz.w))).y;
    let _e215 = r0_;
    oC0_.z = vec4((1f / _e215.yyyy.w)).z;
    let _e225 = r0_;
    oC0_.y = vec4((1f / _e225.xxxx.w)).y;
    let _e236 = c[1];
    oC0_.w = _e236.wwww.w;
    let _e242 = oC0_;
    return Output(_e242);
}
