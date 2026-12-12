struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r2_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r3_: vec4<f32>;
var<private> r4_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o5_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    o3_.w = ((_e7.wwww * vec4<f32>(2f, -1f, 32768f, -0f).xxxx) + vec4<f32>(2f, -1f, 32768f, -0f).yyyy).w;
    let _e32 = -(vec4<f32>(2f, -1f, 32768f, -0f).wwww);
    r0_.z = _e32.z;
    r0_.w = _e32.w;
    let _e45 = v0_;
    r1_.x = (vec4<f32>(2f, -1f, 32768f, -0f).zzzz * _e45.wwww).x;
    let _e52 = r1_;
    r1_.y = fract(_e52.xxxx).y;
    let _e59 = r1_;
    let _e63 = r1_;
    r1_.x = (-(_e59.yyyy) + _e63.xxxx).x;
    let _e70 = r1_;
    let _e74 = c[6];
    let _e78 = c[6];
    r1_.x = ((_e70.xxxx * _e74.xxxx) + _e78.yyyy).x;
    let _e89 = vec4<f32>(2f, -1f, 32768f, -0f);
    r2_.x = _e89.x;
    r2_.y = _e89.y;
    r2_.w = _e89.w;
    let _e98 = r2_;
    let _e103 = c[6];
    let _e105 = (-(_e98.xyww) * _e103.zzzz);
    r1_.y = _e105.y;
    r1_.z = _e105.z;
    r1_.w = _e105.w;
    let _e115 = c[7];
    let _e117 = r2_;
    let _e121 = r1_;
    let _e123 = ((_e115 * -(_e117.ywzw)) + _e121);
    r0_.x = _e123.x;
    r0_.y = _e123.y;
    let _e130 = r0_;
    let _e135 = textureSampleLevel(t0_, s0_, _e130.xy, _e130.w);
    r0_ = _e135;
    let _e138 = v1_;
    let _e152 = ((_e138 * vec4<f32>(2f, -1f, 32768f, -0f).xxxx) + vec4<f32>(2f, -1f, 32768f, -0f).yyyy);
    r3_.x = _e152.x;
    r3_.y = _e152.y;
    r3_.z = _e152.z;
    let _e161 = r0_;
    let _e163 = r3_;
    r4_.y = vec4(dot(_e161.xyz, _e163.xyz)).y;
    let _e173 = c[7];
    let _e175 = r2_;
    let _e179 = r1_;
    let _e181 = ((_e173 * abs(_e175.xwzw)) + _e179);
    r2_.x = _e181.x;
    r2_.y = _e181.y;
    let _e188 = r1_;
    let _e193 = textureSampleLevel(t0_, s0_, _e188.xy, _e188.w);
    r1_ = _e193;
    let _e201 = -(vec4<f32>(2f, -1f, 32768f, -0f).wwww);
    r2_.z = _e201.z;
    r2_.w = _e201.w;
    let _e208 = r2_;
    let _e213 = textureSampleLevel(t0_, s0_, _e208.xy, _e208.w);
    r2_ = _e213;
    let _e216 = r2_;
    let _e218 = r3_;
    r4_.z = vec4(dot(_e216.xyz, _e218.xyz)).z;
    let _e227 = r1_;
    let _e229 = r3_;
    r4_.x = vec4(dot(_e227.xyz, _e229.xyz)).x;
    let _e238 = r4_;
    let _e240 = r4_;
    r3_.x = vec4(dot(_e238.xyz, _e240.xyz)).x;
    let _e249 = r3_;
    r3_.x = vec4(inverseSqrt(abs(_e249.xxxx.w))).x;
    let _e259 = r3_;
    let _e262 = r4_;
    let _e263 = (_e259.xxxx * _e262);
    o3_.x = _e263.x;
    o3_.y = _e263.y;
    o3_.z = _e263.z;
    let _e272 = v0_;
    r3_ = ((_e272.xyzx * -(vec4<f32>(2f, -1f, 32768f, -0f).yyyw)) + -(vec4<f32>(2f, -1f, 32768f, -0f).wwwy));
    let _e292 = r0_;
    let _e294 = r3_;
    r0_.y = vec4(dot(_e292, _e294)).y;
    let _e301 = r0_;
    let _e305 = c[2];
    r4_ = (_e301.yyyy * _e305);
    let _e309 = r1_;
    let _e311 = r3_;
    r0_.x = vec4(dot(_e309, _e311)).x;
    let _e318 = r2_;
    let _e320 = r3_;
    r0_.z = vec4(dot(_e318, _e320)).z;
    let _e327 = r0_;
    let _e331 = c[1];
    let _e333 = r4_;
    r1_ = ((_e327.xxxx * _e331) + _e333);
    let _e338 = r0_;
    o4_.x = _e338.x;
    o4_.y = _e338.y;
    o4_.z = _e338.z;
    let _e347 = r0_;
    let _e351 = c[3];
    let _e353 = r1_;
    r0_ = ((_e347.zzzz * _e351) + _e353);
    let _e358 = r0_;
    let _e361 = c[4];
    r0_ = (_e358 + _e361);
    let _e366 = c[5];
    let _e369 = r0_;
    let _e373 = r0_;
    o0_.x = ((_e366.xxxx * -(_e369.wwww)) + _e373.xxxx).x;
    let _e382 = c[5];
    let _e385 = r0_;
    let _e388 = r0_;
    o0_.y = ((_e382.yyyy * _e385.wwww) + _e388.yyyy).y;
    let _e396 = r0_;
    o0_.z = _e396.z;
    o0_.w = _e396.w;
    let _e403 = r0_;
    let _e404 = _e403.zwzw;
    o1_.x = _e404.x;
    o1_.y = _e404.y;
    o2_ = -(vec4<f32>(2f, -1f, 32768f, -0f).wwwy);
    o4_.w = -(vec4<f32>(2f, -1f, 32768f, -0f).wwww).w;
    let _e429 = v2_;
    o5_ = _e429.xyxy;
    let _e433 = o0_;
    let _e435 = o1_;
    let _e437 = o2_;
    let _e439 = o3_;
    let _e441 = o4_;
    let _e443 = o5_;
    return Output(_e433, _e435, _e437, _e439, _e441, _e443);
}
