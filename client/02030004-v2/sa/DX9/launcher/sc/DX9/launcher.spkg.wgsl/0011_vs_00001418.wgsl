struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e8 = c[1];
    let _e12 = v0_;
    o0_.x = (-(_e8.xxxx) + _e12.xxxx).x;
    let _e20 = c[1];
    let _e23 = v0_;
    o0_.y = (_e20.yyyy + _e23.yyyy).y;
    let _e34 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e34.z;
    o0_.w = _e34.w;
    let _e41 = v2_;
    o1_ = _e41;
    let _e44 = v0_;
    let _e45 = _e44.zwzw;
    o2_.x = _e45.x;
    o2_.y = _e45.y;
    let _e52 = v1_;
    let _e53 = _e52.xyxy;
    o2_.z = _e53.z;
    o2_.w = _e53.w;
    let _e60 = o0_;
    let _e62 = o1_;
    let _e64 = o2_;
    return Output(_e60, _e62, _e64);
}
