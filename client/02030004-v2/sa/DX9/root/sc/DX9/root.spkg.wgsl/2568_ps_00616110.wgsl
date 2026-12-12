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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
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
    let _e25 = v1_;
    let _e26 = _e25.zwzw;
    let _e31 = textureSample(t1_, s1_, _e26.xy);
    r1_ = _e31;
    let _e34 = r1_;
    let _e36 = r1_;
    let _e37 = (_e34 * _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    r1_.z = _e37.z;
    let _e46 = r0_;
    let _e48 = v0_;
    r0_ = (_e46 * _e48);
    let _e52 = r0_;
    let _e54 = r1_;
    r2_ = (_e52 * _e54);
    let _e58 = r0_;
    let _e61 = r1_;
    let _e66 = c[1];
    r0_.x = ((_e58.wwww * -(_e61.wwww)) + _e66.xxxx).x;
    let _e74 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e74.xxxx >= vec4(0f)));
    let _e94 = r0_;
    if ((((_e94.x < 0f) || (_e94.y < 0f)) || (_e94.z < 0f)) || (_e94.w < 0f)) {
        discard;
    }
    let _e108 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e108.xxxx.w))).x;
    let _e118 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e118.yyyy.w))).y;
    let _e128 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e128.zzzz.w))).z;
    let _e138 = r0_;
    oC0_.x = vec4((1f / _e138.xxxx.w)).x;
    let _e148 = r0_;
    oC0_.y = vec4((1f / _e148.yyyy.w)).y;
    let _e158 = r0_;
    oC0_.z = vec4((1f / _e158.zzzz.w)).z;
    let _e168 = r2_;
    oC0_.w = _e168.wwww.w;
    let _e174 = oC0_;
    return Output(_e174);
}
