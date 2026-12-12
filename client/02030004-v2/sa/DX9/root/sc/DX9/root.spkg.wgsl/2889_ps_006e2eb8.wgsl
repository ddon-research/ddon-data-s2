struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    let _e16 = v0_;
    r0_.x = (_e13.wwww * _e16.wwww).x;
    let _e23 = v0_;
    let _e26 = r0_;
    let _e31 = c[1];
    r0_.y = ((_e23.wwww * -(_e26.wwww)) + _e31.xxxx).y;
    let _e39 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e39.yyyy >= vec4(0f)));
    let _e59 = r1_;
    if ((((_e59.x < 0f) || (_e59.y < 0f)) || (_e59.z < 0f)) || (_e59.w < 0f)) {
        discard;
    }
    let _e77 = vec4<f32>(-1f, -0f, 0f, 0f).zzzz;
    oC0_.x = _e77.x;
    oC0_.y = _e77.y;
    oC0_.z = _e77.z;
    let _e86 = r0_;
    oC0_.w = _e86.xxxx.w;
    let _e92 = oC0_;
    return Output(_e92);
}
