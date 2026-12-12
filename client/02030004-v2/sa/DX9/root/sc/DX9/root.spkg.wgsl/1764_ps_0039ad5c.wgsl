struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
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
var<private> oC0_: vec4<f32>;
var<private> oDepth: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v2_;
    let _e12 = textureSample(t0_, s0_, _e7.xy);
    r0_ = _e12;
    let _e15 = r0_;
    let _e18 = r0_;
    r0_.x = (_e15.xxxx * _e18.xxxx).x;
    let _e25 = r0_;
    let _e29 = c[4];
    r0_.x = (_e25.xxxx * _e29.xxxx).x;
    let _e36 = v0_;
    r0_.y = vec4((1f / _e36.yyyy.w)).y;
    let _e46 = v0_;
    let _e49 = r0_;
    let _e52 = r0_;
    r0_.x = ((_e46.xxxx * _e49.yyyy) + _e52.xxxx).x;
    let _e60 = r0_;
    let _e62 = dpdx(_e60.xxxx);
    r0_.y = _e62.y;
    let _e67 = r0_;
    let _e69 = dpdy(_e67.xxxx);
    r0_.z = _e69.z;
    let _e74 = r0_;
    let _e78 = r0_;
    r0_.y = (abs(_e74.zzzz) + abs(_e78.yyyy)).y;
    let _e86 = r0_;
    let _e90 = c[3];
    let _e93 = r0_;
    r0_.x = ((_e86.yyyy * _e90.yyyy) + _e93.xxxx).x;
    let _e102 = c[1];
    let _e105 = v1_;
    let _e108 = (_e102.xxyz + -(_e105.xxyz));
    r0_.y = _e108.y;
    r0_.z = _e108.z;
    r0_.w = _e108.w;
    let _e117 = r0_;
    let _e120 = r0_;
    r0_.y = vec4(dot(_e117.yzww.xyz, _e120.yzww.xyz)).y;
    let _e130 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e130.yyyy.w))).y;
    let _e140 = r0_;
    r0_.y = vec4((1f / _e140.yyyy.w)).y;
    let _e150 = r0_;
    let _e154 = c[1];
    r0_.y = (_e150.yyyy * _e154.wwww).y;
    let _e161 = r0_;
    let _e165 = c[2];
    r0_.y = (_e161.yyyy * _e165.yyyy).y;
    let _e172 = r0_;
    let _e176 = c[2];
    let _e179 = r0_;
    r0_.x = ((_e172.xxxx * _e176.xxxx) + _e179.yyyy).x;
    let _e187 = r0_;
    let _e190 = r0_;
    oC0_.y = (_e187.xxxx * _e190.xxxx).y;
    let _e201 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e201.z;
    oC0_.w = _e201.w;
    let _e208 = r0_;
    oC0_.x = _e208.xxxx.x;
    let _e214 = r0_;
    oDepth.x = _e214.xxxx.x;
    let _e220 = oC0_;
    let _e222 = oDepth;
    return Output(_e220, _e222.x);
}
