struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[1];
    let _e10 = v0_;
    o0_.x = (-(_e6.xxxx) + _e10.xxxx).x;
    let _e18 = c[1];
    let _e21 = v0_;
    o0_.y = (_e18.yyyy + _e21.yyyy).y;
    let _e32 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e32.z;
    o0_.w = _e32.w;
    let _e45 = v1_;
    let _e47 = (vec4<f32>(0f, 1f, 0f, 0f).yyzx * _e45.xyzx);
    o1_.x = _e47.x;
    o1_.y = _e47.y;
    o1_.w = _e47.w;
    let _e56 = v0_;
    o1_.z = _e56.zzzz.z;
    let _e62 = o0_;
    let _e64 = o1_;
    return Output(_e62, _e64);
}
