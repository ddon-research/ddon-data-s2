struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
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
var<private> oC0_: vec4<f32>;
var<private> oDepth: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = r0_;
    r0_.x = (_e13.xxxx * _e16.xxxx).x;
    let _e23 = r0_;
    let _e27 = c[1];
    r0_.x = (_e23.xxxx * _e27.xxxx).x;
    let _e34 = v0_;
    r0_.y = vec4((1f / _e34.yyyy.w)).y;
    let _e44 = v0_;
    let _e47 = r0_;
    let _e50 = r0_;
    r0_.x = ((_e44.xxxx * _e47.yyyy) + _e50.xxxx).x;
    let _e58 = r0_;
    let _e60 = dpdx(_e58.xxxx);
    r0_.y = _e60.y;
    let _e65 = r0_;
    let _e67 = dpdy(_e65.xxxx);
    r0_.z = _e67.z;
    let _e72 = r0_;
    let _e76 = r0_;
    r0_.y = (abs(_e72.zzzz) + abs(_e76.yyyy)).y;
    let _e84 = r0_;
    let _e88 = c[2];
    let _e91 = r0_;
    r0_.x = ((_e84.yyyy * _e88.yyyy) + _e91.xxxx).x;
    let _e99 = r0_;
    let _e102 = r0_;
    oC0_.y = (_e99.xxxx * _e102.xxxx).y;
    let _e113 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e113.z;
    oC0_.w = _e113.w;
    let _e120 = r0_;
    oC0_.x = _e120.xxxx.x;
    let _e126 = r0_;
    oDepth.x = _e126.xxxx.x;
    let _e132 = oC0_;
    let _e134 = oDepth;
    return Output(_e132, _e134.x);
}
