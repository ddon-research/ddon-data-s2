struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[1];
    let _e8 = v0_;
    o0_.x = (-(_e4.xxxx) + _e8.xxxx).x;
    let _e16 = c[1];
    let _e19 = v0_;
    o0_.y = (_e16.yyyy + _e19.yyyy).y;
    let _e30 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e30.z;
    o0_.w = _e30.w;
    let _e43 = v0_;
    o1_ = (vec4<f32>(0f, 1f, 0f, 0f).yyxx * _e43.zwzz);
    let _e54 = v0_;
    o2_ = (vec4<f32>(0f, 1f, 0f, 0f).yyxx * _e54.xyzz);
    let _e59 = o0_;
    let _e61 = o1_;
    let _e63 = o2_;
    return Output(_e59, _e61, _e63);
}
