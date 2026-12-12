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
var<private> r3_: vec4<f32>;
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
    r2_ = (_e34.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e45 = r2_;
    let _e54 = r1_;
    let _e58 = saturate(((_e45.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e54.wwww));
    r1_.x = _e58.x;
    r1_.z = _e58.z;
    let _e65 = r1_;
    r3_.x = vec4(pow(abs(_e65.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e82 = r2_;
    let _e92 = r1_;
    r1_.x = ((_e82.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e92.wwww).x;
    let _e100 = r2_;
    let _e110 = r1_;
    r1_.x = saturate(((_e100.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e110.xxxx)).x;
    let _e119 = r1_;
    r3_.y = vec4(pow(abs(_e119.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e136 = r1_;
    r3_.z = vec4(pow(abs(_e136.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e153 = r0_;
    let _e155 = v0_;
    r0_ = (_e153 * _e155);
    let _e159 = r1_;
    r3_.w = _e159.yyyy.w;
    let _e165 = r0_;
    let _e167 = r3_;
    r1_ = (_e165 * _e167);
    let _e171 = r1_;
    r2_.x = vec4(dot(_e171.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e185 = r0_;
    let _e187 = r3_;
    let _e190 = r2_;
    r0_ = ((_e185 * -(_e187)) + _e190.xxxx);
    let _e197 = c[2];
    let _e199 = r0_;
    let _e201 = r1_;
    r0_ = ((_e197 * _e199) + _e201);
    let _e206 = r0_;
    let _e211 = c[1];
    r1_.x = (-(_e206.wwww) + _e211.xxxx).x;
    let _e218 = r1_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e218.xxxx >= vec4(0f)));
    let _e238 = r1_;
    if ((((_e238.x < 0f) || (_e238.y < 0f)) || (_e238.z < 0f)) || (_e238.w < 0f)) {
        discard;
    }
    let _e252 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e252.xxxx.w))).x;
    let _e262 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e262.yyyy.w))).y;
    let _e272 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e272.zzzz.w))).z;
    let _e282 = r0_;
    oC0_.x = vec4((1f / _e282.xxxx.w)).x;
    let _e292 = r0_;
    oC0_.y = vec4((1f / _e292.yyyy.w)).y;
    let _e302 = r0_;
    oC0_.z = vec4((1f / _e302.zzzz.w)).z;
    let _e312 = r0_;
    oC0_.w = _e312.wwww.w;
    let _e318 = oC0_;
    return Output(_e318);
}
