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
var<private> r4_: vec4<f32>;
var<private> r5_: vec4<f32>;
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
    let _e103 = c[9];
    let _e107 = c[9];
    r1_.x = ((_e99.xxxx * _e103.xxxx) + _e107.yyyy).x;
    let _e118 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e118.y;
    r2_.z = _e118.z;
    r2_.w = _e118.w;
    let _e127 = r2_;
    let _e131 = c[9];
    let _e133 = (_e127.xyzz * _e131.zzzz);
    r1_.y = _e133.y;
    r1_.z = _e133.z;
    r1_.w = _e133.w;
    let _e143 = c[10];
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
    let _e192 = r0_;
    let _e196 = c[2];
    r4_ = (_e192.yyyy * _e196);
    let _e200 = r1_;
    let _e205 = textureSampleLevel(t0_, s0_, _e200.xy, _e200.w);
    r5_ = _e205;
    let _e209 = c[10];
    let _e211 = r2_;
    let _e214 = r1_;
    let _e216 = ((_e209 * _e211.wzzw) + _e214);
    r1_.x = _e216.x;
    r1_.y = _e216.y;
    let _e223 = r5_;
    let _e225 = r3_;
    r0_.x = vec4(dot(_e223, _e225)).x;
    let _e232 = r0_;
    let _e236 = c[1];
    let _e238 = r4_;
    r2_ = ((_e232.xxxx * _e236) + _e238);
    let _e247 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r1_.z = _e247.z;
    r1_.w = _e247.w;
    let _e254 = r1_;
    let _e259 = textureSampleLevel(t0_, s0_, _e254.xy, _e254.w);
    r1_ = _e259;
    let _e262 = r1_;
    let _e264 = r3_;
    r0_.z = vec4(dot(_e262, _e264)).z;
    let _e271 = r0_;
    let _e275 = c[3];
    let _e277 = r2_;
    r1_ = ((_e271.zzzz * _e275) + _e277);
    let _e282 = r0_;
    o3_.x = _e282.x;
    o3_.y = _e282.y;
    o3_.z = _e282.z;
    let _e291 = r1_;
    let _e294 = c[4];
    r0_ = (_e291 + _e294);
    let _e299 = c[8];
    let _e302 = r0_;
    let _e306 = r0_;
    o0_.x = ((_e299.xxxx * -(_e302.wwww)) + _e306.xxxx).x;
    let _e315 = c[8];
    let _e318 = r0_;
    let _e321 = r0_;
    o0_.y = ((_e315.yyyy * _e318.wwww) + _e321.yyyy).y;
    let _e329 = r0_;
    let _e333 = c[7];
    o0_.z = (_e329.zzzz + _e333.zzzz).z;
    let _e340 = r0_;
    o0_.w = _e340.wwww.w;
    let _e346 = r0_;
    let _e347 = _e346.zwzw;
    o1_.x = _e347.x;
    o1_.y = _e347.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e370 = v2_;
    let _e371 = _e370.xyxy;
    o4_.z = _e371.z;
    o4_.w = _e371.w;
    let _e378 = o0_;
    let _e380 = o1_;
    let _e382 = o2_;
    let _e384 = o3_;
    let _e386 = o4_;
    return Output(_e378, _e380, _e382, _e384, _e386);
}
