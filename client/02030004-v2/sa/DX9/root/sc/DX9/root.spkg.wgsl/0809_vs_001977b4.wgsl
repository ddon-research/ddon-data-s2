struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o4_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> r5_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v1_;
    let _e20 = ((_e5.xyxw * vec4<f32>(32768f, 1f, 0f, 2f).yyzw) + vec4<f32>(32768f, 1f, 0f, 2f).zzyw);
    r0_.x = _e20.x;
    r0_.y = _e20.y;
    r0_.z = _e20.z;
    let _e29 = r0_;
    let _e32 = c[5];
    o4_.x = vec4(dot(_e29.xyz, _e32.xyww.xyz)).x;
    let _e42 = r0_;
    let _e45 = c[6];
    o4_.y = vec4(dot(_e42.xyz, _e45.xyww.xyz)).y;
    let _e59 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r0_.z = _e59.z;
    r0_.w = _e59.w;
    let _e72 = v0_;
    r1_.x = (vec4<f32>(32768f, 1f, 0f, 2f).xxxx * _e72.wwww).x;
    let _e79 = r1_;
    r1_.y = fract(_e79.xxxx).y;
    let _e86 = r1_;
    let _e90 = r1_;
    r1_.x = (-(_e86.yyyy) + _e90.xxxx).x;
    let _e97 = r1_;
    let _e101 = c[9];
    let _e105 = c[9];
    r1_.x = ((_e97.xxxx * _e101.xxxx) + _e105.yyyy).x;
    let _e116 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e116.y;
    r2_.z = _e116.z;
    r2_.w = _e116.w;
    let _e125 = r2_;
    let _e129 = c[9];
    let _e131 = (_e125.xyzz * _e129.zzzz);
    r1_.y = _e131.y;
    r1_.z = _e131.z;
    r1_.w = _e131.w;
    let _e141 = c[10];
    let _e143 = r2_;
    let _e146 = r1_;
    let _e148 = ((_e141 * _e143.yzzw) + _e146);
    r0_.x = _e148.x;
    r0_.y = _e148.y;
    let _e155 = r0_;
    let _e160 = textureSampleLevel(t0_, s0_, _e155.xy, _e155.w);
    r0_ = _e160;
    let _e163 = v0_;
    r3_ = ((_e163.xyzx * vec4<f32>(32768f, 1f, 0f, 2f).yyyz) + vec4<f32>(32768f, 1f, 0f, 2f).zzzy);
    let _e181 = r0_;
    let _e183 = r3_;
    r0_.y = vec4(dot(_e181, _e183)).y;
    let _e190 = r0_;
    let _e194 = c[2];
    r4_ = (_e190.yyyy * _e194);
    let _e198 = r1_;
    let _e203 = textureSampleLevel(t0_, s0_, _e198.xy, _e198.w);
    r5_ = _e203;
    let _e207 = c[10];
    let _e209 = r2_;
    let _e212 = r1_;
    let _e214 = ((_e207 * _e209.wzzw) + _e212);
    r1_.x = _e214.x;
    r1_.y = _e214.y;
    let _e221 = r5_;
    let _e223 = r3_;
    r0_.x = vec4(dot(_e221, _e223)).x;
    let _e230 = r0_;
    let _e234 = c[1];
    let _e236 = r4_;
    r2_ = ((_e230.xxxx * _e234) + _e236);
    let _e245 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r1_.z = _e245.z;
    r1_.w = _e245.w;
    let _e252 = r1_;
    let _e257 = textureSampleLevel(t0_, s0_, _e252.xy, _e252.w);
    r1_ = _e257;
    let _e260 = r1_;
    let _e262 = r3_;
    r0_.z = vec4(dot(_e260, _e262)).z;
    let _e269 = r0_;
    let _e273 = c[3];
    let _e275 = r2_;
    r1_ = ((_e269.zzzz * _e273) + _e275);
    let _e280 = r0_;
    o3_.x = _e280.x;
    o3_.y = _e280.y;
    o3_.z = _e280.z;
    let _e289 = r1_;
    let _e292 = c[4];
    r0_ = (_e289 + _e292);
    let _e297 = c[8];
    let _e300 = r0_;
    let _e304 = r0_;
    o0_.x = ((_e297.xxxx * -(_e300.wwww)) + _e304.xxxx).x;
    let _e313 = c[8];
    let _e316 = r0_;
    let _e319 = r0_;
    o0_.y = ((_e313.yyyy * _e316.wwww) + _e319.yyyy).y;
    let _e327 = r0_;
    let _e331 = c[7];
    o0_.z = (_e327.zzzz + _e331.zzzz).z;
    let _e338 = r0_;
    o0_.w = _e338.wwww.w;
    let _e344 = r0_;
    let _e345 = _e344.zwzw;
    o1_.x = _e345.x;
    o1_.y = _e345.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e368 = v1_;
    let _e369 = _e368.xyxy;
    o4_.z = _e369.z;
    o4_.w = _e369.w;
    let _e376 = o0_;
    let _e378 = o1_;
    let _e380 = o2_;
    let _e382 = o3_;
    let _e384 = o4_;
    return Output(_e376, _e378, _e380, _e382, _e384);
}
