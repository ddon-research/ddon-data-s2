struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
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
    let _e6 = c[2];
    let _e8 = v1_;
    let _e9 = (_e6 + _e8);
    r0_.x = _e9.x;
    r0_.y = _e9.y;
    let _e16 = v1_;
    let _e18 = r0_;
    let _e21 = c[2];
    let _e25 = select(_e21, _e18, (_e16 >= vec4(0f)));
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e33 = c[2];
    let _e36 = r0_;
    let _e37 = min(_e33.zwzw, _e36);
    r1_.x = _e37.x;
    r1_.y = _e37.y;
    let _e44 = r1_;
    let _e49 = textureSample(t0_, s0_, _e44.xy);
    r0_ = _e49;
    let _e52 = r0_;
    r1_ = (_e52.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e63 = r1_;
    let _e72 = r0_;
    let _e76 = saturate(((_e63.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e72.wwww));
    r0_.x = _e76.x;
    r0_.z = _e76.z;
    let _e83 = r0_;
    r2_.x = vec4(pow(abs(_e83.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e100 = r1_;
    let _e110 = r0_;
    r0_.x = ((_e100.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e110.wwww).x;
    let _e118 = r1_;
    let _e128 = r0_;
    r0_.x = saturate(((_e118.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e128.xxxx)).x;
    let _e137 = r0_;
    r2_.y = vec4(pow(abs(_e137.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e154 = r0_;
    r2_.z = vec4(pow(abs(_e154.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e171 = r0_;
    r2_.w = _e171.yyyy.w;
    let _e177 = r2_;
    let _e179 = v0_;
    r0_ = (_e177 * _e179);
    let _e184 = c[3];
    r1_ = _e184;
    let _e187 = r0_;
    let _e189 = r1_;
    let _e192 = c[4];
    r0_ = ((_e187 * _e189) + _e192);
    let _e197 = r0_;
    r1_.x = vec4(dot(_e197.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e212 = c[5];
    let _e214 = r1_;
    let _e217 = r0_;
    r2_ = mix(_e217, _e214.xxxx, _e212);
    let _e221 = v1_;
    let _e222 = _e221.zwzw;
    let _e227 = textureSample(t1_, s1_, _e222.xy);
    r0_ = _e227;
    let _e230 = r0_;
    let _e233 = r2_;
    r0_.y = (_e230.xxxx * _e233.wwww).y;
    let _e240 = r2_;
    let _e243 = r0_;
    let _e248 = c[1];
    r0_.x = ((_e240.wwww * -(_e243.xxxx)) + _e248.xxxx).x;
    let _e256 = r0_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e256.xxxx >= vec4(0f)));
    let _e276 = r1_;
    if ((((_e276.x < 0f) || (_e276.y < 0f)) || (_e276.z < 0f)) || (_e276.w < 0f)) {
        discard;
    }
    let _e290 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e290.xxxx.w))).x;
    let _e300 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e300.yyyy.w))).z;
    let _e310 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e310.zzzz.w))).w;
    let _e320 = r0_;
    oC0_.x = vec4((1f / _e320.xxxx.w)).x;
    let _e330 = r0_;
    oC0_.y = vec4((1f / _e330.zzzz.w)).y;
    let _e340 = r0_;
    oC0_.z = vec4((1f / _e340.wwww.w)).z;
    let _e350 = r0_;
    oC0_.w = _e350.yyyy.w;
    let _e356 = oC0_;
    return Output(_e356);
}
