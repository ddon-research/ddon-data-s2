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
var<private> r4_: vec4<f32>;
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
    r3_ = (_e141.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e152 = r3_;
    let _e161 = r1_;
    let _e165 = saturate(((_e152.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e161.wwww));
    r0_.x = _e165.x;
    r0_.z = _e165.z;
    let _e172 = r0_;
    r4_.x = vec4(pow(abs(_e172.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e189 = r3_;
    let _e199 = r1_;
    r0_.x = ((_e189.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e199.wwww).x;
    let _e207 = r3_;
    let _e217 = r0_;
    r0_.x = saturate(((_e207.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e217.xxxx)).x;
    let _e226 = r0_;
    r4_.y = vec4(pow(abs(_e226.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e243 = r0_;
    r4_.z = vec4(pow(abs(_e243.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e260 = r0_;
    r2_.w = _e260.yyyy.w;
    let _e266 = r2_;
    let _e268 = v0_;
    r0_ = (_e266 * _e268);
    let _e272 = r1_;
    r4_.w = _e272.yyyy.w;
    let _e278 = r0_;
    let _e280 = r4_;
    r1_ = (_e278 * _e280);
    let _e284 = r0_;
    let _e287 = r4_;
    let _e292 = c[1];
    r0_.x = ((_e284.wwww * -(_e287.wwww)) + _e292.xxxx).x;
    let _e300 = r0_;
    r0_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e300.xxxx >= vec4(0f)));
    let _e320 = r0_;
    if ((((_e320.x < 0f) || (_e320.y < 0f)) || (_e320.z < 0f)) || (_e320.w < 0f)) {
        discard;
    }
    let _e334 = r1_;
    r0_.x = vec4(inverseSqrt(abs(_e334.xxxx.w))).x;
    let _e344 = r1_;
    r0_.y = vec4(inverseSqrt(abs(_e344.yyyy.w))).y;
    let _e354 = r1_;
    r0_.z = vec4(inverseSqrt(abs(_e354.zzzz.w))).z;
    let _e364 = r0_;
    oC0_.x = vec4((1f / _e364.xxxx.w)).x;
    let _e374 = r0_;
    oC0_.y = vec4((1f / _e374.yyyy.w)).y;
    let _e384 = r0_;
    oC0_.z = vec4((1f / _e384.zzzz.w)).z;
    let _e394 = r1_;
    oC0_.w = _e394.wwww.w;
    let _e400 = oC0_;
    return Output(_e400);
}
