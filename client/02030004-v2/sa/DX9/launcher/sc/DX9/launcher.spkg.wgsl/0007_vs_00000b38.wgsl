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
    let _e28 = v0_;
    let _e43 = ((_e28.zzzz * vec4<f32>(1f, 0f, 0f, 0f).xyxy) + vec4<f32>(1f, 0f, 0f, 0f).xyyx);
    o0_.z = _e43.z;
    o0_.w = _e43.w;
    let _e50 = v0_;
    o1_.x = _e50.wwww.x;
    let _e56 = v1_;
    let _e57 = _e56.xxyz;
    o1_.y = _e57.y;
    o1_.z = _e57.z;
    o1_.w = _e57.w;
    let _e66 = o0_;
    let _e68 = o1_;
    return Output(_e66, _e68);
}
