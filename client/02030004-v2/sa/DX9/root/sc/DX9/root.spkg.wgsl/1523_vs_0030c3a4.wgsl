struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    let _e7 = v1_;
    let _e21 = ((_e7 * vec4<f32>(2f, -1f, 1f, 0f).xxxx) + vec4<f32>(2f, -1f, 1f, 0f).yyyy);
    r0_.x = _e21.x;
    r0_.y = _e21.y;
    r0_.z = _e21.z;
    let _e31 = c[5];
    let _e33 = r0_;
    r1_.x = vec4(dot(_e31.xyz, _e33.xyz)).x;
    let _e43 = c[6];
    let _e45 = r0_;
    r1_.y = vec4(dot(_e43.xyz, _e45.xyz)).y;
    let _e55 = c[7];
    let _e57 = r0_;
    r1_.z = vec4(dot(_e55.xyz, _e57.xyz)).z;
    let _e66 = r1_;
    let _e68 = r1_;
    r0_.x = vec4(dot(_e66.xyz, _e68.xyz)).x;
    let _e77 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e77.xxxx.w))).x;
    let _e87 = r0_;
    let _e90 = r1_;
    let _e91 = (_e87.xxxx * _e90);
    o2_.x = _e91.x;
    o2_.y = _e91.y;
    o2_.z = _e91.z;
    let _e100 = v2_;
    let _e115 = ((_e100.xyxw * vec4<f32>(2f, -1f, 1f, 0f).zzww) + vec4<f32>(2f, -1f, 1f, 0f).wwzw);
    r0_.x = _e115.x;
    r0_.y = _e115.y;
    r0_.z = _e115.z;
    let _e124 = r0_;
    let _e127 = c[8];
    o5_.x = vec4(dot(_e124.xyz, _e127.xyww.xyz)).x;
    let _e137 = r0_;
    let _e140 = c[9];
    o5_.y = vec4(dot(_e137.xyz, _e140.xyww.xyz)).y;
    let _e150 = v0_;
    r0_ = ((_e150.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e169 = c[6];
    let _e171 = r0_;
    r1_.x = vec4(dot(_e169, _e171)).x;
    let _e178 = r1_;
    let _e182 = c[2];
    r1_ = (_e178.xxxx * _e182);
    let _e187 = c[5];
    let _e189 = r0_;
    r2_.x = vec4(dot(_e187, _e189)).x;
    let _e197 = c[7];
    let _e199 = r0_;
    r0_.x = vec4(dot(_e197, _e199)).x;
    let _e206 = r2_;
    let _e210 = c[1];
    let _e212 = r1_;
    r1_ = ((_e206.xxxx * _e210) + _e212);
    let _e217 = r0_;
    let _e221 = c[3];
    let _e223 = r1_;
    r0_ = ((_e217.xxxx * _e221) + _e223);
    let _e228 = r0_;
    let _e231 = c[4];
    r0_ = (_e228 + _e231);
    let _e236 = c[10];
    let _e239 = r0_;
    let _e243 = r0_;
    o0_.x = ((_e236.xxxx * -(_e239.wwww)) + _e243.xxxx).x;
    let _e252 = c[10];
    let _e255 = r0_;
    let _e258 = r0_;
    o0_.y = ((_e252.yyyy * _e255.wwww) + _e258.yyyy).y;
    let _e266 = r0_;
    o0_.z = _e266.z;
    o0_.w = _e266.w;
    o1_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    let _e280 = v1_;
    o2_.w = _e280.wwww.w;
    o3_ = vec4<f32>(2f, -1f, 1f, 0f).wzww;
    o4_ = vec4<f32>(2f, -1f, 1f, 0f).zwww;
    let _e300 = v2_;
    let _e301 = _e300.xyxy;
    o5_.z = _e301.z;
    o5_.w = _e301.w;
    let _e308 = o0_;
    let _e310 = o1_;
    let _e312 = o2_;
    let _e314 = o3_;
    let _e316 = o4_;
    let _e318 = o5_;
    return Output(_e308, _e310, _e312, _e314, _e316, _e318);
}
