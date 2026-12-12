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
    let _e101 = c[8];
    let _e105 = c[8];
    r1_.x = ((_e97.xxxx * _e101.xxxx) + _e105.yyyy).x;
    let _e116 = vec4<f32>(32768f, 1f, 0f, 2f);
    r2_.y = _e116.y;
    r2_.z = _e116.z;
    r2_.w = _e116.w;
    let _e125 = r2_;
    let _e129 = c[8];
    let _e131 = (_e125.xyzz * _e129.zzzz);
    r1_.y = _e131.y;
    r1_.z = _e131.z;
    r1_.w = _e131.w;
    let _e141 = c[9];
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
    let _e191 = c[9];
    let _e193 = r2_;
    let _e196 = r1_;
    let _e198 = ((_e191 * _e193.wzzw) + _e196);
    r2_.x = _e198.x;
    r2_.y = _e198.y;
    let _e205 = r1_;
    let _e210 = textureSampleLevel(t0_, s0_, _e205.xy, _e205.w);
    r1_ = _e210;
    let _e213 = r1_;
    let _e215 = r3_;
    r0_.x = vec4(dot(_e213, _e215)).x;
    let _e226 = vec4<f32>(32768f, 1f, 0f, 2f).zzzz;
    r2_.z = _e226.z;
    r2_.w = _e226.w;
    let _e233 = r2_;
    let _e238 = textureSampleLevel(t0_, s0_, _e233.xy, _e233.w);
    r1_ = _e238;
    let _e241 = r1_;
    let _e243 = r3_;
    r0_.z = vec4(dot(_e241, _e243)).z;
    let _e251 = c[10];
    r1_.y = _e251.y;
    r1_.z = _e251.z;
    r1_.w = _e251.w;
    let _e260 = r1_;
    let _e264 = c[11];
    let _e267 = r0_;
    let _e269 = ((_e260.yzww * _e264.xxxx) + _e267);
    r0_.x = _e269.x;
    r0_.y = _e269.y;
    r0_.z = _e269.z;
    let _e278 = r0_;
    let _e282 = c[2];
    r1_ = (_e278.yyyy * _e282);
    let _e286 = r0_;
    let _e290 = c[1];
    let _e292 = r1_;
    r1_ = ((_e286.xxxx * _e290) + _e292);
    let _e297 = r0_;
    let _e301 = c[3];
    let _e303 = r1_;
    r1_ = ((_e297.zzzz * _e301) + _e303);
    let _e308 = r0_;
    o3_.x = _e308.x;
    o3_.y = _e308.y;
    o3_.z = _e308.z;
    let _e317 = r1_;
    let _e320 = c[4];
    r0_ = (_e317 + _e320);
    let _e325 = c[7];
    let _e328 = r0_;
    let _e332 = r0_;
    o0_.x = ((_e325.xxxx * -(_e328.wwww)) + _e332.xxxx).x;
    let _e341 = c[7];
    let _e344 = r0_;
    let _e347 = r0_;
    o0_.y = ((_e341.yyyy * _e344.wwww) + _e347.yyyy).y;
    let _e355 = r0_;
    o0_.z = _e355.z;
    o0_.w = _e355.w;
    let _e362 = r0_;
    let _e363 = _e362.zwzw;
    o1_.x = _e363.x;
    o1_.y = _e363.y;
    o2_ = vec4<f32>(32768f, 1f, 0f, 2f).zzzy;
    o3_.w = vec4<f32>(32768f, 1f, 0f, 2f).zzzz.w;
    let _e386 = v1_;
    let _e387 = _e386.xyxy;
    o4_.z = _e387.z;
    o4_.w = _e387.w;
    let _e394 = o0_;
    let _e396 = o1_;
    let _e398 = o2_;
    let _e400 = o3_;
    let _e402 = o4_;
    return Output(_e394, _e396, _e398, _e400, _e402);
}
