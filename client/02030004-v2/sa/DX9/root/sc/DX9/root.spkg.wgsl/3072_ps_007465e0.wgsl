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
var<private> oC0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e9 = v0_;
    r0_ = (vec4<f32>(1f, 0f, 0f, 0f).xxyy * _e9.xyxx);
    let _e14 = r0_;
    let _e19 = textureSampleLevel(t0_, s0_, _e14.xy, _e14.w);
    r0_ = _e19;
    let _e22 = r0_;
    r1_ = ((_e22.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e40 = r0_;
    oC0_.w = _e40.wwww.w;
    let _e47 = c[1];
    let _e49 = r1_;
    oC0_.x = vec4(dot(_e47, _e49)).x;
    let _e57 = c[2];
    let _e59 = r1_;
    oC0_.y = vec4(dot(_e57, _e59)).y;
    let _e67 = c[3];
    let _e69 = r1_;
    oC0_.z = vec4(dot(_e67, _e69)).z;
    let _e76 = oC0_;
    return Output(_e76);
}
