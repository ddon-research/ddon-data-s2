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
    r0_.x = vec4(dot(_e11.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, -0.000001f).xyz)).x;
    let _e25 = r0_;
    r0_.x = (_e25.xxxx + vec4<f32>(1f, 0.003921569f, 0.0000153787f, -0.000001f).wwww).x;
    let _e38 = r0_;
    oC0_.w = select(vec4<f32>(1f, 0f, 0f, 0f).yyyy, vec4<f32>(1f, 0f, 0f, 0f).xxxx, (_e38.xxxx >= vec4(0f))).w;
    let _e64 = vec4<f32>(1f, 0f, 0f, 0f).yyyy;
    oC0_.x = _e64.x;
    oC0_.y = _e64.y;
    oC0_.z = _e64.z;
    let _e73 = oC0_;
    return Output(_e73);
}
