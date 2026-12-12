struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    oC0_.x = _e11.x;
    oC0_.y = _e11.y;
    let _e22 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    oC0_.z = _e22.z;
    oC0_.w = _e22.w;
    let _e29 = oC0_;
    return Output(_e29);
}
