struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> r5_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e9 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r0_.z = _e9.z;
    r0_.w = _e9.w;
    let _e16 = v1_;
    let _e20 = c[7];
    let _e24 = c[7];
    r1_.x = ((_e16.xxxx * _e20.xxxx) + _e24.yyyy).x;
    let _e35 = vec4<f32>(1f, 0f, 2f, 0f);
    r2_.x = _e35.x;
    r2_.y = _e35.y;
    r2_.z = _e35.z;
    let _e44 = r2_;
    let _e48 = c[7];
    let _e50 = (_e44.xxyy * _e48.zzzz);
    r1_.y = _e50.y;
    r1_.z = _e50.z;
    r1_.w = _e50.w;
    let _e60 = c[8];
    let _e62 = r2_;
    let _e64 = r1_;
    let _e66 = ((_e60 * _e62) + _e64);
    r0_.x = _e66.x;
    r0_.y = _e66.y;
    let _e73 = r0_;
    let _e78 = textureSampleLevel(t0_, s0_, _e73.xy, _e73.w);
    r0_ = _e78;
    let _e81 = v0_;
    r3_ = ((_e81.xyzx * vec4<f32>(1f, 0f, 2f, 0f).xxxy) + vec4<f32>(1f, 0f, 2f, 0f).yyyx);
    let _e99 = r0_;
    let _e101 = r3_;
    r0_.y = vec4(dot(_e99, _e101)).y;
    let _e108 = r0_;
    let _e112 = c[2];
    r4_ = (_e108.yyyy * _e112);
    let _e116 = r1_;
    let _e121 = textureSampleLevel(t0_, s0_, _e116.xy, _e116.w);
    r5_ = _e121;
    let _e125 = c[8];
    let _e127 = r2_;
    let _e130 = r1_;
    let _e132 = ((_e125 * _e127.zyzw) + _e130);
    r1_.x = _e132.x;
    r1_.y = _e132.y;
    let _e139 = r5_;
    let _e141 = r3_;
    r0_.x = vec4(dot(_e139, _e141)).x;
    let _e148 = r0_;
    let _e152 = c[1];
    let _e154 = r4_;
    r2_ = ((_e148.xxxx * _e152) + _e154);
    let _e163 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r1_.z = _e163.z;
    r1_.w = _e163.w;
    let _e170 = r1_;
    let _e175 = textureSampleLevel(t0_, s0_, _e170.xy, _e170.w);
    r1_ = _e175;
    let _e178 = r1_;
    let _e180 = r3_;
    r0_.z = vec4(dot(_e178, _e180)).z;
    let _e187 = r0_;
    let _e191 = c[3];
    let _e193 = r2_;
    r1_ = ((_e187.zzzz * _e191) + _e193);
    let _e198 = r0_;
    o2_.x = _e198.x;
    o2_.y = _e198.y;
    o2_.z = _e198.z;
    let _e207 = r1_;
    let _e210 = c[4];
    r0_ = (_e207 + _e210);
    let _e215 = c[6];
    let _e218 = r0_;
    let _e222 = r0_;
    o0_.x = ((_e215.xxxx * -(_e218.wwww)) + _e222.xxxx).x;
    let _e231 = c[6];
    let _e234 = r0_;
    let _e237 = r0_;
    o0_.y = ((_e231.yyyy * _e234.wwww) + _e237.yyyy).y;
    let _e245 = r0_;
    let _e249 = c[5];
    o0_.z = (_e245.zzzz + _e249.zzzz).z;
    let _e256 = r0_;
    o0_.w = _e256.wwww.w;
    let _e262 = r0_;
    let _e263 = _e262.zwzw;
    o1_.x = _e263.x;
    o1_.y = _e263.y;
    o2_.w = vec4<f32>(1f, 0f, 2f, 0f).yyyy.w;
    let _e279 = o0_;
    let _e281 = o1_;
    let _e283 = o2_;
    return Output(_e279, _e281, _e283);
}
