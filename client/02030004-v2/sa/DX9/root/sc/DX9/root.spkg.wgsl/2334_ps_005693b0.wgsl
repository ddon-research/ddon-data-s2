struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e9 = v0_;
    r0_ = (vec4<f32>(1f, 0f, 0f, 0f).xxyy * _e9.xyxx);
    let _e14 = r0_;
    let _e19 = textureSampleLevel(t0_, s0_, _e14.xy, _e14.w);
    r1_ = _e19;
    let _e22 = r0_;
    let _e27 = textureSampleLevel(t1_, s1_, _e22.xy, _e22.w);
    r0_ = _e27;
    let _e30 = r0_;
    oC0_.w = _e30.wwww.w;
    let _e36 = r1_;
    oC0_.x = _e36.x;
    oC0_.y = _e36.y;
    oC0_.z = _e36.z;
    let _e45 = oC0_;
    return Output(_e45);
}
