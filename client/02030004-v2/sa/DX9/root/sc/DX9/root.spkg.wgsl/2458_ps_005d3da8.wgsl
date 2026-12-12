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
    let _e172 = c[2];
    r1_ = _e172;
    let _e175 = r0_;
    let _e177 = r1_;
    let _e180 = c[3];
    r0_ = ((_e175 * _e177) + _e180);
    let _e185 = r0_;
    r1_.x = vec4(dot(_e185.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e200 = c[4];
    let _e202 = r1_;
    let _e205 = r0_;
    r2_ = mix(_e205, _e202.xxxx, _e200);
    let _e209 = v1_;
    let _e210 = _e209.zwzw;
    let _e215 = textureSample(t2_, s2_, _e210.xy);
    r0_ = _e215;
    let _e218 = r0_;
    let _e221 = r2_;
    r0_.y = (_e218.xxxx * _e221.wwww).y;
    let _e228 = r2_;
    let _e231 = r0_;
    let _e236 = c[1];
    r0_.x = ((_e228.wwww * -(_e231.xxxx)) + _e236.xxxx).x;
    let _e244 = r0_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e244.xxxx >= vec4(0f)));
    let _e264 = r1_;
    if ((((_e264.x < 0f) || (_e264.y < 0f)) || (_e264.z < 0f)) || (_e264.w < 0f)) {
        discard;
    }
    let _e278 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e278.xxxx.w))).x;
    let _e288 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e288.yyyy.w))).z;
    let _e298 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e298.zzzz.w))).w;
    let _e308 = r0_;
    oC0_.x = vec4((1f / _e308.xxxx.w)).x;
    let _e318 = r0_;
    oC0_.y = vec4((1f / _e318.zzzz.w)).y;
    let _e328 = r0_;
    oC0_.z = vec4((1f / _e328.wwww.w)).z;
    let _e338 = r0_;
    oC0_.w = _e338.yyyy.w;
    let _e344 = oC0_;
    return Output(_e344);
}
