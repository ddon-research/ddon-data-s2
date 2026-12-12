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
    let _e10 = c[2];
    let _e12 = (-(_e6) + _e10.zwzw);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    r1_.x = vec4((1f / _e19.xxxx.w)).x;
    let _e29 = r0_;
    r1_.y = vec4((1f / _e29.yyyy.w)).y;
    let _e39 = r1_;
    let _e41 = v1_;
    let _e42 = (_e39 * _e41);
    r0_.x = _e42.x;
    r0_.y = _e42.y;
    let _e49 = r0_;
    let _e52 = fract(abs(_e49.xyxy));
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = r0_;
    let _e64 = r0_;
    let _e70 = select(-(_e64.zwzw), _e61.zwzw, (_e59 >= vec4(0f)));
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    let _e77 = r0_;
    let _e80 = c[2];
    let _e84 = c[2];
    let _e85 = mix(_e84, _e80.zwzw, _e77);
    r1_.x = _e85.x;
    r1_.y = _e85.y;
    let _e92 = r1_;
    let _e97 = textureSample(t0_, s0_, _e92.xy);
    r0_ = _e97;
    let _e100 = r0_;
    r1_ = (_e100.xzxz + vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).xxxx);
    let _e111 = r1_;
    let _e120 = r0_;
    let _e124 = saturate(((_e111.xyww * vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).yyzw) + _e120.wwww));
    r0_.x = _e124.x;
    r0_.z = _e124.z;
    let _e131 = r0_;
    r2_.x = vec4(pow(abs(_e131.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).x;
    let _e148 = r1_;
    let _e158 = r0_;
    r0_.x = ((_e148.yyyy * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).xxxx)) + _e158.wwww).x;
    let _e166 = r1_;
    let _e176 = r0_;
    r0_.x = saturate(((_e166.zzzz * -(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).yyyy)) + _e176.xxxx)).x;
    let _e185 = r0_;
    r2_.y = vec4(pow(abs(_e185.xxxx.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).y;
    let _e202 = r0_;
    r2_.z = vec4(pow(abs(_e202.zzzz.w), vec4<f32>(-0.482353f, 1.402f, 1.772f, 2.2f).wwww.w)).z;
    let _e219 = r0_;
    r2_.w = _e219.yyyy.w;
    let _e225 = r2_;
    let _e227 = v0_;
    r0_ = (_e225 * _e227);
    let _e232 = c[3];
    r1_ = _e232;
    let _e235 = r0_;
    let _e237 = r1_;
    let _e240 = c[4];
    r0_ = ((_e235 * _e237) + _e240);
    let _e245 = r0_;
    r1_.x = vec4(dot(_e245.xyz, vec4<f32>(0.2989f, 0.5866f, 0.1145f, 0f).xyz)).x;
    let _e260 = c[5];
    let _e262 = r1_;
    let _e265 = r0_;
    r2_ = mix(_e265, _e262.xxxx, _e260);
    let _e269 = v1_;
    let _e270 = _e269.zwzw;
    let _e275 = textureSample(t1_, s1_, _e270.xy);
    r0_ = _e275;
    let _e278 = r0_;
    let _e281 = r2_;
    r0_.y = (_e278.xxxx * _e281.wwww).y;
    let _e288 = r2_;
    let _e291 = r0_;
    let _e296 = c[1];
    r0_.x = ((_e288.wwww * -(_e291.xxxx)) + _e296.xxxx).x;
    let _e304 = r0_;
    r1_ = select(vec4<f32>(0.34414f, 0.71414f, -1f, -0f).wwww, vec4<f32>(0.34414f, 0.71414f, -1f, -0f).zzzz, (_e304.xxxx >= vec4(0f)));
    let _e324 = r1_;
    if ((((_e324.x < 0f) || (_e324.y < 0f)) || (_e324.z < 0f)) || (_e324.w < 0f)) {
        discard;
    }
    let _e338 = r2_;
    r0_.x = vec4(inverseSqrt(abs(_e338.xxxx.w))).x;
    let _e348 = r2_;
    r0_.z = vec4(inverseSqrt(abs(_e348.yyyy.w))).z;
    let _e358 = r2_;
    r0_.w = vec4(inverseSqrt(abs(_e358.zzzz.w))).w;
    let _e368 = r0_;
    oC0_.x = vec4((1f / _e368.xxxx.w)).x;
    let _e378 = r0_;
    oC0_.y = vec4((1f / _e378.zzzz.w)).y;
    let _e388 = r0_;
    oC0_.z = vec4((1f / _e388.wwww.w)).z;
    let _e398 = r0_;
    oC0_.w = _e398.yyyy.w;
    let _e404 = oC0_;
    return Output(_e404);
}
