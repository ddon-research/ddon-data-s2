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
    let _e132 = r0_;
    r2_.w = _e132.yyyy.w;
    let _e138 = r2_;
    let _e140 = v0_;
    r0_ = (_e138 * _e140);
    let _e145 = c[2];
    r1_ = _e145;
    let _e148 = r0_;
    let _e150 = r1_;
    let _e153 = c[3];
    r0_ = ((_e148 * _e150) + _e153);
    let _e158 = r0_;
    let _e163 = c[1];
    r1_.x = (-(_e158.wwww) + _e163.xxxx).x;
    let _e170 = r1_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e170.xxxx >= vec4(0f)));
    let _e190 = r1_;
    if ((((_e190.x < 0f) || (_e190.y < 0f)) || (_e190.z < 0f)) || (_e190.w < 0f)) {
        discard;
    }
    let _e204 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e204.xxxx.w))).x;
    let _e214 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e214.yyyy.w))).y;
    let _e224 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e224.zzzz.w))).z;
    let _e234 = r0_;
    oC0_.x = vec4((1f / _e234.xxxx.w)).x;
    let _e244 = r0_;
    oC0_.y = vec4((1f / _e244.yyyy.w)).y;
    let _e254 = r0_;
    oC0_.z = vec4((1f / _e254.zzzz.w)).z;
    let _e264 = r0_;
    oC0_.w = _e264.wwww.w;
    let _e270 = oC0_;
    return Output(_e270);
}
