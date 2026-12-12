struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e16 = c[2];
    let _e19 = c[2];
    r0_.x = vec4(dot(_e16.xyz, _e19.xyz)).x;
    let _e28 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e28.xxxx.w))).x;
    let _e38 = r0_;
    let _e42 = c[2];
    let _e43 = (_e38.xxxx * _e42);
    r0_.x = _e43.x;
    r0_.y = _e43.y;
    let _e50 = r0_;
    let _e64 = ((_e50 * vec4<f32>(0.5f, 1f, -1f, -0f).xxxx) + vec4<f32>(0.5f, 1f, -1f, -0f).xxxx);
    r0_.x = _e64.x;
    r0_.y = _e64.y;
    let _e71 = r0_;
    r0_.z = (-(_e71.yyyy) + vec4<f32>(0.5f, 1f, -1f, -0f).yyyy).z;
    let _e85 = r0_;
    let _e86 = _e85.xzzw;
    let _e91 = textureSample(t0_, s0_, _e86.xy);
    r0_ = _e91;
    let _e94 = v2_;
    let _e99 = textureSample(t1_, s1_, _e94.xy);
    r1_ = _e99;
    let _e102 = r1_;
    let _e106 = c[6];
    r1_ = (_e102.yyyy + -(_e106.wwww));
    let _e112 = r1_;
    if ((((_e112.x < 0f) || (_e112.y < 0f)) || (_e112.z < 0f)) || (_e112.w < 0f)) {
        discard;
    }
    let _e126 = r0_;
    let _e129 = v1_;
    r0_.x = (_e126.wwww * _e129.wwww).x;
    let _e136 = r0_;
    let _e140 = c[5];
    r0_.y = (_e136.xxxx * _e140.wwww).y;
    let _e148 = c[5];
    r0_.w = _e148.wwww.w;
    let _e154 = r0_;
    let _e157 = r0_;
    let _e162 = c[3];
    r0_.x = ((_e154.xxxx * -(_e157.wwww)) + _e162.xxxx).x;
    let _e170 = r0_;
    r1_ = select(vec4<f32>(0.5f, 1f, -1f, -0f).wwww, vec4<f32>(0.5f, 1f, -1f, -0f).zzzz, (_e170.xxxx >= vec4(0f)));
    let _e190 = r1_;
    if ((((_e190.x < 0f) || (_e190.y < 0f)) || (_e190.z < 0f)) || (_e190.w < 0f)) {
        discard;
    }
    let _e210 = vPos;
    let _e212 = (vec4<f32>(0.5f, 1f, -1f, -0f).xxxx + _e210.xyyw);
    r0_.x = _e212.x;
    r0_.z = _e212.z;
    let _e219 = r0_;
    let _e222 = c[7];
    let _e224 = (_e219 * _e222.xyyw);
    r0_.x = _e224.x;
    r0_.z = _e224.z;
    let _e231 = r0_;
    let _e232 = _e231.xzzw;
    let _e237 = textureSample(t2_, s2_, _e232.xy);
    r1_ = _e237;
    let _e240 = r0_;
    let _e244 = c[4];
    let _e247 = r1_;
    r0_.x = ((_e240.yyyy * _e244.xxxx) + -(_e247.xxxx)).x;
    let _e256 = r0_;
    let _e260 = c[7];
    r0_.x = (_e256.xxxx + -(_e260.zzzz)).x;
    let _e268 = r0_;
    r1_ = (_e268.xxxx + vec4<f32>(0.5f, 1f, -1f, -0f).yyyy);
    let _e279 = r1_;
    if ((((_e279.x < 0f) || (_e279.y < 0f)) || (_e279.z < 0f)) || (_e279.w < 0f)) {
        discard;
    }
    let _e294 = c[7];
    r0_.z = _e294.zzzz.z;
    let _e300 = r0_;
    let _e304 = c[4];
    let _e307 = r0_;
    r0_.x = saturate(((_e300.yyyy * _e304.xxxx) + _e307.zzzz)).x;
    let _e316 = v0_;
    r0_.y = vec4((1f / _e316.yyyy.w)).y;
    let _e326 = r0_;
    let _e329 = v0_;
    r0_.y = (_e326.yyyy * _e329.xxxx).y;
    let _e336 = r0_;
    let _e340 = c[8];
    r1_ = (_e336.xxxx + -(_e340.zzzz));
    let _e346 = r1_;
    if ((((_e346.x < 0f) || (_e346.y < 0f)) || (_e346.z < 0f)) || (_e346.w < 0f)) {
        discard;
    }
    let _e360 = r0_;
    let _e362 = dpdx(_e360.yyyy);
    r0_.x = _e362.x;
    let _e367 = r0_;
    let _e369 = dpdy(_e367.yyyy);
    r0_.z = _e369.z;
    let _e374 = r0_;
    let _e378 = r0_;
    r0_.x = (abs(_e374.zzzz) + abs(_e378.xxxx)).x;
    let _e386 = r0_;
    let _e390 = c[8];
    let _e393 = r0_;
    r0_.x = ((_e386.xxxx * _e390.yyyy) + _e393.yyyy).x;
    let _e401 = r0_;
    let _e404 = r0_;
    r0_.y = (_e401.xxxx * _e404.xxxx).y;
    let _e411 = r0_;
    oC0_.x = _e411.x;
    oC0_.y = _e411.y;
    let _e423 = -(vec4<f32>(0.5f, 1f, -1f, -0f).xywz);
    oC0_.z = _e423.z;
    oC0_.w = _e423.w;
    let _e430 = oC0_;
    return Output(_e430);
}
