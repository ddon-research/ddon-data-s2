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
    let _e61 = v1_;
    r0_.y = (_e58.wwww * _e61.wwww).y;
    let _e68 = r0_;
    let _e72 = c[3];
    r0_.y = (_e68.yyyy * _e72.wwww).y;
    let _e79 = r0_;
    let _e83 = c[1];
    let _e86 = r0_;
    r0_.x = ((_e79.yyyy * _e83.xxxx) + -(_e86.xxxx)).x;
    let _e96 = c[4];
    r0_.z = _e96.zzzz.z;
    let _e102 = r0_;
    let _e106 = c[1];
    let _e109 = r0_;
    r0_.y = saturate(((_e102.yyyy * _e106.xxxx) + _e109.zzzz)).y;
    let _e118 = r0_;
    let _e122 = c[5];
    r1_ = (_e118.yyyy + -(_e122.zzzz));
    let _e128 = r1_;
    if ((((_e128.x < 0f) || (_e128.y < 0f)) || (_e128.z < 0f)) || (_e128.w < 0f)) {
        discard;
    }
    let _e142 = r0_;
    let _e146 = c[4];
    r0_.x = (_e142.xxxx + -(_e146.zzzz)).x;
    let _e154 = r0_;
    r0_ = (_e154.xxxx + vec4<f32>(0.5f, 1f, 0f, 0f).yyyy);
    let _e165 = r0_;
    if ((((_e165.x < 0f) || (_e165.y < 0f)) || (_e165.z < 0f)) || (_e165.w < 0f)) {
        discard;
    }
    let _e179 = v3_;
    let _e184 = textureSample(t0_, s0_, _e179.xy);
    r0_ = _e184;
    let _e187 = r0_;
    let _e190 = r0_;
    r0_.x = (_e187.xxxx * _e190.xxxx).x;
    let _e197 = r0_;
    let _e201 = c[2];
    r0_.x = (_e197.xxxx * _e201.xxxx).x;
    let _e208 = v0_;
    r0_.y = vec4((1f / _e208.yyyy.w)).y;
    let _e218 = v0_;
    let _e221 = r0_;
    let _e224 = r0_;
    r0_.x = ((_e218.xxxx * _e221.yyyy) + _e224.xxxx).x;
    let _e232 = r0_;
    let _e234 = dpdx(_e232.xxxx);
    r0_.y = _e234.y;
    let _e239 = r0_;
    let _e241 = dpdy(_e239.xxxx);
    r0_.z = _e241.z;
    let _e246 = r0_;
    let _e250 = r0_;
    r0_.y = (abs(_e246.zzzz) + abs(_e250.yyyy)).y;
    let _e258 = r0_;
    let _e262 = c[5];
    let _e265 = r0_;
    r0_.x = ((_e258.yyyy * _e262.yyyy) + _e265.xxxx).x;
    let _e274 = c[6];
    let _e277 = v2_;
    let _e280 = (_e274.xxyz + -(_e277.xxyz));
    r0_.y = _e280.y;
    r0_.z = _e280.z;
    r0_.w = _e280.w;
    let _e289 = r0_;
    let _e292 = r0_;
    r0_.y = vec4(dot(_e289.yzww.xyz, _e292.yzww.xyz)).y;
    let _e302 = r0_;
    r0_.y = vec4(inverseSqrt(abs(_e302.yyyy.w))).y;
    let _e312 = r0_;
    r0_.y = vec4((1f / _e312.yyyy.w)).y;
    let _e322 = r0_;
    let _e326 = c[6];
    r0_.y = (_e322.yyyy * _e326.wwww).y;
    let _e333 = r0_;
    let _e337 = c[7];
    r0_.y = (_e333.yyyy * _e337.yyyy).y;
    let _e344 = r0_;
    let _e348 = c[7];
    let _e351 = r0_;
    r0_.x = ((_e344.xxxx * _e348.xxxx) + _e351.yyyy).x;
    let _e359 = r0_;
    let _e362 = r0_;
    oC0_.y = (_e359.xxxx * _e362.xxxx).y;
    let _e373 = vec4<f32>(0.5f, 1f, 0f, 0f).xyzy;
    oC0_.z = _e373.z;
    oC0_.w = _e373.w;
    let _e380 = r0_;
    oC0_.x = _e380.xxxx.x;
    let _e386 = r0_;
    oDepth.x = _e386.xxxx.x;
    let _e392 = oC0_;
    let _e394 = oDepth;
    return Output(_e392, _e394.x);
}
