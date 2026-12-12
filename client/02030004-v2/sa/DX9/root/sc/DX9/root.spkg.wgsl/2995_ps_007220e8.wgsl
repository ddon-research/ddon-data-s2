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
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r3_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e10 = textureSample(t0_, s0_, _e5.xy);
    r0_ = _e10;
    let _e13 = r0_;
    r1_ = (_e13.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e24 = r1_;
    let _e33 = r0_;
    let _e37 = saturate(((_e24.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e33.wwww));
    r0_.x = _e37.x;
    r0_.z = _e37.z;
    let _e44 = r0_;
    r2_.x = vec4(pow(abs(_e44.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e61 = r1_;
    let _e71 = r0_;
    r0_.x = ((_e61.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e71.wwww).x;
    let _e79 = r1_;
    let _e89 = r0_;
    r0_.x = saturate(((_e79.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e89.xxxx)).x;
    let _e98 = r0_;
    r2_.y = vec4(pow(abs(_e98.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e115 = r0_;
    r2_.z = vec4(pow(abs(_e115.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e132 = v1_;
    let _e133 = _e132.zwzw;
    let _e138 = textureSample(t1_, s1_, _e133.xy);
    r1_ = _e138;
    let _e141 = r1_;
    let _e143 = r1_;
    let _e144 = (_e141 * _e143);
    r1_.x = _e144.x;
    r1_.y = _e144.y;
    r1_.z = _e144.z;
    let _e153 = r0_;
    r2_.w = _e153.yyyy.w;
    let _e159 = r2_;
    let _e161 = v0_;
    r0_ = (_e159 * _e161);
    let _e165 = r0_;
    let _e167 = r1_;
    r2_ = (_e165 * _e167);
    let _e171 = r2_;
    r3_.x = vec4(dot(_e171.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e185 = r0_;
    let _e187 = r1_;
    let _e190 = r3_;
    r0_ = ((_e185 * -(_e187)) + _e190.xxxx);
    let _e197 = c[2];
    let _e199 = r0_;
    let _e201 = r2_;
    r0_ = ((_e197 * _e199) + _e201);
    let _e206 = v1_;
    let _e207 = _e206.zwzw;
    let _e212 = textureSample(t2_, s2_, _e207.xy);
    r1_ = _e212;
    let _e215 = r0_;
    let _e218 = r1_;
    r1_.y = (_e215.wwww * _e218.xxxx).y;
    let _e225 = r0_;
    let _e228 = r1_;
    let _e233 = c[1];
    r0_.w = ((_e225.wwww * -(_e228.xxxx)) + _e233.xxxx).w;
    let _e241 = r0_;
    r2_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e241.wwww >= vec4(0f)));
    let _e261 = r2_;
    if ((((_e261.x < 0f) || (_e261.y < 0f)) || (_e261.z < 0f)) || (_e261.w < 0f)) {
        discard;
    }
    let _e275 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e275.xxxx.w))).x;
    let _e285 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e285.yyyy.w))).y;
    let _e295 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e295.zzzz.w))).z;
    let _e305 = r0_;
    oC0_.x = vec4((1f / _e305.xxxx.w)).x;
    let _e315 = r0_;
    oC0_.y = vec4((1f / _e315.yyyy.w)).y;
    let _e325 = r0_;
    oC0_.z = vec4((1f / _e325.zzzz.w)).z;
    let _e335 = r1_;
    oC0_.w = _e335.yyyy.w;
    let _e341 = oC0_;
    return Output(_e341);
}
