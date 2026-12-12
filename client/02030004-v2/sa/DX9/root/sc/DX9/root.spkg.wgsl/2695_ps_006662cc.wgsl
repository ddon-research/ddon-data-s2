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
    let _e15 = r0_;
    let _e16 = (_e13 * _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    r0_.z = _e16.z;
    let _e25 = r0_;
    let _e27 = v0_;
    r0_ = (_e25 * _e27);
    let _e32 = c[2];
    r1_ = _e32;
    let _e35 = r0_;
    let _e37 = r1_;
    let _e40 = c[3];
    r0_ = ((_e35 * _e37) + _e40);
    let _e45 = r0_;
    let _e50 = c[1];
    r1_.x = (-(_e45.wwww) + _e50.xxxx).x;
    let _e57 = r1_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e57.xxxx >= vec4(0f)));
    let _e77 = r1_;
    if ((((_e77.x < 0f) || (_e77.y < 0f)) || (_e77.z < 0f)) || (_e77.w < 0f)) {
        discard;
    }
    let _e91 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e91.xxxx.w))).x;
    let _e101 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e101.yyyy.w))).y;
    let _e111 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e111.zzzz.w))).z;
    let _e121 = r0_;
    oC0_.x = vec4((1f / _e121.xxxx.w)).x;
    let _e131 = r0_;
    oC0_.y = vec4((1f / _e131.yyyy.w)).y;
    let _e141 = r0_;
    oC0_.z = vec4((1f / _e141.zzzz.w)).z;
    let _e151 = r0_;
    oC0_.w = _e151.wwww.w;
    let _e157 = oC0_;
    return Output(_e157);
}
