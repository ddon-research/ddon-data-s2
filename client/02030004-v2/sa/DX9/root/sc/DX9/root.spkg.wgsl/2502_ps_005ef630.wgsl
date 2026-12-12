struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @location(5) in_v4_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    let _e12 = c[6];
    let _e16 = v0_;
    r0_.x = (-(_e12.zzzz) + _e16.yyyy).x;
    let _e23 = r0_;
    let _e27 = c[6];
    r0_.x = saturate((_e23.xxxx * _e27.wwww)).x;
    let _e35 = r0_;
    let _e39 = c[5];
    r0_.x = (_e35.xxxx * _e39.wwww).x;
    let _e47 = c[6];
    let _e51 = v3_;
    r0_.y = (-(_e47.xxxx) + _e51.yyyy).y;
    let _e58 = r0_;
    let _e62 = c[6];
    r0_.y = saturate((_e58.yyyy * _e62.yyyy)).y;
    let _e70 = r0_;
    let _e74 = c[7];
    r0_.y = (_e70.yyyy * _e74.wwww).y;
    let _e81 = r0_;
    let _e84 = c[8];
    let _e86 = (_e81 * _e84.yzzw);
    r0_.x = _e86.x;
    r0_.y = _e86.y;
    let _e93 = r0_;
    let _e96 = r0_;
    r1_.x = max(_e93.xxxx, _e96.yyyy).x;
    let _e103 = v4_;
    let _e108 = textureSample(t0_, s0_, _e103.xy);
    r0_ = _e108;
    let _e111 = r0_;
    let _e114 = v1_;
    r0_.w = (_e111.wwww * _e114.wwww).w;
    let _e121 = r0_;
    let _e123 = r0_;
    let _e124 = (_e121 * _e123);
    r0_.x = _e124.x;
    r0_.y = _e124.y;
    r0_.z = _e124.z;
    let _e133 = r0_;
    let _e136 = c[4];
    let _e138 = (_e133 * _e136.yzww);
    r0_.x = _e138.x;
    r0_.y = _e138.y;
    r0_.z = _e138.z;
    let _e147 = r0_;
    let _e151 = c[3];
    r0_.w = (_e147.wwww * _e151.wwww).w;
    let _e158 = r0_;
    let _e162 = c[2];
    r0_.w = (_e158.wwww * _e162.xxxx).w;
    let _e169 = r1_;
    let _e172 = r0_;
    let _e176 = r0_;
    oC0_.w = ((_e169.xxxx * -(_e172.wwww)) + _e176.wwww).w;
    let _e185 = c[3];
    let _e187 = v1_;
    let _e188 = (_e185 * _e187);
    r1_.x = _e188.x;
    r1_.y = _e188.y;
    r1_.z = _e188.z;
    let _e197 = r1_;
    let _e199 = v2_;
    let _e201 = (_e197 * _e199.wwww);
    r1_.x = _e201.x;
    r1_.y = _e201.y;
    r1_.z = _e201.z;
    let _e210 = r0_;
    let _e212 = r1_;
    let _e213 = (_e210 * _e212);
    r0_.x = _e213.x;
    r0_.y = _e213.y;
    r0_.z = _e213.z;
    let _e222 = r0_;
    let _e225 = c[1];
    let _e227 = (_e222 * _e225.xxxx);
    r0_.x = _e227.x;
    r0_.y = _e227.y;
    r0_.z = _e227.z;
    let _e236 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e236.xxxx.w))).x;
    let _e246 = r0_;
    oC0_.x = vec4((1f / _e246.xxxx.w)).x;
    let _e256 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e256.yyyy.w))).x;
    let _e266 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e266.zzzz.w))).y;
    let _e276 = r0_;
    oC0_.z = vec4((1f / _e276.yyyy.w)).z;
    let _e286 = r0_;
    oC0_.y = vec4((1f / _e286.xxxx.w)).y;
    let _e296 = oC0_;
    return Output(_e296);
}
