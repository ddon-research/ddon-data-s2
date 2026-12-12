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
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e11 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r0_.z = _e11.z;
    r0_.w = _e11.w;
    let _e18 = v1_;
    let _e22 = c[7];
    let _e26 = c[7];
    r1_.x = ((_e18.xxxx * _e22.xxxx) + _e26.yyyy).x;
    let _e37 = vec4<f32>(1f, 0f, 2f, 0f);
    r2_.x = _e37.x;
    r2_.y = _e37.y;
    r2_.z = _e37.z;
    let _e46 = r2_;
    let _e50 = c[7];
    let _e52 = (_e46.xxyy * _e50.zzzz);
    r1_.y = _e52.y;
    r1_.z = _e52.z;
    r1_.w = _e52.w;
    let _e62 = c[8];
    let _e64 = r2_;
    let _e66 = r1_;
    let _e68 = ((_e62 * _e64) + _e66);
    r0_.x = _e68.x;
    r0_.y = _e68.y;
    let _e75 = r0_;
    let _e80 = textureSampleLevel(t0_, s0_, _e75.xy, _e75.w);
    r0_ = _e80;
    let _e83 = v0_;
    r3_ = ((_e83.xyzx * vec4<f32>(1f, 0f, 2f, 0f).xxxy) + vec4<f32>(1f, 0f, 2f, 0f).yyyx);
    let _e101 = r0_;
    let _e103 = r3_;
    r0_.y = vec4(dot(_e101, _e103)).y;
    let _e110 = r0_;
    let _e114 = c[2];
    r4_ = (_e110.yyyy * _e114);
    let _e118 = r1_;
    let _e123 = textureSampleLevel(t0_, s0_, _e118.xy, _e118.w);
    r5_ = _e123;
    let _e127 = c[8];
    let _e129 = r2_;
    let _e132 = r1_;
    let _e134 = ((_e127 * _e129.zyzw) + _e132);
    r1_.x = _e134.x;
    r1_.y = _e134.y;
    let _e141 = r5_;
    let _e143 = r3_;
    r0_.x = vec4(dot(_e141, _e143)).x;
    let _e150 = r0_;
    let _e154 = c[1];
    let _e156 = r4_;
    r2_ = ((_e150.xxxx * _e154) + _e156);
    let _e165 = vec4<f32>(1f, 0f, 2f, 0f).yyyy;
    r1_.z = _e165.z;
    r1_.w = _e165.w;
    let _e172 = r1_;
    let _e177 = textureSampleLevel(t0_, s0_, _e172.xy, _e172.w);
    r1_ = _e177;
    let _e180 = r1_;
    let _e182 = r3_;
    r0_.z = vec4(dot(_e180, _e182)).z;
    let _e189 = r0_;
    let _e193 = c[3];
    let _e195 = r2_;
    r1_ = ((_e189.zzzz * _e193) + _e195);
    let _e200 = r0_;
    o3_.x = _e200.x;
    o3_.y = _e200.y;
    o3_.z = _e200.z;
    let _e209 = r1_;
    let _e212 = c[4];
    r0_ = (_e209 + _e212);
    let _e217 = c[6];
    let _e220 = r0_;
    let _e224 = r0_;
    o0_.x = ((_e217.xxxx * -(_e220.wwww)) + _e224.xxxx).x;
    let _e233 = c[6];
    let _e236 = r0_;
    let _e239 = r0_;
    o0_.y = ((_e233.yyyy * _e236.wwww) + _e239.yyyy).y;
    let _e247 = r0_;
    let _e251 = c[5];
    o0_.z = (_e247.zzzz + _e251.zzzz).z;
    let _e258 = r0_;
    o0_.w = _e258.wwww.w;
    let _e264 = r0_;
    let _e265 = _e264.zwzw;
    o1_.x = _e265.x;
    o1_.y = _e265.y;
    o2_ = vec4<f32>(1f, 0f, 2f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 2f, 0f).yyyy.w;
    let _e288 = v2_;
    o4_ = _e288.xyxy;
    let _e292 = o0_;
    let _e294 = o1_;
    let _e296 = o2_;
    let _e298 = o3_;
    let _e300 = o4_;
    return Output(_e292, _e294, _e296, _e298, _e300);
}
