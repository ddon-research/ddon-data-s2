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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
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
    let _e31 = v1_;
    let _e32 = _e31.zwzw;
    let _e37 = textureSample(t1_, s1_, _e32.xy);
    r1_ = _e37;
    let _e40 = r0_;
    let _e43 = r1_;
    r1_.y = (_e40.wwww * _e43.xxxx).y;
    let _e50 = r0_;
    let _e53 = r1_;
    let _e58 = c[1];
    r0_.w = ((_e50.wwww * -(_e53.xxxx)) + _e58.xxxx).w;
    let _e66 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e66.wwww >= vec4(0f)));
    let _e86 = r2_;
    if ((((_e86.x < 0f) || (_e86.y < 0f)) || (_e86.z < 0f)) || (_e86.w < 0f)) {
        discard;
    }
    let _e100 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e100.xxxx.w))).x;
    let _e110 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e110.yyyy.w))).y;
    let _e120 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e120.zzzz.w))).z;
    let _e130 = r0_;
    oC0_.x = vec4((1f / _e130.xxxx.w)).x;
    let _e140 = r0_;
    oC0_.y = vec4((1f / _e140.yyyy.w)).y;
    let _e150 = r0_;
    oC0_.z = vec4((1f / _e150.zzzz.w)).z;
    let _e160 = r1_;
    oC0_.w = _e160.yyyy.w;
    let _e166 = oC0_;
    return Output(_e166);
}
