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
    let _e13 = v1_;
    let _e14 = _e13.zwzw;
    let _e19 = textureSample(t1_, s1_, _e14.xy);
    r1_ = _e19;
    let _e22 = r1_;
    r2_ = (_e22.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e33 = r2_;
    let _e42 = r1_;
    let _e46 = saturate(((_e33.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e42.wwww));
    r0_.x = _e46.x;
    r0_.z = _e46.z;
    let _e53 = r0_;
    r3_.x = vec4(pow(abs(_e53.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e70 = r2_;
    let _e80 = r1_;
    r0_.x = ((_e70.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e80.wwww).x;
    let _e88 = r2_;
    let _e98 = r0_;
    r0_.x = saturate(((_e88.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e98.xxxx)).x;
    let _e107 = r0_;
    r3_.y = vec4(pow(abs(_e107.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e124 = r0_;
    r3_.z = vec4(pow(abs(_e124.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e141 = r0_;
    let _e144 = v0_;
    r0_ = (_e141.yyyy * _e144);
    let _e148 = r1_;
    r3_.w = _e148.yyyy.w;
    let _e154 = r0_;
    let _e156 = r3_;
    r0_ = (_e154 * _e156);
    let _e161 = c[2];
    r1_ = _e161;
    let _e164 = r0_;
    let _e166 = r1_;
    let _e169 = c[3];
    r0_ = ((_e164 * _e166) + _e169);
    let _e174 = r0_;
    r1_.x = vec4(dot(_e174.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e189 = c[4];
    let _e191 = r1_;
    let _e194 = r0_;
    r2_ = mix(_e194, _e191.xxxx, _e189);
    let _e198 = v1_;
    let _e199 = _e198.zwzw;
    let _e204 = textureSample(t2_, s2_, _e199.xy);
    r0_ = _e204;
    let _e207 = r0_;
    let _e210 = r2_;
    r0_.y = (_e207.xxxx * _e210.wwww).y;
    let _e217 = r2_;
    let _e220 = r0_;
    let _e225 = c[1];
    r0_.x = ((_e217.wwww * -(_e220.xxxx)) + _e225.xxxx).x;
    let _e233 = r0_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e233.xxxx >= vec4(0f)));
    let _e253 = r1_;
    if ((((_e253.x < 0f) || (_e253.y < 0f)) || (_e253.z < 0f)) || (_e253.w < 0f)) {
        discard;
    }
    let _e267 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e267.xxxx.w))).x;
    let _e277 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e277.yyyy.w))).z;
    let _e287 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e287.zzzz.w))).w;
    let _e297 = r0_;
    oC0_.x = vec4((1f / _e297.xxxx.w)).x;
    let _e307 = r0_;
    oC0_.y = vec4((1f / _e307.zzzz.w)).y;
    let _e317 = r0_;
    oC0_.z = vec4((1f / _e317.wwww.w)).z;
    let _e327 = r0_;
    oC0_.w = _e327.yyyy.w;
    let _e333 = oC0_;
    return Output(_e333);
}
