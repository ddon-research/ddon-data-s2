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
    let _e32 = c[2];
    r1_ = _e32;
    let _e35 = r0_;
    let _e37 = r1_;
    let _e40 = c[3];
    r0_ = ((_e35 * _e37) + _e40);
    let _e45 = r0_;
    r1_.x = vec4(dot(_e45.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e60 = c[4];
    let _e62 = r1_;
    let _e65 = r0_;
    r2_ = mix(_e65, _e62.xxxx, _e60);
    let _e69 = r2_;
    let _e74 = c[1];
    r0_.x = (-(_e69.wwww) + _e74.xxxx).x;
    let _e81 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e81.xxxx >= vec4(0f)));
    let _e101 = r0_;
    if ((((_e101.x < 0f) || (_e101.y < 0f)) || (_e101.z < 0f)) || (_e101.w < 0f)) {
        discard;
    }
    let _e115 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e115.xxxx.w))).x;
    let _e125 = r2_;
    r0_.y = vec4(inverseSqrt(abs(_e125.yyyy.w))).y;
    let _e135 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e135.zzzz.w))).z;
    let _e145 = r0_;
    oC0_.x = vec4((1f / _e145.xxxx.w)).x;
    let _e155 = r0_;
    oC0_.y = vec4((1f / _e155.yyyy.w)).y;
    let _e165 = r0_;
    oC0_.z = vec4((1f / _e165.zzzz.w)).z;
    let _e175 = r2_;
    oC0_.w = _e175.wwww.w;
    let _e181 = oC0_;
    return Output(_e181);
}
