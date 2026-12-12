struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
}

var<private> v0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oDepth: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    let _e8 = textureSample(t0_, s0_, _e3.xy);
    r0_ = _e8;
    let _e11 = r0_;
    r0_.x = vec4(dot(_e11.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).xyz)).x;
    let _e25 = r0_;
    let _e29 = c[1];
    oDepth.x = (_e25.xxxx + _e29.xxxx).x;
    oC0_ = vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0f).wwww;
    let _e43 = oC0_;
    let _e45 = oDepth;
    return Output(_e43, _e45.x);
}
