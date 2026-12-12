struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
    @location(5) out_6_5_: vec4<f32>,
    @location(6) out_6_6_: vec4<f32>,
    @location(7) out_6_7_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o7_: vec4<f32>;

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
    o3_.x = _e91.x;
    o3_.y = _e91.y;
    o3_.z = _e91.z;
    let _e101 = c[6];
    r0_.y = _e101.xxxx.y;
    let _e108 = c[7];
    r0_.z = _e108.xxxx.z;
    let _e115 = c[5];
    r0_.x = _e115.xxxx.x;
    let _e121 = r0_;
    let _e123 = r0_;
    r0_.w = vec4(dot(_e121.xyz, _e123.xyz)).w;
    let _e132 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e132.wwww.w))).w;
    let _e142 = r0_;
    let _e145 = r0_;
    let _e146 = (_e142.wwww * _e145);
    o5_.x = _e146.x;
    o5_.y = _e146.y;
    o5_.z = _e146.z;
    let _e155 = r1_;
    let _e158 = r0_;
    let _e160 = (_e155.yzxw * _e158.zxyw);
    r2_.x = _e160.x;
    r2_.y = _e160.y;
    r2_.z = _e160.z;
    let _e169 = r0_;
    let _e172 = r1_;
    let _e175 = r2_;
    let _e178 = ((_e169.yzxw * _e172.zxyw) + -(_e175));
    r0_.x = _e178.x;
    r0_.y = _e178.y;
    r0_.z = _e178.z;
    let _e187 = r0_;
    let _e189 = r0_;
    r0_.w = vec4(dot(_e187.xyz, _e189.xyz)).w;
    let _e198 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e198.wwww.w))).w;
    let _e208 = r0_;
    let _e211 = r0_;
    let _e212 = (_e208.wwww * _e211);
    o6_.x = _e212.x;
    o6_.y = _e212.y;
    o6_.z = _e212.z;
    let _e221 = v0_;
    r0_ = ((_e221.xyzx * vec4<f32>(2f, -1f, 1f, 0f).zzzw) + vec4<f32>(2f, -1f, 1f, 0f).wwwz);
    let _e240 = c[6];
    let _e242 = r0_;
    r1_.y = vec4(dot(_e240, _e242)).y;
    let _e249 = r1_;
    let _e253 = c[2];
    r2_ = (_e249.yyyy * _e253);
    let _e258 = c[5];
    let _e260 = r0_;
    r1_.x = vec4(dot(_e258, _e260)).x;
    let _e268 = c[7];
    let _e270 = r0_;
    r1_.z = vec4(dot(_e268, _e270)).z;
    let _e277 = r1_;
    let _e281 = c[1];
    let _e283 = r2_;
    r0_ = ((_e277.xxxx * _e281) + _e283);
    let _e288 = r1_;
    o4_.x = _e288.x;
    o4_.y = _e288.y;
    o4_.z = _e288.z;
    let _e297 = r1_;
    let _e301 = c[3];
    let _e303 = r0_;
    r0_ = ((_e297.zzzz * _e301) + _e303);
    let _e308 = r0_;
    let _e311 = c[4];
    r0_ = (_e308 + _e311);
    let _e316 = c[8];
    let _e319 = r0_;
    let _e323 = r0_;
    o0_.x = ((_e316.xxxx * -(_e319.wwww)) + _e323.xxxx).x;
    let _e332 = c[8];
    let _e335 = r0_;
    let _e338 = r0_;
    o0_.y = ((_e332.yyyy * _e335.wwww) + _e338.yyyy).y;
    let _e346 = r0_;
    o0_.z = _e346.z;
    o0_.w = _e346.w;
    let _e353 = r0_;
    let _e354 = _e353.zwzw;
    o1_.x = _e354.x;
    o1_.y = _e354.y;
    o2_ = vec4<f32>(2f, -1f, 1f, 0f).wwwz;
    o3_.w = vec4<f32>(2f, -1f, 1f, 0f).zzzz.w;
    o4_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o5_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    o6_.w = vec4<f32>(2f, -1f, 1f, 0f).wwww.w;
    let _e404 = v2_;
    o7_ = _e404.xyxy;
    let _e408 = o0_;
    let _e410 = o1_;
    let _e412 = o2_;
    let _e414 = o3_;
    let _e416 = o4_;
    let _e418 = o5_;
    let _e420 = o6_;
    let _e422 = o7_;
    return Output(_e408, _e410, _e412, _e414, _e416, _e418, _e420, _e422);
}
