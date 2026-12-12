struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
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
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = v2_;
    let _e20 = textureSample(t0_, s0_, _e15.xy);
    r0_ = _e20;
    let _e23 = v2_;
    let _e28 = textureSample(t1_, s1_, _e23.xy);
    r1_ = _e28;
    let _e31 = r1_;
    let _e35 = c[4];
    r1_ = (_e31.wwww + -(_e35.wwww));
    let _e41 = r1_;
    if ((((_e41.x < 0f) || (_e41.y < 0f)) || (_e41.z < 0f)) || (_e41.w < 0f)) {
        discard;
    }
    let _e55 = r0_;
    let _e58 = v0_;
    r0_.x = (_e55.wwww * _e58.wwww).x;
    let _e65 = r0_;
    let _e69 = c[3];
    r0_.y = (_e65.xxxx * _e69.wwww).y;
    let _e77 = c[3];
    r0_.w = _e77.wwww.w;
    let _e83 = r0_;
    let _e86 = r0_;
    let _e91 = c[1];
    r0_.x = ((_e83.xxxx * -(_e86.wwww)) + _e91.xxxx).x;
    let _e99 = r0_;
    r1_ = select(vec4<f32>(-1f, -0f, 0.5f, 1f).yyyy, vec4<f32>(-1f, -0f, 0.5f, 1f).xxxx, (_e99.xxxx >= vec4(0f)));
    let _e119 = r1_;
    if ((((_e119.x < 0f) || (_e119.y < 0f)) || (_e119.z < 0f)) || (_e119.w < 0f)) {
        discard;
    }
    let _e139 = vPos;
    let _e141 = (vec4<f32>(-1f, -0f, 0.5f, 1f).zzzz + _e139.xyyw);
    r0_.x = _e141.x;
    r0_.z = _e141.z;
    let _e148 = r0_;
    let _e151 = c[5];
    let _e153 = (_e148 * _e151.xyyw);
    r0_.x = _e153.x;
    r0_.z = _e153.z;
    let _e160 = r0_;
    let _e161 = _e160.xzzw;
    let _e166 = textureSample(t2_, s2_, _e161.xy);
    r1_ = _e166;
    let _e169 = r0_;
    let _e173 = c[2];
    let _e176 = r1_;
    r0_.x = ((_e169.yyyy * _e173.xxxx) + -(_e176.xxxx)).x;
    let _e185 = r0_;
    let _e189 = c[5];
    r0_.x = (_e185.xxxx + -(_e189.zzzz)).x;
    let _e197 = r0_;
    r1_ = (_e197.xxxx + vec4<f32>(-1f, -0f, 0.5f, 1f).wwww);
    let _e208 = r1_;
    if ((((_e208.x < 0f) || (_e208.y < 0f)) || (_e208.z < 0f)) || (_e208.w < 0f)) {
        discard;
    }
    let _e223 = c[5];
    r0_.z = _e223.zzzz.z;
    let _e229 = r0_;
    let _e233 = c[2];
    let _e236 = r0_;
    r0_.x = saturate(((_e229.yyyy * _e233.xxxx) + _e236.zzzz)).x;
    let _e245 = r0_;
    let _e249 = c[6];
    r0_ = (_e245.xxxx + -(_e249.zzzz));
    let _e255 = r0_;
    if ((((_e255.x < 0f) || (_e255.y < 0f)) || (_e255.z < 0f)) || (_e255.w < 0f)) {
        discard;
    }
    let _e270 = c[7];
    let _e272 = v1_;
    let _e274 = (_e270 + -(_e272));
    r0_.x = _e274.x;
    r0_.y = _e274.y;
    r0_.z = _e274.z;
    let _e283 = r0_;
    let _e285 = r0_;
    r0_.x = vec4(dot(_e283.xyz, _e285.xyz)).x;
    let _e294 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e294.xxxx.w))).x;
    let _e304 = r0_;
    r0_.x = vec4((1f / _e304.xxxx.w)).x;
    let _e314 = r0_;
    let _e318 = c[7];
    r0_.x = (_e314.xxxx * _e318.wwww).x;
    let _e325 = r0_;
    let _e328 = r0_;
    r0_.y = (_e325.xxxx * _e328.xxxx).y;
    let _e335 = r0_;
    oC0_.x = _e335.x;
    oC0_.y = _e335.y;
    let _e347 = -(vec4<f32>(-1f, -0f, 0.5f, 1f).xyyx);
    oC0_.z = _e347.z;
    oC0_.w = _e347.w;
    let _e354 = oC0_;
    return Output(_e354);
}
