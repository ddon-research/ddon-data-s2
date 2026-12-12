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
    r1_.x = vec4(dot(_e158.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e173 = c[4];
    let _e175 = r1_;
    let _e178 = r0_;
    r2_ = mix(_e178, _e175.xxxx, _e173);
    let _e182 = v1_;
    let _e183 = _e182.zwzw;
    let _e188 = textureSample(t1_, s1_, _e183.xy);
    r0_ = _e188;
    let _e191 = r0_;
    let _e194 = r2_;
    r0_.y = (_e191.xxxx * _e194.wwww).y;
    let _e201 = r2_;
    let _e204 = r0_;
    let _e209 = c[1];
    r0_.x = ((_e201.wwww * -(_e204.xxxx)) + _e209.xxxx).x;
    let _e217 = r0_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e217.xxxx >= vec4(0f)));
    let _e237 = r1_;
    if ((((_e237.x < 0f) || (_e237.y < 0f)) || (_e237.z < 0f)) || (_e237.w < 0f)) {
        discard;
    }
    let _e251 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e251.xxxx.w))).x;
    let _e261 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e261.yyyy.w))).z;
    let _e271 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e271.zzzz.w))).w;
    let _e281 = r0_;
    oC0_.x = vec4((1f / _e281.xxxx.w)).x;
    let _e291 = r0_;
    oC0_.y = vec4((1f / _e291.zzzz.w)).y;
    let _e301 = r0_;
    oC0_.z = vec4((1f / _e301.wwww.w)).z;
    let _e311 = r0_;
    oC0_.w = _e311.yyyy.w;
    let _e317 = oC0_;
    return Output(_e317);
}
