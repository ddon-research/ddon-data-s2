struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    r0_.w = (_e4.xxxx + _e7.yyyy).w;
    let _e14 = v0_;
    let _e15 = _e14.xxxx;
    r0_.x = _e15.x;
    r0_.z = _e15.z;
    let _e22 = r0_;
    let _e23 = _e22.zwzw;
    let _e28 = textureSample(t0_, s0_, _e23.xy);
    r1_ = _e28;
    let _e31 = r1_;
    let _e35 = c[5];
    let _e37 = (_e31.xyxy * _e35.xxxx);
    r0_.z = _e37.z;
    r0_.w = _e37.w;
    let _e45 = c[1];
    let _e48 = v0_;
    r0_.y = (_e45.xxxx + _e48.yyyy).y;
    let _e55 = r0_;
    let _e60 = textureSample(t0_, s0_, _e55.xy);
    r1_ = _e60;
    let _e63 = r1_;
    let _e66 = c[4];
    let _e69 = r0_;
    let _e72 = ((_e63 * _e66.xxxx) + _e69.zwzw);
    r0_.x = _e72.x;
    r0_.y = _e72.y;
    let _e79 = v0_;
    r1_.x = _e79.xxxx.x;
    let _e86 = c[3];
    let _e89 = v0_;
    r1_.y = (_e86.xxxx + _e89.yyyy).y;
    let _e96 = r1_;
    let _e101 = textureSample(t0_, s0_, _e96.xy);
    r1_ = _e101;
    let _e104 = r1_;
    let _e107 = c[6];
    let _e110 = r0_;
    let _e112 = ((_e104 * _e107.xxxx) + _e110);
    oC0_.x = _e112.x;
    oC0_.y = _e112.y;
    let _e123 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e123.z;
    oC0_.w = _e123.w;
    let _e130 = oC0_;
    return Output(_e130);
}
