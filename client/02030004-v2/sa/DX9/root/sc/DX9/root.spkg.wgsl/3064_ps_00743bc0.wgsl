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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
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
    let _e16 = v0_;
    r0_ = (_e13.yyyy * _e16);
    let _e21 = c[2];
    r1_ = _e21;
    let _e24 = r0_;
    let _e26 = r1_;
    let _e29 = c[3];
    r0_ = ((_e24 * _e26) + _e29);
    let _e34 = v1_;
    let _e35 = _e34.zwzw;
    let _e40 = textureSample(t1_, s1_, _e35.xy);
    r1_ = _e40;
    let _e43 = r0_;
    let _e46 = r1_;
    r1_.y = (_e43.wwww * _e46.xxxx).y;
    let _e53 = r0_;
    let _e56 = r1_;
    let _e61 = c[1];
    r0_.w = ((_e53.wwww * -(_e56.xxxx)) + _e61.xxxx).w;
    let _e69 = r0_;
    r2_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e69.wwww >= vec4(0f)));
    let _e89 = r2_;
    if ((((_e89.x < 0f) || (_e89.y < 0f)) || (_e89.z < 0f)) || (_e89.w < 0f)) {
        discard;
    }
    let _e103 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e103.xxxx.w))).x;
    let _e113 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e113.yyyy.w))).y;
    let _e123 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e123.zzzz.w))).z;
    let _e133 = r0_;
    oC0_.x = vec4((1f / _e133.xxxx.w)).x;
    let _e143 = r0_;
    oC0_.y = vec4((1f / _e143.yyyy.w)).y;
    let _e153 = r0_;
    oC0_.z = vec4((1f / _e153.zzzz.w)).z;
    let _e163 = r1_;
    oC0_.w = _e163.yyyy.w;
    let _e169 = oC0_;
    return Output(_e169);
}
