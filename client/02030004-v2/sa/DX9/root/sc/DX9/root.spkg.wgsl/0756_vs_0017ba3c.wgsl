struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e6 = v0_;
    r0_ = (_e4 * _e6.yyyy);
    let _e11 = v0_;
    let _e15 = c[1];
    let _e17 = r0_;
    r0_ = ((_e11.xxxx * _e15) + _e17);
    let _e22 = r0_;
    let _e25 = c[4];
    r0_ = (_e22 + _e25);
    let _e29 = r0_;
    r0_.w = vec4((1f / _e29.wwww.w)).w;
    let _e39 = r0_;
    let _e42 = r0_;
    let _e43 = (_e39.wwww * _e42);
    o1_.x = _e43.x;
    o1_.y = _e43.y;
    o1_.z = _e43.z;
    let _e53 = c[5];
    let _e57 = v0_;
    o0_.x = (-(_e53.xxxx) + _e57.xxxx).x;
    let _e65 = c[5];
    let _e68 = v0_;
    o0_.y = (_e65.yyyy + _e68.yyyy).y;
    let _e79 = vec4<f32>(1f, 0f, 0f, 0f).xxxx;
    o0_.z = _e79.z;
    o0_.w = _e79.w;
    o1_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e101 = v0_;
    o2_ = (vec4<f32>(1f, 0f, 0f, 0f).xxyy * _e101.xyxx);
    let _e106 = o0_;
    let _e108 = o1_;
    let _e110 = o2_;
    return Output(_e106, _e108, _e110);
}
