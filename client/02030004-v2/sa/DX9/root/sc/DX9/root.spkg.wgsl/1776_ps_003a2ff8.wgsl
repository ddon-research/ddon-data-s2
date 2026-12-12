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
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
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
    let _e69 = v1_;
    let _e70 = _e69.zwzw;
    let _e75 = textureSample(t1_, s1_, _e70.xy);
    r0_ = _e75;
    let _e78 = r0_;
    let _e81 = r2_;
    r0_.y = (_e78.xxxx * _e81.wwww).y;
    let _e88 = r2_;
    let _e91 = r0_;
    let _e96 = c[1];
    r0_.x = ((_e88.wwww * -(_e91.xxxx)) + _e96.xxxx).x;
    let _e104 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0f, 0f).yyyy, vec4<f32>(-1f, -0f, 0f, 0f).xxxx, (_e104.xxxx >= vec4(0f)));
    let _e124 = r1_;
    if ((((_e124.x < 0f) || (_e124.y < 0f)) || (_e124.z < 0f)) || (_e124.w < 0f)) {
        discard;
    }
    let _e138 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e138.xxxx.w))).x;
    let _e148 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e148.yyyy.w))).z;
    let _e158 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e158.zzzz.w))).w;
    let _e168 = r0_;
    oC0_.x = vec4((1f / _e168.xxxx.w)).x;
    let _e178 = r0_;
    oC0_.y = vec4((1f / _e178.zzzz.w)).y;
    let _e188 = r0_;
    oC0_.z = vec4((1f / _e188.wwww.w)).z;
    let _e198 = r0_;
    oC0_.w = _e198.yyyy.w;
    let _e204 = oC0_;
    return Output(_e204);
}
