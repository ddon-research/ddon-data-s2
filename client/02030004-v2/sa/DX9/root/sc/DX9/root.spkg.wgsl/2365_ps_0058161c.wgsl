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
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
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
    r0_ = (_e165 * _e167);
    let _e171 = v1_;
    let _e172 = _e171.zwzw;
    let _e177 = textureSample(t2_, s2_, _e172.xy);
    r1_ = _e177;
    let _e180 = r0_;
    let _e183 = r1_;
    r1_.y = (_e180.wwww * _e183.xxxx).y;
    let _e190 = r0_;
    let _e193 = r1_;
    let _e198 = c[1];
    r0_.w = ((_e190.wwww * -(_e193.xxxx)) + _e198.xxxx).w;
    let _e206 = r0_;
    r2_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e206.wwww >= vec4(0f)));
    let _e226 = r2_;
    if ((((_e226.x < 0f) || (_e226.y < 0f)) || (_e226.z < 0f)) || (_e226.w < 0f)) {
        discard;
    }
    let _e240 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e240.xxxx.w))).x;
    let _e250 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e250.yyyy.w))).y;
    let _e260 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e260.zzzz.w))).z;
    let _e270 = r0_;
    oC0_.x = vec4((1f / _e270.xxxx.w)).x;
    let _e280 = r0_;
    oC0_.y = vec4((1f / _e280.yyyy.w)).y;
    let _e290 = r0_;
    oC0_.z = vec4((1f / _e290.zzzz.w)).z;
    let _e300 = r1_;
    oC0_.w = _e300.yyyy.w;
    let _e306 = oC0_;
    return Output(_e306);
}
