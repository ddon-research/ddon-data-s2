struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
    @location(8) out_6_8_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o7_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o8_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    let _e9 = v1_;
    let _e23 = ((_e9 * vec4<f32>(2f, -1f, 1.001f, -0f).xxxx) + vec4<f32>(2f, -1f, 1.001f, -0f).yyyy);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    r0_.z = _e23.z;
    let _e33 = c[5];
    let _e35 = r0_;
    r1_.x = vec4(dot(_e33.xyz, _e35.xyz)).x;
    let _e45 = c[6];
    let _e47 = r0_;
    r1_.y = vec4(dot(_e45.xyz, _e47.xyz)).y;
    let _e57 = c[7];
    let _e59 = r0_;
    r1_.z = vec4(dot(_e57.xyz, _e59.xyz)).z;
    let _e68 = r1_;
    let _e70 = r1_;
    r0_.x = vec4(dot(_e68.xyz, _e70.xyz)).x;
    let _e79 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e79.xxxx.w))).x;
    let _e89 = r0_;
    let _e92 = r1_;
    let _e93 = (_e89.xxxx * _e92);
    o3_.x = _e93.x;
    o3_.y = _e93.y;
    o3_.z = _e93.z;
    let _e108 = v3_;
    let _e110 = (vec4<f32>(2f, -1f, 1.001f, -0f).zzzz + -(_e108));
    r0_.x = _e110.x;
    r0_.y = _e110.y;
    r0_.z = _e110.z;
    let _e119 = r0_;
    r0_.x = vec4((1f / _e119.xxxx.w)).x;
    let _e129 = r0_;
    let _e132 = v3_;
    r0_.x = (_e129.xxxx * _e132.xxxx).x;
    let _e139 = r0_;
    r1_.x = vec4(log2(abs(_e139.xxxx.w))).x;
    let _e149 = r0_;
    r0_.x = vec4((1f / _e149.yyyy.w)).x;
    let _e159 = r0_;
    r0_.y = vec4((1f / _e159.zzzz.w)).y;
    let _e169 = r0_;
    let _e171 = v3_;
    let _e173 = (_e169 * _e171.yzzw);
    r0_.x = _e173.x;
    r0_.y = _e173.y;
    let _e180 = r0_;
    r1_.z = vec4(log2(abs(_e180.yyyy.w))).z;
    let _e190 = r0_;
    r1_.y = vec4(log2(abs(_e190.xxxx.w))).y;
    let _e200 = r1_;
    let _e207 = (_e200 * vec4<f32>(2.2f, 0f, 0f, 0f).xxxx);
    r0_.x = _e207.x;
    r0_.y = _e207.y;
    r0_.z = _e207.z;
    let _e216 = r0_;
    o2_.x = vec4(exp2(_e216.xxxx.w)).x;
    let _e225 = r0_;
    o2_.y = vec4(exp2(_e225.yyyy.w)).y;
    let _e234 = r0_;
    o2_.z = vec4(exp2(_e234.zzzz.w)).z;
    let _e243 = v0_;
    r0_ = ((_e243.xyzx * -(vec4<f32>(2f, -1f, 1.001f, -0f).yyyw)) + -(vec4<f32>(2f, -1f, 1.001f, -0f).wwwy));
    let _e264 = c[5];
    let _e266 = r0_;
    r1_.x = vec4(dot(_e264, _e266)).x;
    let _e274 = c[6];
    let _e276 = r0_;
    r1_.y = vec4(dot(_e274, _e276)).y;
    let _e284 = c[7];
    let _e286 = r0_;
    r1_.z = vec4(dot(_e284, _e286)).z;
    let _e293 = r1_;
    let _e296 = c[9];
    let _e298 = (_e293 + -(_e296));
    r0_.x = _e298.x;
    r0_.y = _e298.y;
    r0_.z = _e298.z;
    let _e307 = r0_;
    let _e309 = r0_;
    r0_.w = vec4(dot(_e307.xyz, _e309.xyz)).w;
    let _e318 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e318.wwww.w))).w;
    let _e328 = r0_;
    let _e331 = r0_;
    let _e332 = (_e328.wwww * _e331);
    o7_.x = _e332.x;
    o7_.y = _e332.y;
    o7_.z = _e332.z;
    let _e341 = r1_;
    let _e345 = c[2];
    r0_ = (_e341.yyyy * _e345);
    let _e349 = r1_;
    o4_.x = _e349.x;
    o4_.y = _e349.y;
    o4_.z = _e349.z;
    let _e358 = r1_;
    let _e362 = c[1];
    let _e364 = r0_;
    r0_ = ((_e358.xxxx * _e362) + _e364);
    let _e369 = r1_;
    let _e373 = c[3];
    let _e375 = r0_;
    r0_ = ((_e369.zzzz * _e373) + _e375);
    let _e380 = r0_;
    let _e383 = c[4];
    r0_ = (_e380 + _e383);
    let _e388 = c[8];
    let _e391 = r0_;
    let _e395 = r0_;
    o0_.x = ((_e388.xxxx * -(_e391.wwww)) + _e395.xxxx).x;
    let _e404 = c[8];
    let _e407 = r0_;
    let _e410 = r0_;
    o0_.y = ((_e404.yyyy * _e407.wwww) + _e410.yyyy).y;
    let _e418 = r0_;
    o0_.z = _e418.z;
    o0_.w = _e418.w;
    let _e425 = r0_;
    let _e426 = _e425.zwzw;
    o1_.x = _e426.x;
    o1_.y = _e426.y;
    let _e433 = v3_;
    o2_.w = _e433.wwww.w;
    let _e439 = v1_;
    o3_.w = _e439.wwww.w;
    o4_.w = -(vec4<f32>(2f, -1f, 1.001f, -0f).wwww).w;
    o5_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).wyww);
    o6_ = -(vec4<f32>(2f, -1f, 1.001f, -0f).ywww);
    o7_.w = -(vec4<f32>(2f, -1f, 1.001f, -0f).wwww).w;
    let _e481 = v2_;
    o8_ = _e481.xyxy;
    let _e485 = o0_;
    let _e487 = o1_;
    let _e489 = o2_;
    let _e491 = o3_;
    let _e493 = o4_;
    let _e495 = o5_;
    let _e497 = o6_;
    let _e499 = o7_;
    let _e501 = o8_;
    return Output(_e485, _e487, _e489, _e491, _e493, _e495, _e497, _e499, _e501);
}
