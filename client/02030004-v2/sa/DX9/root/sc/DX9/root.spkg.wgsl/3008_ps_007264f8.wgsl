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
    let _e6 = _e5.zwzw;
    let _e11 = textureSample(t0_, s0_, _e6.xy);
    r0_ = _e11;
    let _e14 = r0_;
    let _e17 = v0_;
    r0_.y = (_e14.xxxx * _e17.wwww).y;
    let _e24 = v0_;
    let _e27 = r0_;
    let _e32 = c[1];
    r0_.x = ((_e24.wwww * -(_e27.xxxx)) + _e32.xxxx).x;
    let _e40 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e40.xxxx >= vec4(0f)));
    let _e60 = r1_;
    if ((((_e60.x < 0f) || (_e60.y < 0f)) || (_e60.z < 0f)) || (_e60.w < 0f)) {
        discard;
    }
    let _e74 = v0_;
    r0_.x = vec4(inverseSqrt(abs(_e74.xxxx.w))).x;
    let _e84 = v0_;
    r0_.z = vec4(inverseSqrt(abs(_e84.yyyy.w))).z;
    let _e94 = v0_;
    r0_.w = vec4(inverseSqrt(abs(_e94.zzzz.w))).w;
    let _e104 = r0_;
    oC0_.x = vec4((1f / _e104.xxxx.w)).x;
    let _e114 = r0_;
    oC0_.y = vec4((1f / _e114.zzzz.w)).y;
    let _e124 = r0_;
    oC0_.z = vec4((1f / _e124.wwww.w)).z;
    let _e134 = r0_;
    oC0_.w = _e134.yyyy.w;
    let _e140 = oC0_;
    return Output(_e140);
}
