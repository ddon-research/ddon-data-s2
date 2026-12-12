struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e9 = v0_;
    let _e11 = (vec4<f32>(1f, 0f, 0f, 0f).xxyw * _e9.xyxw);
    r0_.x = _e11.x;
    r0_.y = _e11.y;
    r0_.z = _e11.z;
    let _e21 = c[1];
    r0_.w = _e21.xxxx.w;
    let _e27 = r0_;
    let _e32 = textureSampleLevel(t0_, s0_, _e27.xy, _e27.w);
    r0_ = _e32;
    let _e35 = r0_;
    oC0_.x = _e35.x;
    oC0_.y = _e35.y;
    let _e46 = vec4<f32>(1f, 0f, 0f, 0f).xyyx;
    oC0_.z = _e46.z;
    oC0_.w = _e46.w;
    let _e53 = oC0_;
    return Output(_e53);
}
