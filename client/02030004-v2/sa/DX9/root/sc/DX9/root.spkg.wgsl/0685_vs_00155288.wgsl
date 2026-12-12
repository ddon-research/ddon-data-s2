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
    let _e7 = v2_;
    let _e22 = ((_e7.xyxw * vec4<f32>(1f, 0f, 2f, 0f).xxyw) + vec4<f32>(1f, 0f, 2f, 0f).yyxw);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    r0_.z = _e22.z;
    let _e31 = r0_;
    let _e34 = c[5];
    o4_.x = vec4(dot(_e31.xyz, _e34.xyww.xyz)).x;
    let _e44 = r0_;
    let _e47 = c[6];
    o4_.y = vec4(dot(_e44.xyz, _e47.xyww.xyz)).y;
    let _e61 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r0_.z = _e61.z;
    r0_.w = _e61.w;
    let _e68 = v1_;
    let _e72 = c[9];
    let _e76 = c[9];
    r1_.x = ((_e68.xxxx * _e72.xxxx) + _e76.yyyy).x;
    let _e87 = vec4<f32>(1f, 0f, 2f, 0f);
    r2_.x = _e87.x;
    r2_.y = _e87.y;
    r2_.z = _e87.z;
    let _e96 = r2_;
    let _e100 = c[9];
    let _e102 = (_e96.xxyy * _e100.zzzz);
    r1_.y = _e102.y;
    r1_.z = _e102.z;
    r1_.w = _e102.w;
    let _e112 = c[10];
    let _e114 = r2_;
    let _e116 = r1_;
    let _e118 = ((_e112 * _e114) + _e116);
    r0_.x = _e118.x;
    r0_.y = _e118.y;
    let _e125 = r0_;
    let _e130 = textureSampleLevel(t0_, s0_, _e125.xy, _e125.w);
    r0_ = _e130;
    let _e133 = v0_;
    r3_ = ((_e133.xyzx * vec4<f32>(1f, 0f, 2f, 0f).xxxy) + vec4<f32>(1f, 0f, 2f, 0f).yyyx);
    let _e151 = r0_;
    let _e153 = r3_;
    r0_.y = vec4(dot(_e151, _e153)).y;
    let _e160 = r0_;
    let _e164 = c[2];
    r4_ = (_e160.yyyy * _e164);
    let _e168 = r1_;
    let _e173 = textureSampleLevel(t0_, s0_, _e168.xy, _e168.w);
    r5_ = _e173;
    let _e177 = c[10];
    let _e179 = r2_;
    let _e182 = r1_;
    let _e184 = ((_e177 * _e179.zyzw) + _e182);
    r1_.x = _e184.x;
    r1_.y = _e184.y;
    let _e191 = r5_;
    let _e193 = r3_;
    r0_.x = vec4(dot(_e191, _e193)).x;
    let _e200 = r0_;
    let _e204 = c[1];
    let _e206 = r4_;
    r2_ = ((_e200.xxxx * _e204) + _e206);
    let _e215 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r1_.z = _e215.z;
    r1_.w = _e215.w;
    let _e222 = r1_;
    let _e227 = textureSampleLevel(t0_, s0_, _e222.xy, _e222.w);
    r1_ = _e227;
    let _e230 = r1_;
    let _e232 = r3_;
    r0_.z = vec4(dot(_e230, _e232)).z;
    let _e239 = r0_;
    let _e243 = c[3];
    let _e245 = r2_;
    r1_ = ((_e239.zzzz * _e243) + _e245);
    let _e250 = r0_;
    o3_.x = _e250.x;
    o3_.y = _e250.y;
    o3_.z = _e250.z;
    let _e259 = r1_;
    let _e262 = c[4];
    r0_ = (_e259 + _e262);
    let _e267 = c[8];
    let _e270 = r0_;
    let _e274 = r0_;
    o0_.x = ((_e267.xxxx * -(_e270.wwww)) + _e274.xxxx).x;
    let _e283 = c[8];
    let _e286 = r0_;
    let _e289 = r0_;
    o0_.y = ((_e283.yyyy * _e286.wwww) + _e289.yyyy).y;
    let _e297 = r0_;
    let _e301 = c[7];
    o0_.z = (_e297.zzzz + _e301.zzzz).z;
    let _e308 = r0_;
    o0_.w = _e308.wwww.w;
    let _e314 = r0_;
    let _e315 = _e314.zwzw;
    o1_.x = _e315.x;
    o1_.y = _e315.y;
    o2_ = vec4<f32>(1f, 0f, 2f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 2f, 0f).yyyy.w;
    let _e338 = v2_;
    let _e339 = _e338.xyxy;
    o4_.z = _e339.z;
    o4_.w = _e339.w;
    let _e346 = o0_;
    let _e348 = o1_;
    let _e350 = o2_;
    let _e352 = o3_;
    let _e354 = o4_;
    return Output(_e346, _e348, _e350, _e352, _e354);
}
