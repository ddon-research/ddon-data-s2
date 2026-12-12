struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[1];
    let _e8 = v0_;
    o0_.x = (-(_e4.xxxx) + _e8.xxxx).x;
    let _e16 = c[1];
    let _e19 = v0_;
    o0_.y = (_e16.yyyy + _e19.yyyy).y;
    let _e30 = vec4<f32>(0f, 1f, 0.5f, 0f).xyxy;
    o0_.z = _e30.z;
    o0_.w = _e30.w;
    let _e37 = v0_;
    o1_ = ((_e37.xxxx * vec4<f32>(0f, 1f, 0.5f, 0f).zxxx) + vec4<f32>(0f, 1f, 0.5f, 0f).zxxx);
    let _e55 = o0_;
    let _e57 = o1_;
    return Output(_e55, _e57);
}
