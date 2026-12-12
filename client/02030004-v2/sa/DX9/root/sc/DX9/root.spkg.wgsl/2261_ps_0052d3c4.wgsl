struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(4) 
var t2_: texture_2d<f32>;
@group(1) @binding(5) 
var s2_: sampler;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> r1_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> oC0_: vec4<f32>;
var<private> oDepth: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @location(4) in_v3_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e23 = vPos;
    let _e24 = (vec4<f32>(0.5f, 1f, 0f, 0f).xxxx + _e23);
    r0_.x = _e24.x;
    r0_.y = _e24.y;
    let _e31 = r0_;
    let _e34 = c[4];
    let _e35 = (_e31 * _e34);
    r0_.x = _e35.x;
    r0_.y = _e35.y;
    let _e42 = r0_;
    let _e47 = textureSample(t2_, s2_, _e42.xy);
    r0_ = _e47;
    let _e50 = v3_;
    let _e55 = textureSample(t1_, s1_, _e50.xy);
    r1_ = _e55;
    let _e58 = r1_;
    let _e62 = c[3];
    r0_.y = (_e58.wwww * _e62.wwww).y;
    let _e69 = r0_;
    let _e73 = c[1];
    r0_.y = (_e69.yyyy * _e73.xxxx).y;
    let _e80 = r0_;
    let _e83 = v1_;
    let _e86 = r0_;
    r0_.x = ((_e80.yyyy * _e83.wwww) + -(_e86.xxxx)).x;
    let _e95 = r0_;
    let _e98 = v1_;
    let _e102 = c[4];
    r0_.y = saturate(((_e95.yyyy * _e98.wwww) + _e102.zzzz)).y;
    let _e111 = r0_;
    let _e115 = c[5];
    r1_ = (_e111.yyyy + -(_e115.zzzz));
    let _e121 = r1_;
    if ((((_e121.x < 0f) || (_e121.y < 0f)) || (_e121.z < 0f)) || (_e121.w < 0f)) {
        discard;
    }
    let _e135 = r0_;
    let _e139 = c[4];
    r0_.x = (_e135.xxxx + -(_e139.zzzz)).x;
    let _e147 = r0_;
    r0_ = (_e147.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e158 = r0_;
    if ((((_e158.x < 0f) || (_e158.y < 0f)) || (_e158.z < 0f)) || (_e158.w < 0f)) {
        discard;
    }
    let _e172 = v3_;
    let _e177 = textureSample(t0_, s0_, _e172.xy);
    r0_ = _e177;
    let _e180 = r0_;
    let _e183 = r0_;
    r0_.x = (_e180.xxxx * _e183.xxxx).x;
    let _e190 = r0_;
    let _e194 = c[2];
    r0_.x = (_e190.xxxx * _e194.xxxx).x;
    let _e201 = v0_;
    r0_.y = vec4((1f / _e201.yyyy.w)).y;
    let _e211 = v0_;
    let _e214 = r0_;
    let _e217 = r0_;
    r0_.x = ((_e211.xxxx * _e214.yyyy) + _e217.xxxx).x;
    let _e225 = r0_;
    let _e227 = dpdx(_e225.xxxx);
    r0_.y = _e227.y;
    let _e232 = r0_;
    let _e234 = dpdy(_e232.xxxx);
    r0_.z = _e234.z;
    let _e239 = r0_;
    let _e243 = r0_;
    r0_.y = (abs(_e239.zzzz) + abs(_e243.yyyy)).y;
    let _e251 = r0_;
    let _e255 = c[5];
    let _e258 = r0_;
    r0_.x = ((_e251.yyyy * _e255.yyyy) + _e258.xxxx).x;
    let _e267 = c[6];
    let _e270 = v2_;
    let _e273 = (_e267.xxyz + -(_e270.xxyz));
    r0_.y = _e273.y;
    r0_.z = _e273.z;
    r0_.w = _e273.w;
    let _e282 = r0_;
    let _e285 = r0_;
    r0_.y = vec4(dot(_e282.yzww.xyz, _e285.yzww.xyz)).y;
    let _e295 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e295.yyyy.w))).y;
    let _e305 = r0_;
    r0_.y = vec4((1f / _e305.yyyy.w)).y;
    let _e315 = r0_;
    let _e319 = c[6];
    r0_.y = (_e315.yyyy * _e319.wwww).y;
    let _e326 = r0_;
    let _e330 = c[7];
    r0_.y = (_e326.yyyy * _e330.yyyy).y;
    let _e337 = r0_;
    let _e341 = c[7];
    let _e344 = r0_;
    r0_.x = ((_e337.xxxx * _e341.xxxx) + _e344.yyyy).x;
    let _e352 = r0_;
    let _e355 = r0_;
    oC0_.y = (_e352.xxxx * _e355.xxxx).y;
    let _e366 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e366.z;
    oC0_.w = _e366.w;
    let _e373 = r0_;
    oC0_.x = _e373.xxxx.x;
    let _e379 = r0_;
    oDepth.x = _e379.xxxx.x;
    let _e385 = oC0_;
    let _e387 = oDepth;
    return Output(_e385, _e387.x);
}
