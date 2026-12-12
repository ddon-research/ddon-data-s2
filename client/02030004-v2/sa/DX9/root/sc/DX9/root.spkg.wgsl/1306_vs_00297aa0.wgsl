struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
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
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e22 = ((_e7.xyxw * vec4<f32>(32768f, 1f, 0f, 2f).yyzw) + vec4<f32>(32768f, 1f, 0f, 2f).zzyw);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e34 = c[5];
    o4_.x = vec4(dot(_e31.xyz, _e34.xyww.xyz)).x;
    let _e44 = r0_;
    let _e47 = c[6];
    o4_.y = vec4(dot(_e44.xyz, _e47.xyww.xyz)).y;
    let _e61 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r0_.z = _e61.z;
    r0_.w = _e61.w;
    let _e74 = v0_;
    r1_.x = (vec4<f32>(32768f, 1f, 0f, 2f).xxxx * _e74.wwww).x;
    let _e81 = r1_;
    r1_.y = fract(_e81.xxxx).y;
    let _e88 = r1_;
    let _e92 = r1_;
    r1_.x = (-(_e88.yyyy) + _e92.xxxx).x;
    let _e99 = r1_;
    let _e103 = c[8];
    let _e107 = c[8];
    r1_.x = ((_e99.xxxx * _e103.xxxx) + _e107.yyyy).x;
    let _e118 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e118.y;
    r2_.z = _e118.z;
    r2_.w = _e118.w;
    let _e127 = r2_;
    let _e131 = c[8];
    let _e133 = (_e127.xyzz * _e131.zzzz);
    r1_.y = _e133.y;
    r1_.z = _e133.z;
    r1_.w = _e133.w;
    let _e143 = c[9];
    let _e145 = r2_;
    let _e148 = r1_;
    let _e150 = ((_e143 * _e145.yzzw) + _e148);
    r0_.x = _e150.x;
    r0_.y = _e150.y;
    let _e157 = r0_;
    let _e162 = textureSampleLevel(t0_, s0_, _e157.xy, _e157.w);
    r0_ = _e162;
    let _e165 = v0_;
    r3_ = ((_e165.xyzx * vec4<f32>(32768f, 1f, 0f, 2f).yyyz) + vec4<f32>(32768f, 1f, 0f, 2f).zzzy);
    let _e183 = r0_;
    let _e185 = r3_;
    r0_.y = vec4(dot(_e183, _e185)).y;
    let _e193 = c[9];
    let _e195 = r2_;
    let _e198 = r1_;
    let _e200 = ((_e193 * _e195.wzzw) + _e198);
    r2_.x = _e200.x;
    r2_.y = _e200.y;
    let _e207 = r1_;
    let _e212 = textureSampleLevel(t0_, s0_, _e207.xy, _e207.w);
    r1_ = _e212;
    let _e215 = r1_;
    let _e217 = r3_;
    r0_.x = vec4(dot(_e215, _e217)).x;
    let _e228 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r2_.z = _e228.z;
    r2_.w = _e228.w;
    let _e235 = r2_;
    let _e240 = textureSampleLevel(t0_, s0_, _e235.xy, _e235.w);
    r1_ = _e240;
    let _e243 = r1_;
    let _e245 = r3_;
    r0_.z = vec4(dot(_e243, _e245)).z;
    let _e253 = c[10];
    r1_.y = _e253.y;
    r1_.z = _e253.z;
    r1_.w = _e253.w;
    let _e262 = r1_;
    let _e266 = c[11];
    let _e269 = r0_;
    let _e271 = ((_e262.yzww * _e266.xxxx) + _e269);
    r0_.x = _e271.x;
    r0_.y = _e271.y;
    r0_.z = _e271.z;
    let _e280 = r0_;
    let _e284 = c[2];
    r1_ = (_e280.yyyy * _e284);
    let _e288 = r0_;
    let _e292 = c[1];
    let _e294 = r1_;
    r1_ = ((_e288.xxxx * _e292) + _e294);
    let _e299 = r0_;
    let _e303 = c[3];
    let _e305 = r1_;
    r1_ = ((_e299.zzzz * _e303) + _e305);
    let _e310 = r0_;
    o3_.x = _e310.x;
    o3_.y = _e310.y;
    o3_.z = _e310.z;
    let _e319 = r1_;
    let _e322 = c[4];
    r0_ = (_e319 + _e322);
    let _e327 = c[7];
    let _e330 = r0_;
    let _e334 = r0_;
    o0_.x = ((_e327.xxxx * -(_e330.wwww)) + _e334.xxxx).x;
    let _e343 = c[7];
    let _e346 = r0_;
    let _e349 = r0_;
    o0_.y = ((_e343.yyyy * _e346.wwww) + _e349.yyyy).y;
    let _e357 = r0_;
    o0_.z = _e357.z;
    o0_.w = _e357.w;
    let _e364 = r0_;
    let _e365 = _e364.zwzw;
    o1_.x = _e365.x;
    o1_.y = _e365.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e388 = v2_;
    let _e389 = _e388.xyxy;
    o4_.z = _e389.z;
    o4_.w = _e389.w;
    let _e396 = o0_;
    let _e398 = o1_;
    let _e400 = o2_;
    let _e402 = o3_;
    let _e404 = o4_;
    return Output(_e396, _e398, _e400, _e402, _e404);
}
